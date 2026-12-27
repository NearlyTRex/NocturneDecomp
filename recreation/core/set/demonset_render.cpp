#include "common/error/error.h"
#include "common/math/vector3i.h"
#include "core/actor/actorrenderowners.h"
#include "core/actor/demonactor.h"
#include "core/dcamera/cameratables.h"
#include "core/dcamera/demoncamera.h"
#include "core/dcube/cubedrawowners.h"
#include "core/dlight/demonlight.h"
#include "core/dtrace/demonraytrace.h"
#include "core/fire/fireeffect.h"
#include "core/game/game.h"
#include "core/gore/gore.h"
#include "core/ground/ground.h"
#include "core/inv/inventory.h"
#include "core/location.h"
#include "core/set/demonset.h"
#include "core/setutil/3dscamera.h"
#include "core/terrain/terrain.h"
#include "core/water/water.h"
#include "engine/drender/demonrenderer.h"
#include "engine/special/special.h"
#include "platform/mrglheaderprimitive.h"
#include "platform/mrglprimitivequad.h"

#include <cstddef>
#include <cstdint>
#include <ranges>
#include <span>

namespace nocturne::core {
namespace {

// The scene's light, from above and in front, in 16.16.
constexpr common::CVector3i kSceneLightDirection{.x = 0, .y = -46333, .z = 46333};
constexpr int kOpaqueRenderAlpha = 0xffff;
// 16.16: the flat colour that leaves a colour as it is.
constexpr int kUntinted = 0x10000;
// The passes the scene's display list is built for, and the actors that moved are due in.
constexpr std::uint32_t kScenePasses =
    SDrawnTransform::kOpaquePass | SDrawnTransform::kTransparentPass;

// The passes a spotlight's display list is built for.
constexpr std::uint32_t kSpotlightPasses =
    SDrawnTransform::kSpotlightPass | SDrawnTransform::kLitBySpotlight;

// The pass's bit kept on the actor while it drew something in it.
void markPass(CDemonActor &actor, std::uint32_t pass, bool drew) {
    SDrawnTransform drawn = actor.getDrawnTransform();
    drawn.dirty_flags = drew ? (drawn.dirty_flags | pass) : (drawn.dirty_flags & ~pass);
    actor.setDrawnTransform(drawn);
}

} // namespace

// While shadows are on, each shown spotlight that is on has the actors in its view drawn into
// its map, over what the map kept, nearest first; one that draws something there stays lit by a
// spotlight. The original also reset the raytrace's drawing mode, which only the editor changes.
// First each dynamic light that is on has its map cleared outside its circle and, while it is
// antialiased, the set's geometry out to its reach, the actors' backgrounds and every actor
// drawn into it; its reach is put back after.
// The gore's particles and then the fire's effects go into each antialiased dynamic light's map
// and each spotlight's, after the actors.
// deferred: the time it took, printed while profiling, with processHotkeys' profile mode
// deferred: each actor drawn again into a dynamic light's map through each mirror glass, with
//   setupMirrorRendering and restoreCameraAfterMirror (no mirror is drawn anywhere yet)
// nocedit 0x0056be80
void CDemonSet::renderStaticLights() {
    if (owners_.game.shadow_flag == 0) {
        return;
    }
    for (CDemonLight *const dynamic : dynamic_lights_) {
        CDemonLight &light = *dynamic;
        if (!light.isLightEnabled()) {
            continue;
        }
        const float reach = light.getMaxDistance();
        light.beginScene(0);
        light.clearCircularShadowMapEdges();
        if (light.isAntialiasingEnabled()) {
            renderSceneGeometry(light.getMaxDistance(), kDrawReachedGeometry);
            buildDisplayList(SDrawnTransform::kDynamicLightPass);
            renderBackgroundActors(0);
            const SActorRenderOwners render_owners = getActorRenderOwners();
            for (CDemonActor *actor : sorted_render_actors_) {
                static_cast<void>(actor->renderOpaque(render_owners));
                owners_.renderer.enableFaceCapture(true);
            }
            owners_.gore.renderParticles(render_owners);
            owners_.fire.render(render_owners);
        }
        light.endScene(1);
        light.setMaxDistance(reach);
    }
    SCameraTables &tables = owners_.light_owners.camera.tables;
    for (const SShownSpotlight &shown : spotlights_) {
        CDemonLight &light = *shown.light;
        if (!light.isLightEnabled()) {
            continue;
        }
        light.beginScene(1);
        buildDisplayList(kSpotlightPasses);
        tables.shadow_light = &light;
        const SActorRenderOwners render_owners = getActorRenderOwners();
        for (CDemonActor *actor : sorted_render_actors_) {
            const bool drew = actor->renderOpaque(render_owners) != 0;
            markPass(*actor, SDrawnTransform::kSpotlightPass, drew);
            if (drew) {
                markPass(*actor, SDrawnTransform::kLitBySpotlight, true);
            }
            owners_.renderer.enableFaceCapture(true);
        }
        owners_.gore.renderParticles(render_owners);
        owners_.fire.render(render_owners);
        tables.shadow_light = nullptr;
        light.endScene(0);
    }
}

// The game is never in the editor, where the original drew every actor's background as though
// not asked for its own layer. Each actor is lit by the spatial lights reaching its box.
// nocedit 0x0056aca0
// bw1 0x0054eef0
// bw2 0x0052dc10
// bw3 0x005346b0
void CDemonSet::renderBackgroundActors(int layer_flag) {
    const SActorRenderOwners render_owners = getActorRenderOwners();
    for (CDemonActor *actor : sorted_render_actors_) {
        setLightingParametersFor(*actor);
        const common::CVector3i &scale = actor->getScale();
        setFlatColor(scale.x, scale.y, scale.z);
        static_cast<void>(owners_.renderer.setRenderAlpha(kOpaqueRenderAlpha));
        actor->renderBackground(layer_flag, render_owners);
        setFlatColor(kUntinted, kUntinted, kUntinted);
        owners_.renderer.enableFaceCapture(true);
    }
}

// The game draws the scene once its prerender is done: only the editor asked for that here, the
// dynamic lights and the coronas forgotten, the flashlight added and the static lights drawn.
// Retail has no panning camera, for which the original drew nothing.
// deferred: the shown camera's view set up again once a mirror has marked it, with
//   markMirrorCameraDirty's caller CGlass::shatter and restoreCameraView
// The coronas start over while shadows are on, which the game's shadowFlag has them by default,
// or once a camera has just been shown, each shown spotlight that is on adding its light, then
// each dynamic light's corona, of one that is on and antialiased, and the globes' coronas and the
// queued globes'; the queued globes then light the next frames, and are taken up.
// deferred: the coronas in each mirror, and a queued globe a mirror's reflection drew drawn there
//   alone, with renderGlobeCoronas' forced draw
// deferred: the pan-and-scan crop told where the script's focus actor is in the shot, the
//   camera, the letterbox and the player's look (the decomp's widescreen_focus.h), with the
//   crop's focus tracking (the decomp's NOCTURNE_AUTHENTIC_MENU)
// deferred: 2D drawn during the scene kept from the scene's start to its end, for the motion
//   debug's names and the director view's thumbnails, with those debug views (the decomp's
//   NOCTURNE_AUTHENTIC_HOTKEYS)
// deferred: every "in each mirror" pass here, each mirror glass's view set up and the shown
//   camera's put back after it, with setupMirrorRendering and restoreCameraAfterMirror; no
//   mirror reflection is drawn anywhere yet
// The gore's particles and then waving water are drawn over the frame between the opaque and the
// tinted actors, a set's moving ground after them, then the fire's effects; the gore's and the
// fire's new decals and then still water go into the backdrop.
// deferred: the weather's particles after the fire's effects, with CWeather::renderParticles
// deferred: each dynamic light's bloom, and after the backgrounds its glow sprites, fogged at the
//   light, in each mirror too, with renderLightBloomQuad and renderLightGlowSprites; and the
//   flashlight's beam smooth from in front (the decomp's NOCTURNE_AUTHENTIC_LIGHT_BEAM)
// deferred: each glass's backdrop after the still water, drawn into the camera's frame, with
//   CGlass
// The item panels go over the scene last; the original drew them for the local hero outside the
// editor, which the game checks.
// The spotlights' maps get their master depths back where the actors were drawn into them.
// deferred: the time the scene's parts took, printed while profiling, with processHotkeys'
//   profile mode
// deferred: the virtual directors drawn while debugging, with renderVirtualDirectors
// nocedit 0x0056c1a0
// bw1 0x00550580
// bw2 0x0052f2a0
// bw3 0x00535da0
void CDemonSet::renderScene(const SSceneInventory *local_inventory) {
    checkCameraSelected();
    CDemonCamera &camera = owners_.camera;
    camera.restoreZBufferRectArray();
    camera.beginScene(1);
    if (corona_due_ || owners_.game.shadow_flag != 0) {
        corona_due_ = false;
        camera.processCorona();
        for (const SShownSpotlight &shown : spotlights_) {
            if (shown.light->isLightEnabled()) {
                camera.addLightmapToCorona(*shown.light);
            }
        }
        for (CDemonLight *light : dynamic_lights_) {
            if (light->isLightEnabled() && light->isAntialiasingEnabled()) {
                camera.renderLightCoronas(*light);
            }
        }
        const bool halos = owners_.game.halo_mode != EHaloMode::Off;
        for (const CDemonGlobe *globe : corona_globes_) {
            camera.renderGlobeCoronas(*globe, halos);
        }
        for (const CDemonGlobe *globe : queued_corona_globes_) {
            camera.renderGlobeCoronas(*globe, halos);
        }
        visible_corona_globes_.swap(queued_corona_globes_);
        queued_corona_globes_.clear();
    }
    camera.lockAndRenderToBuffer(owners_.game.getDeltaTimeInt());
    buildDisplayList(kScenePasses);
    renderOpaqueActors();
    camera.setupPerspectiveAndFog(nullptr, nullptr);
    const SActorRenderOwners render_owners = getActorRenderOwners();
    owners_.gore.renderParticles(render_owners);
    CWater &water = owners_.water;
    if (water.getWaveAnimationEnabled()) {
        water.render(0, getWaterOwners());
    }
    renderTransparentActors();
    if (has_terrain_) {
        owners_.terrain.render(0, getGroundDrawOwners());
    }
    owners_.fire.render(render_owners);
    camera.beginBackgroundScene();
    owners_.gore.renderDecals(render_owners, false);
    owners_.fire.renderDecals(render_owners, false);
    if (!water.getWaveAnimationEnabled()) {
        water.render(0, getWaterOwners());
    }
    camera.endBackgroundScene(0);
    if (local_inventory != nullptr) {
        local_inventory->inventory.renderSelectedItems(
            local_inventory->hud, {.renderer = owners_.renderer,
                                   .set = *this,
                                   .camera = camera,
                                   .camera_tables = owners_.light_owners.camera.tables,
                                   .matrix = owners_.matrix,
                                   .delta_time = owners_.game.getDeltaTimeInt()});
    }
    camera.endScene(0);
    for (const SShownSpotlight &shown : spotlights_) {
        shown.light->restoreDirtyRegions();
    }
    for (CDemonActor *actor : actors_) {
        SDrawnTransform drawn = actor->getDrawnTransform();
        drawn.position = actor->getLocation().position;
        drawn.orientation = actor->getOrientation();
        actor->setDrawnTransform(drawn);
    }
}

// The original returned whether the camera panned, which no retail camera does.
// nocedit 0x00571320
void CDemonSet::checkCameraSelected() const {
    if (selected_camera_index_ < 0) {
        common::displayErrorAndQuit("CDemonSet::isCameraPanning - no camera selected");
    }
}

// Each actor is lit by the spatial lights reaching its box.
// deferred: each actor drawn again in each mirror, with buildMirrorList, setupMirrorRendering
//   and restoreCameraAfterMirror
// nocedit 0x0056cd60
// bw1 0x00551480
// bw2 0x005301d0
// bw3 0x00536c90
void CDemonSet::renderOpaqueActors() {
    const SActorRenderOwners render_owners = getActorRenderOwners();
    for (CDemonActor *actor : sorted_render_actors_ | std::views::reverse) {
        bool drew = false;
        if (actor->isRenderable()) {
            setLightingParametersFor(*actor);
            const common::CVector3i &scale = actor->getScale();
            setFlatColor(scale.x, scale.y, scale.z);
            static_cast<void>(owners_.renderer.setRenderAlpha(kOpaqueRenderAlpha));
            drew = actor->renderOpaque(render_owners) != 0;
            owners_.renderer.enableFaceCapture(true);
            setFlatColor(kUntinted, kUntinted, kUntinted);
        }
        markPass(*actor, SDrawnTransform::kOpaquePass, drew);
    }
}

// Each actor is lit by the spatial lights reaching its box.
// deferred: each actor drawn again in each mirror, with buildMirrorList, setupMirrorRendering
//   and restoreCameraAfterMirror
// nocedit 0x0056cf00
// bw1 0x005516c0
// bw2 0x00530410
// bw3 0x00536f90
void CDemonSet::renderTransparentActors() {
    const SActorRenderOwners render_owners = getActorRenderOwners();
    for (CDemonActor *actor : sorted_render_actors_ | std::views::reverse) {
        bool drew = false;
        if (actor->isTransparent()) {
            setLightingParametersFor(*actor);
            const common::CVector3i &scale = actor->getScale();
            setFlatColor(scale.x, scale.y, scale.z);
            drew = actor->renderTransparent(render_owners) != 0;
            owners_.renderer.enableFaceCapture(true);
            setFlatColor(kUntinted, kUntinted, kUntinted);
        }
        markPass(*actor, SDrawnTransform::kTransparentPass, drew);
    }
}

// deferred: testing through the active mirror's reflection while the renderer's advanced
//   culling is on, with setupMirrorRendering and CMirror::renderReflectedPrimitive
// nocedit 0x00570df0
bool CDemonSet::renderSinglePrimitive(const platform::SMRGLHeaderPrimitive &prim) {
    return owners_.renderer.renderDepthProfiledDirect(prim);
}

// A camera that has no PVS saves the one the walk draws. A selected camera may be none, which
// draws a PVS already set, whichever camera set it.
// deferred: the ambient light at a quarter (CDemonRenderer::setLightIntensity), with
//   CLight::calculateLighting's callers
// Outside the shadow pass the software renderer finds the water's visible tiles, and draws still
// water blended in and a set's moving ground. The original's switch to leave the water out is
// the editors' alone.
// deferred: drawing in software the mirror list, the environment model and the sky dome before
//   the water, with buildMirrorList, the enviro model's prepareForRender and renderSkyDome
// deferred: each mirror's depth, its broken glass, and the geometry reflected in it, with
//   setupMirrorRendering, restoreCameraAfterMirror, CMirror::renderMirrorQuadDepth and
//   CGlass::renderBrokenGlass
// deferred: the shadow pass drawing only the mirrors, while mirrors are on, with
//   setupMirrorRendering and CMirror::renderMirrorQuadDepth
// nocedit 0x0056a190
// bw2 0x0052d0e0
// bw3 0x00533b80
void CDemonSet::renderSceneGeometry(float frustum_param, int render_mode) {
    owners_.renderer.setLightDirection(kSceneLightDirection);
    if (render_mode != kDrawReachedGeometry && selected_camera_index_ >= 0) {
        const std::span<const int> pvs =
            cameras_.at(static_cast<std::size_t>(selected_camera_index_)).getPVSList();
        if (pvs.empty()) {
            render_mode = kRecordCameraPVS;
        } else {
            owners_.raytrace.setPVS(pvs);
        }
    }
    const SCubeDrawOwners draw{.renderer = owners_.renderer,
                               .special = owners_.special,
                               .matrix = owners_.matrix,
                               .set = *this};
    owners_.raytrace.renderFrustumCubes(frustum_param, render_mode == kDrawCameraPVS, draw);
    if (render_mode == kRecordCameraPVS) {
        cameras_.at(static_cast<std::size_t>(selected_camera_index_))
            .setPVSList(owners_.raytrace.savePVS());
    }
    if (owners_.renderer.isShadowPass() == 0 && !owners_.special.getUseExternalRenderer()) {
        CWater &water = owners_.water;
        water.calculateVisibleTiles(getWaterOwners());
        if (!water.getWaveAnimationEnabled()) {
            water.render(1, getWaterOwners());
        }
        if (has_terrain_) {
            owners_.terrain.render(1, getGroundDrawOwners());
        }
    }
}

SGroundDrawOwners CDemonSet::getGroundDrawOwners() const {
    return {.renderer = owners_.renderer, .special = owners_.special, .matrix = owners_.matrix};
}

SActorRenderOwners CDemonSet::getActorRenderOwners() {
    return {.renderer = owners_.renderer,
            .three_d = owners_.three_d,
            .special = owners_.special,
            .two_d = owners_.two_d,
            .set = *this,
            .camera_tables = owners_.light_owners.camera.tables,
            .events = owners_.events,
            .glow = owners_.light_owners.glow};
}

SWaterOwners CDemonSet::getWaterOwners() const {
    return {.renderer = owners_.renderer,
            .special = owners_.special,
            .raytrace = owners_.raytrace,
            .set = *this,
            .camera_tables = owners_.light_owners.camera.tables,
            .game = owners_.game,
            .console = owners_.console};
}

// deferred: drawing nothing while the game suppresses set geometry, with CGame's cheats and
//   game session
// deferred: the env-mapped drawing in the game's env-map render modes, outside the shadow pass,
//   with renderEnvMapBatchQuad and the code that sets CGame's render_mode
// deferred: the per-pixel flat-colour pass first, with renderCustomScanline and the code that
//   sets per_pixel_lighting_enabled
// nocedit 0x00570770
void CDemonSet::renderPrimitiveBatch(std::span<const platform::SMRGLPrimitiveQuad> primitives,
                                     int render_flags) {
    owners_.renderer.renderQuadBatch(primitives, render_flags);
}

// deferred: drawing nothing while the game suppresses set geometry, with CGame's cheats and
//   game session
// deferred: the env-mapped drawing in the game's env-map render modes, outside the shadow pass,
//   with renderEnvMapTriangles and the code that sets CGame's render_mode
// nocedit 0x00570870
void CDemonSet::renderFaceListOrEnvMap(std::span<const platform::SInputFace> faces, int flags) {
    owners_.renderer.renderFaceList(faces, flags);
}

// deferred: drawing nothing while the game suppresses set geometry, with CGame's cheats and
//   game session
// deferred: each primitive reflected through the active mirror while advanced culling is on,
//   with enableAdvancedCulling's callers and CMirror::clipAndRenderReflectedPrimitive
// nocedit 0x005708e0
void CDemonSet::renderPrimitiveList(std::span<const platform::SMRGLHeaderPrimitive> primitives) {
    for (const platform::SMRGLHeaderPrimitive &primitive : primitives) {
        owners_.renderer.renderSolidColorDepthDirect(primitive);
    }
}

} // namespace nocturne::core
