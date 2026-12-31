// =============================================================================
// TRIGL GL — the hardware side of the renderer
// =============================================================================
//
// See trigl_gl.h.

#include "shim_config.h"

#if NOCTURNE_GL_PRESENT

#include "core/debug_log.h"
#include "core/fnv1a.h"
#include "gl/gl_api.h"
#include "gl/gl_present.h"
#include "gl/gl_program.h"
#include "renderer/trigl_gl.h"
#include "renderer/trigl_vertex.h"

#include <algorithm>
#include <filesystem>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <system_error>
#include <vector>

extern "C" int nocturne_trigl_vertex_fog = -1;
extern "C" int nocturne_trigl_mipmaps = -1;
extern "C" int nocturne_trigl_debug = -1;
extern "C" int nocturne_trigl_paint_texture = 0;
extern "C" int nocturne_trigl_paint_view = 6;
extern "C" int nocturne_trigl_paint_depth = 0;
extern "C" int nocturne_trigl_overlay_bias = -1;
extern "C" int nocturne_trigl_envmap = NOCTURNE_AUTHENTIC_ENVMAP_SHADING ? 0 : 3;

extern "C" NocturneTriglStats nocturne_trigl_stats = {};

extern "C" void nocturne_trigl_stats_reset(void) {
    nocturne_trigl_stats.polygons = 0;
    nocturne_trigl_stats.draws = 0;
    nocturne_trigl_stats.blended_draws = 0;
    nocturne_trigl_stats.untextured_draws = 0;
    nocturne_trigl_stats.missing_texture_draws = 0;
    nocturne_trigl_stats.screen_min_x = 1 << 30;
    nocturne_trigl_stats.screen_max_x = -(1 << 30);
    nocturne_trigl_stats.screen_min_y = 1 << 30;
    nocturne_trigl_stats.screen_max_y = -(1 << 30);
    nocturne_trigl_stats.depth_saves = 0;
    nocturne_trigl_stats.depth_restores = 0;
    nocturne_trigl_stats.depth_rect_max_x = 0;
    nocturne_trigl_stats.depth_rect_max_y = 0;
    nocturne_trigl_stats.texels_uploaded = 0;
    nocturne_trigl_stats.texels_keyed = 0;
    nocturne_trigl_stats.uploads = 0;
    nocturne_trigl_stats.uploads_with_opacity = 0;
}

namespace {

int mipmaps() {
    if (nocturne_trigl_mipmaps < 0) {
        const char *env = getenv("NOCTURNE_TRIGL_MIPMAPS");
        nocturne_trigl_mipmaps = (env != nullptr) ? atoi(env) : 0;
    }
    return nocturne_trigl_mipmaps;
}

int vertex_fog() {
    if (nocturne_trigl_vertex_fog < 0) {
        const char *env = getenv("NOCTURNE_TRIGL_VERTEX_FOG");
        nocturne_trigl_vertex_fog = (env != nullptr) ? atoi(env) : 1;
    }
    return nocturne_trigl_vertex_fog;
}

// Whether a blended overlay is biased toward the viewer so it wins a tie against
// the surface it covers. Resolved from the build's answer, overridable at runtime
// so both can be seen in one run against one held frame.
int overlay_bias() {
    if (nocturne_trigl_overlay_bias < 0) {
        const char *env = getenv("NOCTURNE_TRIGL_OVERLAY_BIAS");
        nocturne_trigl_overlay_bias =
            (env != nullptr) ? atoi(env) : !NOCTURNE_AUTHENTIC_ENVMAP_OVERLAY;
    }
    return nocturne_trigl_overlay_bias;
}

// Which view the marked texture is drawn in: 6 paints it a flat colour, 7 paints
// its coordinates, so "where does this image land" and "how does it sweep across
// the geometry" are the same instrument asked two ways.
int nocturne_trigl_paint_mode() {
    const int view = nocturne_trigl_paint_view;
    return (view == 7) ? 7 : 6;
}

// Reachable without a debugger, because the question it answers — is a flat
// surface flat in the texture or flat in what modulates it — is asked of a
// running frame, and attaching to one costs more than restarting with a
// variable set.
int debug_mode() {
    if (nocturne_trigl_debug < 0) {
        const char *env = getenv("NOCTURNE_TRIGL_DEBUG");
        nocturne_trigl_debug = (env != nullptr) ? atoi(env) : 0;
    }
    return nocturne_trigl_debug;
}

// --- the program -------------------------------------------------------------
//
// #version 150 core: the earliest version with `in`/`out` and a declared
// fragment output, which is what a core profile requires. It compiles in a
// compatibility context too, so the renderer does not have to wait for the
// context to be narrowed. `#version 300 es` under NOCTURNE_GLES (gl/gl_api.h),
// which the same source is written to compile as.
//
// Position arrives premultiplied by w so the perspective divide reproduces the
// engine's own projection while keeping texture coordinates perspective
// correct. The engine has already projected the geometry; all this does is map
// pixels onto clip space.
const char *kVertexSource = NOCTURNE_GLSL_VERSION
    "in vec4 a_pos;\n"
    "in vec4 a_color;\n"
    "in vec4 a_specular;\n"
    "in vec2 a_uv;\n"
    "uniform mat4 u_projection;\n"
    "out vec4 v_color;\n"
    "out vec4 v_specular;\n"
    "out vec2 v_uv;\n"
    "out vec3 v_envdir;\n"
    "void main() {\n"
    "    gl_Position = u_projection * a_pos;\n"
    "    v_color     = a_color;\n"
    "    v_specular  = a_specular;\n"
    "    v_uv        = a_uv;\n"
    // A sphere-map coordinate is a direction with its third component left out.
    // The engine writes u = nx + 1/2 and v = 1/2 - ny, each component spanning a
    // whole unit, so a coordinate runs off both ends of the map rather than
    // fitting inside it. Inverting it as though it had been halved to fit — the
    // obvious reading, and wrong — doubles every direction, puts it outside the
    // sphere, and drives the third component to zero everywhere, which lights the
    // whole surface as though every pixel were at its silhouette.
    //
    // Recovering it HERE is the other half. The pair is exact at a vertex and
    // only at a vertex; recovering the third component after the hardware has
    // interpolated the pair returns a unit vector by construction, and with it
    // the coordinate that was already there. Recovered per vertex, the whole
    // direction interpolates and a fragment can put it back on the sphere.
    "    vec2 d      = vec2(a_uv.x - 0.5, 0.5 - a_uv.y);\n"
    "    v_envdir    = vec3(d, sqrt(max(0.0, 1.0 - min(dot(d, d), 1.0))));\n"
    "}\n";

// The specular carries two unrelated things: RGB is the light level's overflow
// past full brightness, added after texturing, and alpha is the per-vertex fog
// factor, where 1 leaves the fragment alone and 0 replaces it outright.
//
// The alpha test is a fixed one. The engine sets ALPHAFUNC to GREATER and
// ALPHAREF to 0 once at device init and never changes either, so the test is
// always "drop fully transparent fragments" and needs no uniform.
const char *kFragmentSource = NOCTURNE_GLSL_VERSION
    "uniform sampler2D u_tex;\n"
    "uniform int  u_tex_enabled;\n"
    "uniform int  u_modulate_alpha;\n"
    "uniform int  u_alpha_test;\n"
    "uniform int  u_fog_enabled;\n"
    "uniform vec3 u_fog_color;\n"
    "uniform int  u_debug;\n"
    "uniform int  u_envmap;\n"
    "uniform int  u_layer;\n"
    "uniform sampler2D u_layer_depth;\n"
    "uniform float u_layer_fade;\n"
    "in vec4 v_color;\n"
    "in vec4 v_specular;\n"
    "in vec2 v_uv;\n"
    "in vec3 v_envdir;\n"
    "out vec4 o_color;\n"
    "void main() {\n"
    "    vec4 c = v_color;\n"
    "    vec4 t = vec4(1.0);\n"
    "    vec2 uv = v_uv;\n"
    // The direction arrives interpolated in three components and so lands inside
    // the sphere rather than on it; putting it back on is what a coordinate
    // computed per vertex cannot do for itself. That is the whole of the
    // difference between a facet and a curve here: a linearly interpolated
    // coordinate is flat across a triangle and breaks at its edges, while a
    // renormalised direction turns continuously through them.
    "    if ((u_envmap & 1) != 0) {\n"
    "        vec3 n_dir = normalize(v_envdir);\n"
    "        uv = vec2(n_dir.x + 0.5, 0.5 - n_dir.y);\n"
    "    }\n"
    "    if (u_tex_enabled != 0) {\n"
    // A reflection of a night sky is a large, nearly uniform region, so each
    // facet lands on one flat patch a little different from its neighbour's.
    // Sampling a coarser level spreads each patch into its surroundings and the
    // steps between them become a gradient.
    "        t = ((u_envmap & 2) != 0) ? texture(u_tex, uv, 2.5)\n"
    "                                  : texture(u_tex, uv);\n"
    "        c.rgb *= t.rgb;\n"
    "        if (u_modulate_alpha != 0) c.a *= t.a;\n"
    "    }\n"
    "    if (u_debug == 1) { o_color = vec4(t.a, t.a, t.a, 1.0); return; }\n"
    "    if (u_debug == 3) { o_color = vec4(fract(v_uv), 0.0, 1.0); return; }\n"
    "    if (u_debug == 4) { o_color = vec4(v_color.rgb, 1.0); return; }\n"
    "    if (u_debug == 5) { o_color = vec4(t.rgb, 1.0); return; }\n"
    // 6 marks one chosen texture wherever it lands, in a colour the game's own
    // art does not contain, so which pixels a draw owns is a matter of looking
    // rather than of reasoning about where geometry ended up.
    "    if (u_debug == 6) { o_color = vec4(1.0, 0.0, 1.0, 1.0); return; }\n"
    "    if (u_debug == 7) { o_color = vec4(fract(v_uv), 1.0, 1.0); return; }\n"
    "    c.rgb += v_specular.rgb;\n"
    "    if (u_debug == 2) { o_color = vec4(c.a, c.a, c.a, 1.0); return; }\n"
    "    if (u_alpha_test != 0 && c.a <= 0.0) discard;\n"
    "    if (u_fog_enabled != 0) {\n"
    "        c.rgb = mix(u_fog_color, c.rgb, clamp(v_specular.a, 0.0, 1.0));\n"
    "    }\n"
    // One of a stack of additive layers is scaled by its alpha and rounded here,
    // while the fraction is still known. The threshold is interleaved gradient
    // noise, which is even over any few neighbouring pixels, stepped by the
    // golden ratio, which is even over any few successive layers. Before that it
    // is faded by how close behind it the scene is, or the depth test would cut
    // each layer off in a line where it meets the ground.
    "    if (u_layer > 0) {\n"
    "        if (u_layer_fade > 0.0) {\n"
    "            float behind = texelFetch(u_layer_depth, ivec2(gl_FragCoord.xy), 0).r;\n"
    "            c.a *= clamp((behind - gl_FragCoord.z) * u_layer_fade, 0.0, 1.0);\n"
    "        }\n"
    "        float noise = fract(52.9829189 * fract(dot(floor(gl_FragCoord.xy),\n"
    "                                                   vec2(0.06711056, 0.00583715))));\n"
    "        float threshold = fract(noise + float(u_layer) * 0.61803399);\n"
    "        c = vec4(floor(c.rgb * c.a * 255.0 + threshold) / 255.0, 1.0);\n"
    "    }\n"
    "    o_color = c;\n"
    "}\n";

// --- the vertex the hardware sees --------------------------------------------
// Position premultiplied by w, colours normalised from bytes, one texture
// coordinate pair. Laid out once here so the attribute pointers and the packing
// loop cannot disagree.
struct HardwareVertex {
    float x, y, z, w;
    unsigned char diffuse[4]; // R, G, B, A
    unsigned char specular[4];
    float u, v;
};

bool g_ready = false;
bool g_tried = false;
GLuint g_program = 0;
GLuint g_vao = 0;
GLuint g_vbo = 0;
GLuint g_ibo = 0;
size_t g_vbo_capacity = 0;
size_t g_ibo_capacity = 0;

GLint g_attr_pos = -1;
GLint g_attr_color = -1;
GLint g_attr_specular = -1;
GLint g_attr_uv = -1;

GLint g_loc_projection = -1;
GLint g_loc_tex = -1;
GLint g_loc_tex_enabled = -1;
GLint g_loc_modulate_alpha = -1;
GLint g_loc_alpha_test = -1;
GLint g_loc_fog_enabled = -1;
GLint g_loc_fog_color = -1;
GLint g_loc_debug = -1;
GLint g_loc_envmap = -1;
GLint g_loc_layer = -1;
GLint g_loc_layer_depth = -1;
GLint g_loc_layer_fade = -1;

// Scratch for one batch's worth of hardware vertices.
std::vector<HardwareVertex> g_scratch;

// The state the hardware currently has, so a run of draws sharing one costs
// nothing to repeat. Initialised to values the first apply cannot match.
NocturneTriglPipelineState g_current;
bool g_overlay_biased = false;
GLuint g_envmap_chained = 0;
// How deep inside a reflection pass the renderer currently is.
int g_envmap_pass = 0;
// What the shader was last told about reflections. The program starts with the
// uniform at zero, so a build that never marks one never states it.
int g_envmap_mode = 0;
// The layer the batches are of, and the one the shader was last told of.
int g_layer = 0;
int g_layer_told = 0;
// The same of how steeply a layer fades, 0 when there is no depth to fade by.
float g_layer_fade = 0.0f;
float g_layer_fade_told = 0.0f;
bool g_current_valid = false;

// Bumped every time that record is abandoned. Callers keep their own view of
// what the pipeline holds — the entry points decide whether a draw needs a new
// state and texture before they get here — and a second record is only safe if
// there is one thing that says when both are stale. Without it a caller whose
// draw matches its own record returns before binding anything, and the geometry
// goes out wearing whatever the present or the scene upload left bound.
unsigned g_state_epoch = 0;

// The target the projection was built for. A draw sets the viewport from it
// rather than inheriting one: the presenter leaves the WINDOW's viewport
// current after a swap, and the scene upload that runs mid-frame restores
// whatever was current before it rather than the scene's. Neither is this
// renderer's to depend on, and a viewport that disagrees with the projection
// puts the whole scene in a corner of the target with no GL error.
int g_target_width = 0;
int g_target_height = 0;

float g_fog_color[3] = {0.0f, 0.0f, 0.0f};
bool g_fog_color_dirty = true;

bool have_entry_points() {
    return gl.CreateShader != nullptr && gl.ShaderSource != nullptr &&
           gl.CompileShader != nullptr && gl.GetShaderiv != nullptr && gl.DeleteShader != nullptr &&
           gl.CreateProgram != nullptr && gl.AttachShader != nullptr && gl.LinkProgram != nullptr &&
           gl.GetProgramiv != nullptr && gl.UseProgram != nullptr &&
           gl.GetUniformLocation != nullptr && gl.Uniform1i != nullptr && gl.Uniform3f != nullptr &&
           gl.UniformMatrix4fv != nullptr && gl.GenBuffers != nullptr && gl.BindBuffer != nullptr &&
           gl.BufferData != nullptr && gl.GetAttribLocation != nullptr &&
           gl.EnableVertexAttribArray != nullptr && gl.VertexAttribPointer != nullptr &&
           gl.GenVertexArrays != nullptr && gl.BindVertexArray != nullptr &&
           gl.ActiveTexture != nullptr && gl.DrawElements != nullptr;
}

bool build_program() {
    GLuint program = nocturne_gl_build_program(kVertexSource, kFragmentSource, "trigl_gl");
    if (program == 0) {
        return false;
    }

    g_program = program;
    g_attr_pos = 0; // pinned by nocturne_gl_build_program
    g_attr_color = gl.GetAttribLocation(program, "a_color");
    g_attr_specular = gl.GetAttribLocation(program, "a_specular");
    g_attr_uv = gl.GetAttribLocation(program, "a_uv");

    g_loc_projection = gl.GetUniformLocation(program, "u_projection");
    g_loc_tex = gl.GetUniformLocation(program, "u_tex");
    g_loc_tex_enabled = gl.GetUniformLocation(program, "u_tex_enabled");
    g_loc_modulate_alpha = gl.GetUniformLocation(program, "u_modulate_alpha");
    g_loc_alpha_test = gl.GetUniformLocation(program, "u_alpha_test");
    g_loc_fog_enabled = gl.GetUniformLocation(program, "u_fog_enabled");
    g_loc_fog_color = gl.GetUniformLocation(program, "u_fog_color");
    g_loc_debug = gl.GetUniformLocation(program, "u_debug");
    g_loc_envmap = gl.GetUniformLocation(program, "u_envmap");
    g_loc_layer = gl.GetUniformLocation(program, "u_layer");
    g_loc_layer_depth = gl.GetUniformLocation(program, "u_layer_depth");
    g_loc_layer_fade =
        (gl.Uniform1f != nullptr) ? gl.GetUniformLocation(program, "u_layer_fade") : -1;

    // The sampler never moves off unit 0, so it is set once.
    gl.UseProgram(program);
    if (g_loc_tex >= 0)
        gl.Uniform1i(g_loc_tex, 0);
    gl.UseProgram(0);

    DLOG("render", "trigl_gl: program linked (id=%u) attrs pos=%d col=%d spec=%d uv=%d",
         (unsigned)program, (int)g_attr_pos, (int)g_attr_color, (int)g_attr_specular,
         (int)g_attr_uv);
    return true;
}

// The vertex array object records the attribute layout once. Everything about
// a draw that is not the buffer contents lives here.
bool build_vertex_array() {
    gl.GenVertexArrays(1, &g_vao);
    gl.GenBuffers(1, &g_vbo);
    gl.GenBuffers(1, &g_ibo);
    if (g_vao == 0 || g_vbo == 0 || g_ibo == 0) {
        DLOG("render", "trigl_gl: could not create the vertex array or its buffers");
        return false;
    }

    gl.BindVertexArray(g_vao);
    gl.BindBuffer(GL_ARRAY_BUFFER, g_vbo);
    gl.BindBuffer(GL_ELEMENT_ARRAY_BUFFER, g_ibo);

    const GLsizei stride = (GLsizei)sizeof(HardwareVertex);
    gl.EnableVertexAttribArray((GLuint)g_attr_pos);
    gl.VertexAttribPointer((GLuint)g_attr_pos, 4, GL_FLOAT, GL_FALSE, stride,
                           (const void *)(intptr_t)offsetof(HardwareVertex, x));
    if (g_attr_color >= 0) {
        gl.EnableVertexAttribArray((GLuint)g_attr_color);
        gl.VertexAttribPointer((GLuint)g_attr_color, 4, GL_UNSIGNED_BYTE, GL_TRUE, stride,
                               (const void *)(intptr_t)offsetof(HardwareVertex, diffuse));
    }
    if (g_attr_specular >= 0) {
        gl.EnableVertexAttribArray((GLuint)g_attr_specular);
        gl.VertexAttribPointer((GLuint)g_attr_specular, 4, GL_UNSIGNED_BYTE, GL_TRUE, stride,
                               (const void *)(intptr_t)offsetof(HardwareVertex, specular));
    }
    if (g_attr_uv >= 0) {
        gl.EnableVertexAttribArray((GLuint)g_attr_uv);
        gl.VertexAttribPointer((GLuint)g_attr_uv, 2, GL_FLOAT, GL_FALSE, stride,
                               (const void *)(intptr_t)offsetof(HardwareVertex, u));
    }
    gl.BindVertexArray(0);
    gl.BindBuffer(GL_ARRAY_BUFFER, 0);
    gl.BindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    return true;
}

GLenum blend_factor(int factor) {
    switch (factor) {
    case NOCTURNE_TRIGL_BLEND_ZERO:
        return GL_ZERO;
    case NOCTURNE_TRIGL_BLEND_SRC_ALPHA:
        return GL_SRC_ALPHA;
    case NOCTURNE_TRIGL_BLEND_INV_SRC_ALPHA:
        return GL_ONE_MINUS_SRC_ALPHA;
    default:
        return GL_ONE;
    }
}

// --- the texture cache -------------------------------------------------------
//
// A texture is identified by its name and the dimension it is used at; the same
// name at two dimensions is two textures, which is why the original keeps four
// caches rather than one. Here the dimension is part of the key instead.
//
// The name is a NUL-terminated string, not the 16 characters SMRGLTextureBasic
// appears to declare. That record is a variable-length MRGL chunk — an 8-byte
// header and then the name — so 16 is where Ghidra stopped, not where the name
// ends. The original sizes its cache entries at 64 characters and compares them
// with strcmp, which is the length that has to be honoured: comparing a fixed 16
// bytes makes every pair of names sharing a 16-character prefix one texture, and
// asset names share prefixes constantly. The two then alternate in the slot as
// each refresh overwrites the other, which is seen as a texture briefly painting
// the wrong object.
//
// Open addressing with linear probing. A draw looks a texture up every time it
// changes one, so the linear scan the original does over its entries would cost
// a string compare per cached texture per draw.
const int kTextureSlots = 4096;
const int kTextureNameMax = 64; // the original's entry width

struct TextureSlot {
    char name[kTextureNameMax];
    int dimension; // 0 marks a free slot
    GLuint texture;
    unsigned used; // for eviction when the table fills
};

TextureSlot g_textures[kTextureSlots];
unsigned g_texture_clock = 0;
int g_texture_count = 0;

// The characters of a name that count: as many as a slot stores, the entry width
// less its terminator. A name longer than that is the same texture as its
// stored copy, or it would never be found again and be uploaded afresh each time.
const int kTextureNameSignificant = kTextureNameMax - 1;

unsigned name_hash(const char *name, int dimension) {
    // FNV-1a over the name plus the dimension.
    unsigned h = NOCTURNE_FNV1A_BASIS;
    for (int i = 0; i < kTextureNameSignificant && name[i] != '\0'; ++i) {
        h = nocturne_fnv1a_step(h, (unsigned char)name[i]);
    }
    return (h ^ (unsigned)dimension) * 16777619u;
}

bool same_name(const char *a, const char *b) {
    for (int i = 0; i < kTextureNameSignificant; ++i) {
        if (a[i] != b[i])
            return false;
        if (a[i] == '\0')
            return true;
    }
    return true;
}

// The table is never let fill (insert_slot evicts first), so a probe always
// reaches a free slot.
TextureSlot *find_slot(const char *name, int dimension) {
    unsigned index = name_hash(name, dimension) & (unsigned)(kTextureSlots - 1);
    for (;;) {
        TextureSlot &slot = g_textures[index];
        if (slot.dimension == 0)
            return nullptr;
        if (slot.dimension == dimension && same_name(slot.name, name))
            return &slot;
        index = (index + 1u) & (unsigned)(kTextureSlots - 1);
    }
}

// Called with the table all but full, so there is always an oldest.
void evict_least_recently_used() {
    int oldest = -1;
    for (int i = 0; i < kTextureSlots; ++i) {
        if (g_textures[i].dimension == 0)
            continue;
        if (oldest < 0 || g_textures[i].used < g_textures[oldest].used)
            oldest = i;
    }
    if (g_textures[oldest].texture != 0 && gl.DeleteTextures != nullptr) {
        gl.DeleteTextures(1, &g_textures[oldest].texture);
    }
    // Clearing a slot in an open-addressed table would cut the probe chains
    // that run through it, so the whole table is rebuilt from the survivors.
    std::vector<TextureSlot> survivors;
    survivors.reserve((size_t)g_texture_count);
    for (int i = 0; i < kTextureSlots; ++i) {
        if (i != oldest && g_textures[i].dimension != 0)
            survivors.push_back(g_textures[i]);
    }
    memset(g_textures, 0, sizeof(g_textures));
    g_texture_count = 0;
    for (const TextureSlot &survivor : survivors) {
        unsigned index =
            name_hash(survivor.name, survivor.dimension) & (unsigned)(kTextureSlots - 1);
        while (g_textures[index].dimension != 0) {
            index = (index + 1u) & (unsigned)(kTextureSlots - 1);
        }
        g_textures[index] = survivor;
        ++g_texture_count;
    }
}

TextureSlot *insert_slot(const char *name, int dimension) {
    if (g_texture_count >= kTextureSlots - 1) {
        evict_least_recently_used();
    }
    unsigned index = name_hash(name, dimension) & (unsigned)(kTextureSlots - 1);
    while (g_textures[index].dimension != 0) {
        index = (index + 1u) & (unsigned)(kTextureSlots - 1);
    }
    TextureSlot &slot = g_textures[index];
    // Terminated even when the source name is not: the comparison above stops at
    // the width, so a stored name must too.
    int length = 0;
    while (length < kTextureNameSignificant && name[length] != '\0') {
        slot.name[length] = name[length];
        ++length;
    }
    slot.name[length] = '\0';
    slot.dimension = dimension;
    slot.texture = 0;
    ++g_texture_count;
    return &slot;
}

// --- master depth ------------------------------------------------------------
// One framebuffer per slot, each carrying a depth renderbuffer the size of the
// scene. The engine reads its slot count from an ini key and the shipped
// configuration asks for few, so the table is small and filled lazily.
const int kMasterDepthSlots = 8;

struct MasterDepth {
    GLuint fbo = 0;
    GLuint depth = 0;
    int width = 0;
    int height = 0;
};

MasterDepth g_master_depth[kMasterDepthSlots];

// The scene's depth set aside across the HUD's overlay pass: not one of the
// engine's slots, so nothing the engine saves or restores can reach it.
MasterDepth g_held_depth;

// `m` made, or remade, at width x height; `slot` names it in the log, -1 for
// the held copy.
MasterDepth *ensure_depth_copy(MasterDepth &m, int slot, int width, int height) {
    if (gl.GenFramebuffers == nullptr || gl.BindFramebuffer == nullptr ||
        gl.GenRenderbuffers == nullptr || gl.RenderbufferStorage == nullptr ||
        gl.FramebufferRenderbuffer == nullptr || gl.BlitFramebuffer == nullptr) {
        return nullptr;
    }
    if (m.fbo != 0 && m.width == width && m.height == height)
        return &m;

    if (m.fbo != 0) {
        gl.DeleteFramebuffers(1, &m.fbo);
        gl.DeleteRenderbuffers(1, &m.depth);
        m.fbo = m.depth = 0;
    }
    gl.GenRenderbuffers(1, &m.depth);
    gl.BindRenderbuffer(GL_RENDERBUFFER, m.depth);
    gl.RenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, width, height);
    gl.BindRenderbuffer(GL_RENDERBUFFER, 0);

    gl.GenFramebuffers(1, &m.fbo);
    gl.BindFramebuffer(GL_FRAMEBUFFER, m.fbo);
    gl.FramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, m.depth);
    // Depth only: before GL 4.1 a framebuffer whose draw or read buffer names a
    // missing colour attachment is incomplete.
    gl.DrawBuffer(GL_NONE);
    gl.ReadBuffer(GL_NONE);
    const GLenum status = (gl.CheckFramebufferStatus != nullptr)
                              ? gl.CheckFramebufferStatus(GL_FRAMEBUFFER)
                              : (GLenum)GL_FRAMEBUFFER_COMPLETE;
    gl.BindFramebuffer(GL_FRAMEBUFFER, (GLuint)nocturne_gl_scene_fbo());
    if (status != GL_FRAMEBUFFER_COMPLETE) {
        DLOG("render", "trigl_gl: depth copy %d incomplete at %dx%d", slot, width, height);
        gl.DeleteFramebuffers(1, &m.fbo);
        gl.DeleteRenderbuffers(1, &m.depth);
        m.fbo = m.depth = 0;
        return nullptr;
    }
    m.width = width;
    m.height = height;
    return &m;
}

MasterDepth *ensure_master_depth(int slot, int width, int height) {
    if (slot < 0 || slot >= kMasterDepthSlots)
        return nullptr;
    return ensure_depth_copy(g_master_depth[slot], slot, width, height);
}

void release_depth_copy(MasterDepth &m) {
    if (m.fbo != 0 && gl.DeleteFramebuffers != nullptr)
        gl.DeleteFramebuffers(1, &m.fbo);
    if (m.depth != 0 && gl.DeleteRenderbuffers != nullptr)
        gl.DeleteRenderbuffers(1, &m.depth);
    m.fbo = m.depth = 0;
    m.width = m.height = 0;
}

// --- a rectangle of colour set aside -----------------------------------------
struct HeldColor {
    GLuint fbo = 0;
    GLuint color = 0;
    int left = 0;
    int bottom = 0;
    int width = 0;
    int height = 0;
};

HeldColor g_held_colors[NOCTURNE_TRIGL_HELD_COLORS];

void release_held_color(HeldColor &held) {
    if (held.fbo != 0) {
        gl.DeleteFramebuffers(1, &held.fbo);
        gl.DeleteRenderbuffers(1, &held.color);
    }
    held = HeldColor();
}

// The copy at `width` by `height`, left bound. The entry points are ones gl_api
// requires of a context.
bool ensure_held_color(HeldColor &held, int width, int height) {
    if (held.fbo != 0 && held.width == width && held.height == height)
        return true;
    release_held_color(held);
    gl.GenRenderbuffers(1, &held.color);
    gl.BindRenderbuffer(GL_RENDERBUFFER, held.color);
    gl.RenderbufferStorage(GL_RENDERBUFFER, GL_RGBA8, width, height);
    gl.BindRenderbuffer(GL_RENDERBUFFER, 0);
    gl.GenFramebuffers(1, &held.fbo);
    gl.BindFramebuffer(GL_FRAMEBUFFER, held.fbo);
    gl.FramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, held.color);
    held.width = width;
    held.height = height;
    if (gl.CheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE)
        return true;
    DLOG("render", "trigl_gl: colour copy incomplete at %dx%d", width, height);
    release_held_color(held);
    return false;
}

// --- images ------------------------------------------------------------------
std::vector<GLuint> g_images;
unsigned g_image_epoch = 0;

// Uploads into `texture` with the draws' own binding put back after, for the
// reason nocturne_trigl_gl_texture gives.
class UploadTo {
public:
    explicit UploadTo(GLuint texture) {
        gl.ActiveTexture(GL_TEXTURE0);
        gl.GetIntegerv(GL_TEXTURE_BINDING_2D, &previous_);
        gl.BindTexture(GL_TEXTURE_2D, texture);
        gl.PixelStorei(GL_UNPACK_ALIGNMENT, 4);
    }
    ~UploadTo() {
        gl.BindTexture(GL_TEXTURE_2D, (GLuint)previous_);
    }
    UploadTo(const UploadTo &) = delete;
    UploadTo &operator=(const UploadTo &) = delete;

private:
    GLint previous_ = 0;
};

// --- the depth behind a stack of layers --------------------------------------
// A copy the shader can read, which a renderbuffer is not and the target being
// drawn to must not be. Its unit is its own: 0 is the draws'.
const int kLayerDepthUnit = 1;

struct LayerDepth {
    GLuint fbo = 0;
    GLuint texture = 0;
    int width = 0;
    int height = 0;
};

LayerDepth g_layer_depth;

void release_layer_depth() {
    if (g_layer_depth.fbo != 0) {
        gl.DeleteFramebuffers(1, &g_layer_depth.fbo);
        gl.DeleteTextures(1, &g_layer_depth.texture);
    }
    g_layer_depth = LayerDepth();
}

// The texture and its framebuffer at the target's size, the texture left bound
// to its unit. The entry points are ones gl_api requires of a context.
bool ensure_layer_depth() {
    gl.ActiveTexture(GL_TEXTURE0 + kLayerDepthUnit);
    if (g_layer_depth.fbo != 0 && g_layer_depth.width == g_target_width &&
        g_layer_depth.height == g_target_height) {
        gl.BindTexture(GL_TEXTURE_2D, g_layer_depth.texture);
        return true;
    }
    release_layer_depth();
    gl.GenTextures(1, &g_layer_depth.texture);
    gl.BindTexture(GL_TEXTURE_2D, g_layer_depth.texture);
    gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    // The scene's own depth format, or the two could not be copied between.
    gl.TexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, g_target_width, g_target_height, 0,
                  GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, nullptr);
    gl.GenFramebuffers(1, &g_layer_depth.fbo);
    gl.BindFramebuffer(GL_FRAMEBUFFER, g_layer_depth.fbo);
    gl.FramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D,
                            g_layer_depth.texture, 0);
    gl.DrawBuffer(GL_NONE);
    gl.ReadBuffer(GL_NONE);
    g_layer_depth.width = g_target_width;
    g_layer_depth.height = g_target_height;
    if (gl.CheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE)
        return true;
    DLOG("render", "trigl_gl: layer depth incomplete at %dx%d", g_target_width, g_target_height);
    release_layer_depth();
    return false;
}

// Copy what the scene's depth is now, for the layers about to be drawn over it.
bool take_layer_depth() {
    const GLuint scene = (GLuint)nocturne_gl_scene_fbo();
    if (!g_ready || scene == 0 || g_target_width <= 0 || g_loc_layer_fade < 0)
        return false;
    const bool made = ensure_layer_depth();
    gl.ActiveTexture(GL_TEXTURE0);
    if (made) {
        gl.BindFramebuffer(GL_READ_FRAMEBUFFER, scene);
        gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, g_layer_depth.fbo);
        gl.BlitFramebuffer(0, 0, g_target_width, g_target_height, 0, 0, g_target_width,
                           g_target_height, GL_DEPTH_BUFFER_BIT, GL_NEAREST);
        gl.UseProgram(g_program);
        gl.Uniform1i(g_loc_layer_depth, kLayerDepthUnit);
        gl.UseProgram(0);
    }
    gl.BindFramebuffer(GL_FRAMEBUFFER, scene);
    return made;
}

// Whether the stack being drawn has one.
bool g_layer_depth_taken = false;

} // namespace

int nocturne_trigl_gl_init(void) {
    if (g_ready)
        return 1;
    if (g_tried)
        return 0;
    g_tried = true;

    if (!have_entry_points()) {
        DLOG("render", "trigl_gl: the driver is missing entry points the renderer needs");
        return 0;
    }
    if (!build_program())
        return 0;
    if (!build_vertex_array())
        return 0;

    memset(g_textures, 0, sizeof(g_textures));
    g_texture_count = 0;
    g_current_valid = false;
    g_ready = true;
    return 1;
}

int nocturne_trigl_gl_ready(void) {
    return g_ready ? 1 : 0;
}

void nocturne_trigl_gl_shutdown(void) {
    nocturne_trigl_gl_release_textures();
    if (g_vao != 0 && gl.DeleteVertexArrays != nullptr)
        gl.DeleteVertexArrays(1, &g_vao);
    if (g_vbo != 0 && gl.DeleteBuffers != nullptr)
        gl.DeleteBuffers(1, &g_vbo);
    if (g_ibo != 0 && gl.DeleteBuffers != nullptr)
        gl.DeleteBuffers(1, &g_ibo);
    if (g_program != 0 && gl.DeleteProgram != nullptr)
        gl.DeleteProgram(g_program);
    std::vector<HardwareVertex>().swap(g_scratch);
    g_vao = g_vbo = g_ibo = g_program = 0;
    g_vbo_capacity = g_ibo_capacity = 0;
    // What the program was told went with it: there is no target until the next
    // one is told its size, it has no fog colour, and it starts with reflections
    // off and no layer. The chained texture's name may be handed out again to
    // another image.
    g_target_width = g_target_height = 0;
    g_fog_color_dirty = true;
    g_envmap_mode = 0;
    g_layer_told = 0;
    g_layer_fade_told = 0.0f;
    g_envmap_chained = 0;
    g_ready = false;
    g_tried = false;
    g_current_valid = false;
}

void nocturne_trigl_gl_invalidate_state(void) {
    g_current_valid = false;
    ++g_state_epoch;
}

unsigned nocturne_trigl_gl_state_epoch(void) {
    return g_state_epoch;
}

void nocturne_trigl_gl_enable_depth_write(void) {
    gl.DepthMask(GL_TRUE);
    g_current.depth_write_enabled = 1;
    // The entry points' own record of the last draw is stale too; without this a
    // draw matching it returns before the state is applied at all.
    ++g_state_epoch;
}

void nocturne_trigl_gl_set_target_size(int width, int height) {
    if (!g_ready || width <= 0 || height <= 0)
        return;
    g_target_width = width;
    g_target_height = height;
    // Pixels to clip space, column major. x grows right from 0, y grows DOWN
    // from 0 as the engine reports it, and depth arrives already normalised to
    // 0..1 where clip space wants -1..1.
    const float m[16] = {
        2.0f / (float)width,
        0.0f,
        0.0f,
        0.0f,
        0.0f,
        -2.0f / (float)height,
        0.0f,
        0.0f,
        0.0f,
        0.0f,
        2.0f,
        0.0f,
        -1.0f,
        1.0f,
        -1.0f,
        1.0f,
    };
    gl.UseProgram(g_program);
    if (g_loc_projection >= 0)
        gl.UniformMatrix4fv(g_loc_projection, 1, GL_FALSE, m);
    gl.UseProgram(0);
}

void nocturne_trigl_gl_set_fog_color(float r, float g, float b) {
    g_fog_color[0] = r;
    g_fog_color[1] = g;
    g_fog_color[2] = b;
    g_fog_color_dirty = true;
}

void nocturne_trigl_gl_apply_state(const NocturneTriglPipelineState *state) {
    if (!g_ready)
        return;
    const bool first = !g_current_valid;

    if (first || state->blend_enabled != g_current.blend_enabled) {
        if (state->blend_enabled)
            gl.Enable(GL_BLEND);
        else
            gl.Disable(GL_BLEND);
    }
    if (first || state->src_blend != g_current.src_blend ||
        state->dst_blend != g_current.dst_blend) {
        gl.BlendFunc(blend_factor(state->src_blend), blend_factor(state->dst_blend));
    }
    if (first || state->depth_test_enabled != g_current.depth_test_enabled) {
        if (state->depth_test_enabled)
            gl.Enable(GL_DEPTH_TEST);
        else
            gl.Disable(GL_DEPTH_TEST);
    }
    if (first || state->depth_write_enabled != g_current.depth_write_enabled) {
        gl.DepthMask(state->depth_write_enabled ? GL_TRUE : GL_FALSE);
    }
    if (first || state->depth_func != g_current.depth_func) {
        gl.DepthFunc(state->depth_func == NOCTURNE_TRIGL_DEPTH_LEQUAL ? GL_LEQUAL : GL_ALWAYS);
    }

    // A blended draw that also tests depth is an overlay: a pass laid over
    // geometry already drawn at that depth, which is how the game reflects an
    // environment map onto a surface that carries its own texture. LEQUAL is
    // meant to let it win the tie, and it only does when both passes interpolate
    // the same depth. They do not — the overlay covers a different mesh of the
    // same surface — so the winner alternates per pixel and the overlay comes out
    // hatched, which on Svetlana's blades is the black speckle that reaches the
    // screen. A bias toward the viewer settles the tie without changing how the
    // pass sorts against anything genuinely in front of or behind it.
    const bool overlay = overlay_bias() && state->blend_enabled && state->depth_test_enabled;
    if (first || overlay != g_overlay_biased) {
        if (overlay) {
            gl.Enable(GL_POLYGON_OFFSET_FILL);
            gl.PolygonOffset(-1.0f, -1.0f);
        } else {
            gl.Disable(GL_POLYGON_OFFSET_FILL);
        }
        g_overlay_biased = overlay;
    }

    // Shading, texture enable, alpha test and fog are the shader's business,
    // not the pipeline's.
    gl.UseProgram(g_program);
    if (first || state->texture_enabled != g_current.texture_enabled) {
        if (g_loc_tex_enabled >= 0)
            gl.Uniform1i(g_loc_tex_enabled, state->texture_enabled);
    }
    if (first || state->modulate_texture_alpha != g_current.modulate_texture_alpha) {
        if (g_loc_modulate_alpha >= 0) {
            gl.Uniform1i(g_loc_modulate_alpha, state->modulate_texture_alpha);
        }
    }
    if (first || state->alpha_test_enabled != g_current.alpha_test_enabled) {
        if (g_loc_alpha_test >= 0)
            gl.Uniform1i(g_loc_alpha_test, state->alpha_test_enabled);
    }
    const int fog = state->fog_enabled && vertex_fog();
    if (first || fog != (g_current.fog_enabled && vertex_fog())) {
        if (g_loc_fog_enabled >= 0)
            gl.Uniform1i(g_loc_fog_enabled, fog);
    }
    if (g_loc_debug >= 0)
        gl.Uniform1i(g_loc_debug, debug_mode());
    if (g_fog_color_dirty && g_loc_fog_color >= 0) {
        gl.Uniform3f(g_loc_fog_color, g_fog_color[0], g_fog_color[1], g_fog_color[2]);
        g_fog_color_dirty = false;
    }

    g_current = *state;
    g_current_valid = true;
}

unsigned nocturne_trigl_gl_texture_cached(const char *name, int dimension) {
    if (!g_ready || name == nullptr || dimension <= 0)
        return 0;
    TextureSlot *slot = find_slot(name, dimension);
    if (slot == nullptr)
        return 0;
    slot->used = ++g_texture_clock;
    return slot->texture;
}

unsigned nocturne_trigl_gl_texture(const char *name, int dimension, const unsigned *rgba,
                                   int mipmapped, int refresh) {
    if (!g_ready || name == nullptr || dimension <= 0)
        return 0;

    TextureSlot *slot = find_slot(name, dimension);
    const bool fresh = (slot == nullptr);
    if (fresh)
        slot = insert_slot(name, dimension);
    slot->used = ++g_texture_clock;
    if (!fresh && !refresh)
        return slot->texture;
    if (rgba == nullptr)
        return slot->texture;

    if (slot->texture == 0) {
        gl.GenTextures(1, &slot->texture);
        if (slot->texture == 0)
            return 0;
    }

    // Uploading has to bind, and this runs between draws rather than as part of
    // one: the engine names the next texture while the polygons of the previous
    // are still sitting in the batch, undrawn. Leaving the upload's binding in
    // place means the flush that starts the next draw sends that pending run out
    // wearing the image just uploaded — a whole contiguous piece of one model
    // covered in another's, on frames that upload and gone on the next. So the
    // binding is put back; an upload is not allowed to be a state change.
    gl.ActiveTexture(GL_TEXTURE0);
    GLint previous = 0;
    if (gl.GetIntegerv != nullptr)
        gl.GetIntegerv(GL_TEXTURE_BINDING_2D, &previous);
    gl.BindTexture(GL_TEXTURE_2D, slot->texture);
    gl.PixelStorei(GL_UNPACK_ALIGNMENT, 4);
    // The expansion produces 0xAARRGGBB words, which on a little-endian host is
    // B,G,R,A in memory — GL_BGRA, not GL_RGBA.
    gl.TexImage2D(GL_TEXTURE_2D, 0, NOCTURNE_GL_INTERNAL_BGRA8, dimension, dimension, 0, GL_BGRA,
                  GL_UNSIGNED_BYTE, rgba);
    if (mipmapped && mipmaps() && gl.GenerateMipmap != nullptr) {
        gl.GenerateMipmap(GL_TEXTURE_2D);
    } else {
        // Without a chain the texture must say so, or a mip-filtered sampler
        // finds it incomplete and the draw silently loses its texture.
        gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, 0);
        gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
        // An upload takes the chain away again, so a reflection that had one has
        // to be given it back rather than sampled as though it still had it.
        if (slot->texture == g_envmap_chained)
            g_envmap_chained = 0;
    }
    gl.BindTexture(GL_TEXTURE_2D, (GLuint)previous);
    return slot->texture;
}

void nocturne_trigl_envmap_pass_begin(void) {
    ++g_envmap_pass;
}
void nocturne_trigl_envmap_pass_end(void) {
    if (g_envmap_pass > 0)
        --g_envmap_pass;
}

void nocturne_trigl_gl_bind_texture(unsigned texture) {
    if (!g_ready)
        return;
    gl.ActiveTexture(GL_TEXTURE0);
    gl.BindTexture(GL_TEXTURE_2D, (GLuint)texture);
    // Marking one texture is a question asked of a frame already on screen —
    // which of these pixels came from that image — so it is chosen by the name
    // the draw list prints rather than by rebuilding with something set. Pushed
    // here because this is where the choice is known; the program is current by
    // now, apply_state having run first, so the uniform lands on it.
    if (nocturne_trigl_paint_texture != 0 && g_loc_debug >= 0) {
        const int paint = ((unsigned)nocturne_trigl_paint_texture == texture)
                              ? nocturne_trigl_paint_mode()
                              : debug_mode();
        gl.Uniform1i(g_loc_debug, paint);
    }

    // Which draws are reflections is something only the pass emitting them knows,
    // so it says so and this reads the answer. Pushed per bind for the same reason
    // the mark is: this is where it is known.
    const bool is_envmap = g_envmap_pass > 0;
    const int envmap_mode = is_envmap ? nocturne_trigl_envmap : 0;
    if (g_loc_envmap >= 0 && envmap_mode != g_envmap_mode) {
        gl.Uniform1i(g_loc_envmap, envmap_mode);
        g_envmap_mode = envmap_mode;
    }
    // Sampling a coarser level needs levels to sample. The upload declares one
    // level and says so, which is what keeps an ordinary texture from coming out
    // incomplete, so the chain is built here for the one image that wants it, and
    // once — a captured backdrop is uploaded rarely and the id changes when it is.
    if (is_envmap && texture != 0 && (nocturne_trigl_envmap & 2) != 0 &&
        texture != g_envmap_chained && gl.GenerateMipmap != nullptr) {
        gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 1000);
        gl.GenerateMipmap(GL_TEXTURE_2D);
        g_envmap_chained = texture;
        DLOG("render", "trigl_gl: built a mip chain for the reflection (texture %u)",
             (unsigned)texture);
    }
    if (texture != 0) {
        // A mip filter is only asked for when there is a chain to sample. With
        // one level the minification filter is the magnification filter, which
        // is what keeps a minified surface as detailed as the engine's own
        // renderer draws it.
        // A blurred reflection asks for a level that is not the base one, and a
        // sampler with no mip filter ignores the request, so the one texture that
        // has a chain is also the one allowed to filter across it.
        const bool blurred = (texture == g_envmap_chained);
        const bool chained =
            blurred || ((g_current.mip_filter == NOCTURNE_TRIGL_MIP_LINEAR) && mipmaps());
        const GLint min_filter =
            chained
                ? (blurred || g_current.min_filter == NOCTURNE_TRIGL_FILTER_LINEAR
                       ? GL_LINEAR_MIPMAP_LINEAR
                       : GL_NEAREST_MIPMAP_LINEAR)
                : (g_current.min_filter == NOCTURNE_TRIGL_FILTER_LINEAR ? GL_LINEAR : GL_NEAREST);
        const GLint mag_filter = (blurred || g_current.mag_filter == NOCTURNE_TRIGL_FILTER_LINEAR)
                                     ? GL_LINEAR
                                     : GL_NEAREST;
        gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, min_filter);
        gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, mag_filter);
        // Clamped, which is the addressing mode the engine asks for: it sets
        // TEXTUREADDRESS to CLAMP once when the device comes up and never
        // changes it. Repeating instead sends a coordinate that strays outside
        // 0..1 to the opposite edge of the image rather than holding it at the
        // near one, so a surface whose coordinates run a little past the end
        // takes a band of some unrelated part of its own texture.
        gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    }
}

const char *nocturne_trigl_gl_renderer_name(void) {
    static char name[128] = "";
    if (name[0] == '\0' && gl.GetString != nullptr) {
        const char *reported = (const char *)gl.GetString(GL_RENDERER);
        if (reported != nullptr)
            snprintf(name, sizeof(name), "%s", reported);
    }
    return (name[0] != '\0') ? name : "OpenGL";
}

void nocturne_trigl_gl_release_textures(void) {
    for (int i = 0; i < kTextureSlots; ++i) {
        if (g_textures[i].texture != 0 && gl.DeleteTextures != nullptr) {
            gl.DeleteTextures(1, &g_textures[i].texture);
        }
    }
    memset(g_textures, 0, sizeof(g_textures));
    g_texture_count = 0;
    g_texture_clock = 0;
    for (GLuint image : g_images)
        gl.DeleteTextures(1, &image);
    g_images.clear();
    ++g_image_epoch;
}

unsigned nocturne_trigl_gl_image(int width, int height, const unsigned *pixels) {
    if (!g_ready || width <= 0 || height <= 0)
        return 0;
    GLuint image = 0;
    gl.GenTextures(1, &image);
    if (image == 0)
        return 0;
    const UploadTo upload(image);
    gl.TexImage2D(GL_TEXTURE_2D, 0, NOCTURNE_GL_INTERNAL_BGRA8, width, height, 0, GL_BGRA,
                  GL_UNSIGNED_BYTE, pixels);
    // One level, said to be one, or the sampler finds the image incomplete.
    gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, 0);
    gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
    g_images.push_back(image);
    return image;
}

void nocturne_trigl_gl_image_part(unsigned image, int left, int top, int width, int height,
                                  const unsigned *pixels) {
    const UploadTo upload(image);
    gl.TexSubImage2D(GL_TEXTURE_2D, 0, left, top, width, height, GL_BGRA, GL_UNSIGNED_BYTE, pixels);
}

void nocturne_trigl_gl_free_image(unsigned image) {
    const auto kept = std::remove(g_images.begin(), g_images.end(), (GLuint)image);
    if (kept == g_images.end())
        return;
    g_images.erase(kept, g_images.end());
    const GLuint name = image;
    gl.DeleteTextures(1, &name);
}

unsigned nocturne_trigl_gl_image_epoch(void) {
    return g_image_epoch;
}

int nocturne_trigl_gl_dump_texture(const char *name, int dimension, const char *path) {
    if (!g_ready || name == nullptr || gl.GetTexImage == nullptr)
        return 0;
    TextureSlot *slot = find_slot(name, dimension);
    if (slot == nullptr || slot->texture == 0)
        return 0;

    std::vector<unsigned char> pixels((size_t)dimension * (size_t)dimension * 4u);
    gl.ActiveTexture(GL_TEXTURE0);
    GLint previous = 0;
    gl.GetIntegerv(GL_TEXTURE_BINDING_2D, &previous);
    gl.BindTexture(GL_TEXTURE_2D, slot->texture);
    gl.GetTexImage(GL_TEXTURE_2D, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
    gl.BindTexture(GL_TEXTURE_2D, (GLuint)previous);

    // Without a path, the host's temporary directory: /tmp is not one everywhere.
    std::error_code ec;
    const std::string fallback =
        (std::filesystem::temp_directory_path(ec) / "trigl_texture.ppm").string();
    FILE *fp = fopen((path != nullptr) ? path : fallback.c_str(), "wb");
    if (fp == nullptr)
        return 0;
    // The alpha is carried in the comment rather than dropped silently: a colour
    // key that made the wrong texels transparent looks like foreign pixels on
    // the model, and would be invisible in an opaque dump.
    int keyed = 0;
    for (int i = 0; i < dimension * dimension; ++i) {
        if (pixels[i * 4 + 3] == 0)
            ++keyed;
    }
    fprintf(fp, "P6\n# %s dim=%d transparent_texels=%d\n%d %d\n255\n", name, dimension, keyed,
            dimension, dimension);
    for (int i = 0; i < dimension * dimension; ++i) {
        fwrite(&pixels[(size_t)i * 4], 1, 3, fp);
    }
    fclose(fp);
    return dimension;
}

void nocturne_trigl_gl_report_textures(void *report_file) {
    FILE *fp = (FILE *)report_file;
    if (fp == nullptr)
        return;
    fprintf(fp, "\ntexture cache: %d of %d resident\n", g_texture_count, kTextureSlots);
    fprintf(fp, "%-6s %-40s %5s %8s %10s\n", "slot", "name", "dim", "gl", "used");
    for (int i = 0; i < kTextureSlots; ++i) {
        if (g_textures[i].dimension == 0)
            continue;
        fprintf(fp, "%-6d %-40s %5d %8u %10u\n", i, g_textures[i].name, g_textures[i].dimension,
                (unsigned)g_textures[i].texture, g_textures[i].used);
    }
    // Two entries sharing a GL texture would mean the cache handed the same
    // image to two names, which is the shape of an object wearing another
    // object's texture. Reported rather than left to be spotted by eye.
    for (int i = 0; i < kTextureSlots; ++i) {
        if (g_textures[i].dimension == 0 || g_textures[i].texture == 0)
            continue;
        for (int j = i + 1; j < kTextureSlots; ++j) {
            if (g_textures[j].texture != g_textures[i].texture)
                continue;
            fprintf(fp, "SHARED gl=%u between '%s'(%d) and '%s'(%d)\n",
                    (unsigned)g_textures[i].texture, g_textures[i].name, g_textures[i].dimension,
                    g_textures[j].name, g_textures[j].dimension);
        }
    }
}

int nocturne_trigl_gl_save_depth(int slot, int width, int height) {
    if (!g_ready)
        return 0;
    const GLuint scene = (GLuint)nocturne_gl_scene_fbo();
    if (scene == 0)
        return 0;
    MasterDepth *m = ensure_master_depth(slot, width, height);
    if (m == nullptr)
        return 0;
    ++nocturne_trigl_stats.depth_saves;

    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, scene);
    gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, m->fbo);
    gl.BlitFramebuffer(0, 0, width, height, 0, 0, width, height, GL_DEPTH_BUFFER_BIT, GL_NEAREST);
    gl.BindFramebuffer(GL_FRAMEBUFFER, scene);
    return 1;
}

int nocturne_trigl_gl_restore_depth(int slot, int left, int top, int right, int bottom, int width,
                                    int height) {
    if (!g_ready)
        return 0;
    const GLuint scene = (GLuint)nocturne_gl_scene_fbo();
    if (scene == 0)
        return 0;
    if (slot < 0 || slot >= kMasterDepthSlots)
        return 0;
    MasterDepth &m = g_master_depth[slot];
    if (m.fbo == 0)
        return 0;

    ++nocturne_trigl_stats.depth_restores;
    if (right > nocturne_trigl_stats.depth_rect_max_x) {
        nocturne_trigl_stats.depth_rect_max_x = right;
    }
    if (bottom > nocturne_trigl_stats.depth_rect_max_y) {
        nocturne_trigl_stats.depth_rect_max_y = bottom;
    }

    // Top-down to bottom-up. An empty rectangle is nothing to do rather than a
    // failure — the engine asks for one when nothing moved.
    const GLint x0 = left;
    const GLint x1 = right;
    const GLint y0 = height - bottom;
    const GLint y1 = height - top;
    if (x1 <= x0 || y1 <= y0)
        return 1;
    (void)width;

    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, m.fbo);
    gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, scene);
    gl.BlitFramebuffer(x0, y0, x1, y1, x0, y0, x1, y1, GL_DEPTH_BUFFER_BIT, GL_NEAREST);
    gl.BindFramebuffer(GL_FRAMEBUFFER, scene);
    return 1;
}

void nocturne_trigl_gl_release_depth(void) {
    for (int i = 0; i < kMasterDepthSlots; ++i)
        release_depth_copy(g_master_depth[i]);
    release_depth_copy(g_held_depth);
    for (HeldColor &held : g_held_colors)
        release_held_color(held);
    release_layer_depth();
}

void nocturne_trigl_gl_release_color(int place) {
    release_held_color(g_held_colors[place]);
}

int nocturne_trigl_gl_hold_color(int place, int left, int bottom, int width, int height) {
    const GLuint scene = (GLuint)nocturne_gl_scene_fbo();
    if (!g_ready || scene == 0 || width <= 0 || height <= 0)
        return 0;
    HeldColor &held = g_held_colors[place];
    const bool made = ensure_held_color(held, width, height);
    if (made) {
        held.left = left;
        held.bottom = bottom;
        gl.BindFramebuffer(GL_READ_FRAMEBUFFER, scene);
        gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, held.fbo);
        gl.BlitFramebuffer(left, bottom, left + width, bottom + height, 0, 0, width, height,
                           GL_COLOR_BUFFER_BIT, GL_NEAREST);
    }
    gl.BindFramebuffer(GL_FRAMEBUFFER, scene);
    return made ? 1 : 0;
}

int nocturne_trigl_gl_return_color(int place) {
    const GLuint scene = (GLuint)nocturne_gl_scene_fbo();
    const HeldColor &held = g_held_colors[place];
    if (scene == 0 || held.fbo == 0)
        return 0;
    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, held.fbo);
    gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, scene);
    gl.BlitFramebuffer(0, 0, held.width, held.height, held.left, held.bottom,
                       held.left + held.width, held.bottom + held.height, GL_COLOR_BUFFER_BIT,
                       GL_NEAREST);
    gl.BindFramebuffer(GL_FRAMEBUFFER, scene);
    return 1;
}

int nocturne_trigl_gl_hold_depth(int width, int height) {
    if (!g_ready)
        return 0;
    const GLuint scene = (GLuint)nocturne_gl_scene_fbo();
    if (scene == 0)
        return 0;
    MasterDepth *m = ensure_depth_copy(g_held_depth, -1, width, height);
    if (m == nullptr)
        return 0;
    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, scene);
    gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, m->fbo);
    gl.BlitFramebuffer(0, 0, width, height, 0, 0, width, height, GL_DEPTH_BUFFER_BIT, GL_NEAREST);
    gl.BindFramebuffer(GL_FRAMEBUFFER, scene);
    return 1;
}

int nocturne_trigl_gl_return_depth(int width, int height) {
    if (!g_ready)
        return 0;
    const GLuint scene = (GLuint)nocturne_gl_scene_fbo();
    if (scene == 0 || g_held_depth.fbo == 0)
        return 0;
    gl.BindFramebuffer(GL_READ_FRAMEBUFFER, g_held_depth.fbo);
    gl.BindFramebuffer(GL_DRAW_FRAMEBUFFER, scene);
    gl.BlitFramebuffer(0, 0, width, height, 0, 0, width, height, GL_DEPTH_BUFFER_BIT, GL_NEAREST);
    gl.BindFramebuffer(GL_FRAMEBUFFER, scene);
    return 1;
}

void nocturne_trigl_gl_draw_batch(const NocturneTriglBatch *batch) {
    if (!g_ready || batch->vertex_count <= 0 || batch->index_count <= 0)
        return;
    if (g_scratch.size() < (size_t)batch->vertex_count) {
        g_scratch.resize((size_t)batch->vertex_count);
    }
    // Set together, so a width means a target.
    if (g_target_width > 0)
        gl.Viewport(0, 0, g_target_width, g_target_height);

    // Premultiply by w so the perspective divide reproduces the engine's own
    // projection and leaves the texture coordinates perspective correct.
    for (int i = 0; i < batch->vertex_count; ++i) {
        const NocturneTriglScreenVertex &src = batch->vertices[i];
        HardwareVertex &dst = g_scratch[(size_t)i];
        const float w = (src.rhw != 0.0f) ? (1.0f / src.rhw) : 1.0f;
        dst.x = src.x * w;
        dst.y = src.y * w;
        dst.z = src.z * w;
        dst.w = w;
        dst.diffuse[0] = (unsigned char)((src.diffuse >> 16) & 0xff);
        dst.diffuse[1] = (unsigned char)((src.diffuse >> 8) & 0xff);
        dst.diffuse[2] = (unsigned char)(src.diffuse & 0xff);
        dst.diffuse[3] = (unsigned char)((src.diffuse >> 24) & 0xff);
        dst.specular[0] = (unsigned char)((src.specular >> 16) & 0xff);
        dst.specular[1] = (unsigned char)((src.specular >> 8) & 0xff);
        dst.specular[2] = (unsigned char)(src.specular & 0xff);
        dst.specular[3] = (unsigned char)((src.specular >> 24) & 0xff);
        dst.u = src.u;
        dst.v = src.v;
    }

    gl.BindVertexArray(g_vao);

    const size_t vertex_bytes = sizeof(HardwareVertex) * (size_t)batch->vertex_count;
    gl.BindBuffer(GL_ARRAY_BUFFER, g_vbo);
    if (vertex_bytes > g_vbo_capacity) {
        gl.BufferData(GL_ARRAY_BUFFER, (GLsizeiptr)vertex_bytes, g_scratch.data(), GL_STREAM_DRAW);
        g_vbo_capacity = vertex_bytes;
    } else {
        // Orphan first: a fresh allocation lets the driver write without
        // waiting on the previous draw to retire.
        gl.BufferData(GL_ARRAY_BUFFER, (GLsizeiptr)g_vbo_capacity, nullptr, GL_STREAM_DRAW);
        if (gl.BufferSubData != nullptr) {
            gl.BufferSubData(GL_ARRAY_BUFFER, 0, (GLsizeiptr)vertex_bytes, g_scratch.data());
        } else {
            gl.BufferData(GL_ARRAY_BUFFER, (GLsizeiptr)vertex_bytes, g_scratch.data(),
                          GL_STREAM_DRAW);
        }
    }

    const size_t index_bytes = sizeof(unsigned short) * (size_t)batch->index_count;
    gl.BindBuffer(GL_ELEMENT_ARRAY_BUFFER, g_ibo);
    if (index_bytes > g_ibo_capacity) {
        gl.BufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr)index_bytes, batch->indices,
                      GL_STREAM_DRAW);
        g_ibo_capacity = index_bytes;
    } else {
        gl.BufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr)g_ibo_capacity, nullptr, GL_STREAM_DRAW);
        if (gl.BufferSubData != nullptr) {
            gl.BufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, (GLsizeiptr)index_bytes, batch->indices);
        } else {
            gl.BufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr)index_bytes, batch->indices,
                          GL_STREAM_DRAW);
        }
    }

    gl.UseProgram(g_program);
    if (g_loc_layer >= 0 && g_layer != g_layer_told) {
        gl.Uniform1i(g_loc_layer, g_layer);
        g_layer_told = g_layer;
    }
    if (g_layer_fade != g_layer_fade_told) {
        gl.Uniform1f(g_loc_layer_fade, g_layer_fade);
        g_layer_fade_told = g_layer_fade;
    }
    gl.DrawElements(GL_TRIANGLES, (GLsizei)batch->index_count, GL_UNSIGNED_SHORT, nullptr);

    gl.BindVertexArray(0);
    gl.UseProgram(0);
}

void nocturne_trigl_gl_set_layer(int layer, float reach) {
    if (layer == 0)
        g_layer_depth_taken = false;
    else if (g_layer == 0)
        g_layer_depth_taken = take_layer_depth();
    g_layer = layer;
    g_layer_fade = (g_layer_depth_taken && reach > 0.0f) ? 1.0f / reach : 0.0f;
}

#else // !NOCTURNE_GL_PRESENT

#include "renderer/trigl_gl.h"

extern "C" int nocturne_trigl_vertex_fog = 0;
extern "C" int nocturne_trigl_mipmaps = 0;
extern "C" int nocturne_trigl_debug = 0;
extern "C" int nocturne_trigl_paint_texture = 0;
extern "C" int nocturne_trigl_paint_view = 6;
extern "C" int nocturne_trigl_paint_depth = 0;
extern "C" int nocturne_trigl_overlay_bias = 0;
extern "C" int nocturne_trigl_envmap = 0;
extern "C" NocturneTriglStats nocturne_trigl_stats = {};
extern "C" void nocturne_trigl_stats_reset(void) {}
int nocturne_trigl_gl_init(void) {
    return 0;
}
int nocturne_trigl_gl_ready(void) {
    return 0;
}
void nocturne_trigl_gl_shutdown(void) {}
void nocturne_trigl_gl_set_target_size(int, int) {}
void nocturne_trigl_gl_set_fog_color(float, float, float) {}
void nocturne_trigl_gl_apply_state(const NocturneTriglPipelineState *) {}
void nocturne_trigl_gl_invalidate_state(void) {}
void nocturne_trigl_gl_enable_depth_write(void) {}
unsigned nocturne_trigl_gl_state_epoch(void) {
    return 0;
}
unsigned nocturne_trigl_gl_texture(const char *, int, const unsigned *, int, int) {
    return 0;
}
unsigned nocturne_trigl_gl_texture_cached(const char *, int) {
    return 0;
}
void nocturne_trigl_gl_bind_texture(unsigned) {}
void nocturne_trigl_envmap_pass_begin(void) {}
void nocturne_trigl_envmap_pass_end(void) {}
void nocturne_trigl_gl_release_textures(void) {}
void nocturne_trigl_gl_report_textures(void *) {}
int nocturne_trigl_gl_dump_texture(const char *, int, const char *) {
    return 0;
}
const char *nocturne_trigl_gl_renderer_name(void) {
    return "OpenGL";
}
int nocturne_trigl_gl_save_depth(int, int, int) {
    return 0;
}
int nocturne_trigl_gl_restore_depth(int, int, int, int, int, int, int) {
    return 0;
}
void nocturne_trigl_gl_release_depth(void) {}
int nocturne_trigl_gl_hold_depth(int, int) {
    return 0;
}
int nocturne_trigl_gl_return_depth(int, int) {
    return 0;
}
int nocturne_trigl_gl_hold_color(int, int, int, int, int) {
    return 0;
}
int nocturne_trigl_gl_return_color(int) {
    return 0;
}
void nocturne_trigl_gl_release_color(int) {}
unsigned nocturne_trigl_gl_image(int, int, const unsigned *) {
    return 0;
}
void nocturne_trigl_gl_image_part(unsigned, int, int, int, int, const unsigned *) {}
void nocturne_trigl_gl_free_image(unsigned) {}
unsigned nocturne_trigl_gl_image_epoch(void) {
    return 0;
}
void nocturne_trigl_gl_draw_batch(const NocturneTriglBatch *) {}
void nocturne_trigl_gl_set_layer(int, float) {}

#endif // NOCTURNE_GL_PRESENT
