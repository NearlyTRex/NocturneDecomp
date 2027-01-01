#pragma once

#include "common/fwd.h"
#include "common/math/matrix3x3f.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/actor/actorrayhit.h"
#include "core/actor/actorset.h"
#include "core/actor/collisioninfo.h"
#include "core/box/boundingbox3d.h"
#include "core/color3i.h"
#include "core/dcamera/fog.h"
#include "core/dlight/demonlight.h"
#include "core/fwd.h"
#include "core/rect.h"
#include "core/set/setsounds.h"
#include "core/setdir/vdbox.h"
#include "core/setutil/3dscamera.h"
#include "core/setutil/3dslight.h"
#include "core/weather/weathertype.h"
#include "engine/fwd.h"
#include "platform/fwd.h"
#include "platform/mrglprimitivequad.h"
#include "support/fwd.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {

// A reverb room: a turned box in world units, its extents half its size on each axis, and the
// size of room it sounds like.
struct SRoom {
    common::CVector3f position;
    common::CVector3f extents;
    common::CMatrix3x3f rotation_matrix;
    int reverb_size = 0;
};

// A light of the set that is a spotlight, and which of the spotlights it is.
struct SSpotlight {
    const C3DSLight *light = nullptr;
    std::size_t index = 0;
};

// A spotlight the shown camera sees: its master light, and the display rectangle the set gives
// for its light in that camera's view.
struct SShownSpotlight {
    CDemonLight *light = nullptr;
    CRect bounds;
};

// What a set loads with and into, and draws with.
struct SDemonSetOwners {
    engine::CDemonRenderer &renderer;
    const engine::C3d &three_d;
    const engine::CMatrix &matrix;
    engine::CSpecial &special;
    const engine::CDosIo &dosio;
    const support::CNewMsg &messages;
    ILoadingScreen &loading_screen;
    CDemonRaytrace &raytrace;
    CTerrain &terrain;
    CWater &water;
    CKeyFramedModel &enviro_model;
    engine::C2d &two_d;
    engine::IScreenDevice &screen;
    engine::IRawInput &raw_input;
    CDemonCamera &camera;
    // The hero's flashlight, whose filter each scene picks again.
    CDemonLight &flashlight;
    CFilterCache &filter_cache;
    // What the scene's master lights are made with.
    SDemonLightOwners light_owners;
    CWeather &weather;
    // The shots, smoke and sparks drawn with each scene.
    CFireEffect &fire;
    // The blood drawn with each scene.
    CGore &gore;
    // Whose frame time the virtual director counts its holds down by.
    const CGame &game;
    CSkyDome &sky_dome;
    // What its actors ask of the events as they draw.
    IEventConditions &events;
    // Where the water's visible tiles are reported.
    engine::CConsole &console;
    // What maps the geometry, started again with each new geometry.
    CAutomap &automap;
    // Given the reverb preset of each camera shown.
    std::function<void(int)> set_reverb_preset;
};

// The inventory whose item panels the scene draws, and the HUD they are laid out in.
struct SSceneInventory {
    CInventory &inventory;
    const SInventoryHud &hud;
};

class CDemonSet : public IActorSet {
public:
    // A camera's depth thumb: 64 by 48 depths, row by row.
    static constexpr std::size_t kThumbWidth = 64;
    static constexpr std::size_t kThumbHeight = 48;

    explicit CDemonSet(SDemonSetOwners owners);

    // models\filename, a .SET file of any version. Fatal when it can't be opened. The raytrace
    // geometry and path maps are reloaded only when the geometry file differs from the last set's.
    void load(std::string_view filename);
    // renderSceneGeometry's modes: draw what the view reaches; draw the selected camera's saved
    // PVS, or what the view reaches, saving it, when the camera has none; or always draw what
    // the view reaches and save it.
    static constexpr int kDrawReachedGeometry = 0;
    static constexpr int kDrawCameraPVS = 1;
    static constexpr int kRecordCameraPVS = 2;

    // The raytrace geometry into the depth, out to frustum_param from the camera, lit from
    // above and in front.
    void renderSceneGeometry(float frustum_param, int render_mode);
    // Sets the scene up for play: the camera's tables and fog, a master light for each
    // spotlight, each camera's virtual director group, and the weather.
    void initScene();
    // Notes the actor as drawn where it is now, every pass due.
    static void snapshotActorTransformState(CDemonActor &actor);
    void setCameraView(int index);
    // The camera of that name, compared ignoring case.
    [[nodiscard]] std::optional<std::size_t> findCameraByName(std::string_view name) const override;
    // The camera sized for that many lines, and the camera shown again.
    void reinitCamera(int screen_height);
    void processActors();
    // The actors' shadows: while shadows are on, the actors drawn into each shown spotlight's map
    // that is on, which the next frame's scene lights the backdrop through, and its master depths
    // put back after.
    void renderStaticLights();
    // The frame's scene over the shown camera's backdrop: the depths the actors drew over last
    // frame put back, then the actors drawn opaque and then tinted, farthest first and the local
    // hero last, the local inventory's item panels when given, and each one's place noted as
    // drawn. A camera must be shown.
    void renderScene(const SSceneInventory *local_inventory = nullptr);
    void renderGogglesView();
    // The light lights this frame's scene along with the spotlights, if it is on: each light
    // once, no more than kMaxDynamicLights. The list starts over each frame the actors process.
    void addDynamicLight(CDemonLight &light) override;
    [[nodiscard]] std::span<CDemonLight *const> getDynamicLights() const;
    [[nodiscard]] CDemonLight &getFlashlight() const override;
    static constexpr std::size_t kMaxDynamicLights = 4;
    // A globe whose 24.8 radius passes 255 lights this frame's scene and draws its corona, up to
    // kMaxCoronaGlobes. The list starts over each frame the actors process.
    void addCoronaGlobe(CDemonGlobe &globe) override;
    // A globe drawn this frame draws its corona next frame, and lights that frame's scene, up to
    // kMaxCoronaGlobes. The original also skipped it in the editor, which the game never is.
    void addQueuedCoronaGlobe(CDemonGlobe &globe) override;
    [[nodiscard]] std::span<CDemonGlobe *const> getCoronaGlobes() const;
    [[nodiscard]] std::span<CDemonGlobe *const> getQueuedCoronaGlobes() const;
    // The queued globes taken up by the last frame whose coronas were drawn.
    [[nodiscard]] std::span<CDemonGlobe *const> getVisibleCoronaGlobes() const;
    static constexpr std::size_t kMaxCoronaGlobes = 100;
    void renderLightDebugView();
    // As a session ends: the master lights gone, the lights' restore memory freed and the scene
    // camera's buffers with it.
    void clearLights();
    // What is lit next: its place, its turn in radians, its box about its place and its turn's
    // matrix.
    struct SLightingReference {
        common::CVector3f position;
        common::CVector3f orientation;
        CBoundingBox3D box;
        common::CMatrix3x3f rotation_matrix;
    };
    // The spatial lights are gathered again, the next time a point is lit, for what is lit next:
    // those whose light reaches its box, or with none every light the camera sees.
    void setLightingParameters(const std::optional<SLightingReference> &reference);
    // While on, models are drawn white, whatever lights reach them, and without fog.
    void setFullLight(bool full_light);
    int calculateSpatialLighting(const common::CVector3i &world_position,
                                 const std::optional<common::CVector3i> &surface_normal) override;
    // The renderer's vertex at the start index lit at the point, and the count less one after it
    // given its colour.
    void computeLighting(const common::CVector3i &world_position,
                         const std::optional<common::CVector3i> &surface_normal,
                         std::size_t start_vertex_index, std::size_t vertex_count);
    // Whether what is drawn is lit by the quick light's direction and ambient level alone, as
    // the front end's and the panels' models are, rather than by the camera's spatial lights.
    void setQuickLighting(bool quick_lighting);
    [[nodiscard]] bool isQuickLighting() const;
    // Whether what is drawn is lit as though it had no normals, by the lights' levels alone.
    void setDisableDirectionalLighting(bool disable);
    // The omni lights reaching what was last lit, and their colour over it.
    [[nodiscard]] std::span<const C3DSLight *const> getLitOmniLights() const;
    [[nodiscard]] const CColor3i &getOmniTint() const;
    // The renderer's vertex at the index lit by the omni lights at the point offset from the
    // place, grey without any.
    void computeVertexOmniLighting(const common::CVector3f &vertex_position,
                                   const common::CVector3f &position_offset,
                                   std::size_t vertex_index) const;
    // Marks the screen box the renderer's first vertex_count vertices reach on the camera whose
    // scene keeps its buffers, for its depths to be put back before the next scene.
    void pushScreenBoundsToCamera(int vertex_count) const;
    // Puts each vertex into the renderer's buffer in eye space and on the screen, and turns face
    // capture off when every one is in view, then marks the screen box they reach.
    void rotateVerticies(std::span<const common::CVector3i> input_vertices);
    // Gives the buffer's first vertex_count vertices their colour, tinted by the flat colour, and
    // their fog as their alpha: by the given normals turned into the world, or by the polygons'
    // faces, or without normals when there are neither. The quick light needs normals.
    void lightVerticies(int vertex_count, std::span<const platform::SMRGLPrimitiveQuad> polygons,
                        std::span<const common::CVector3i> vertex_normals);
    // The same by a triangle list's faces; more than 4000 is fatal.
    void lightVerticies(int vertex_count, std::span<const platform::SInputFace> faces);
    // A frame of the spotlights: each master light steps its filters and flicker, the shown
    // ones' beams taking their filter frame; the events "<light>on" and "<light>off" switch it,
    // and a light named moon... shows only from outside every virtual director box.
    void process();
    // The size of room a sound there sounds like.
    [[nodiscard]] int getReverbPresetAtPosition(const common::CVector3f &position) const;
    // The developer's switch that turns every spotlight off, on until flipped.
    void toggleLights();
    [[nodiscard]] bool getLightsOn() const;
    // The spotlights the shown camera sees, as setCameraView last gathered them.
    [[nodiscard]] std::span<const SShownSpotlight> getShownSpotlights() const;
    // Loads the lights' glow textures and the water's.
    void loadAssets();
    // A model's polygons, drawn as the renderer's quad batch.
    void renderPrimitiveBatch(std::span<const platform::SMRGLPrimitiveQuad> primitives,
                              int render_flags);
    // A skinned model's triangles, drawn as the renderer's face list.
    void renderFaceListOrEnvMap(std::span<const platform::SInputFace> faces, int flags);
    // Each primitive filled in the active render colour into the depth.
    void renderPrimitiveList(std::span<const platform::SMRGLHeaderPrimitive> primitives);
    // Whether any pixel of the primitive passes the depth test.
    [[nodiscard]] bool renderSinglePrimitive(const platform::SMRGLHeaderPrimitive &prim);
    void renderTexturedPrimitiveListVariant(platform::SMRGLHeaderPrimitive *prim, int count);
    void markMirrorCameraDirty();
    void setFlatColor(int light_scale, int color_scale, int fog_scale);
    void cacheMirrorLighting(common::CVector3f *position);
    // 16.16. Builds the camera's light-map palette and the set's intensity table for it.
    void setGamma(int gamma);
    // The camera's ambient light, which the scene takes at once while that camera shows it.
    void setCameraAmbientValue(int index, float value);
    void setCameraAmbientValueByGroup(int group_id, float value);
    void setCameraEnabled(std::size_t camera_index, bool enabled);
    // Every camera of the group.
    void setCameraEnabledByGroup(int group_id, bool enabled);
    // The spotlight of that name, compared ignoring case, and its place among the set's
    // spotlights, which is its master light's.
    [[nodiscard]] std::optional<SSpotlight> addLightFilter(std::string_view light_name) const;
    // The filter added to that spotlight, after its own, for the duration; none of that name
    // takes nothing.
    void addSpotlightFilter(std::string_view light_name, std::string_view filter_name,
                            float duration);
    void initCameraShake(float peak, float attack, float sustain, float decay);
    void buildActorTypeLists();
    // Each master light on or off as given, when there are as many as there are lights.
    void loadMasterLightStates(const std::vector<bool> &states);
    // A heading, the master lights' count, then whether each is on, a line apiece, as a save
    // holds them.
    void saveMasterLightStates(CSaveText &save) const;
    // What saveMasterLightStates writes, to be loaded once the set is.
    [[nodiscard]] static std::vector<bool> readMasterLightStates(common::CTextScanner &scanner);
    // The state's version, 3, then the camera count and whether each camera is enabled, then each
    // one's ambient light and its group, as a save holds them.
    void saveStateInfo(CSaveText &save) const;
    // What saveStateInfo writes onto the cameras there are, or version 1 or 2, without the groups
    // and, in 1, the ambient light; false when the save had another count of them. A version the
    // game doesn't know is fatal.
    [[nodiscard]] bool loadStateInfo(common::CTextScanner &scanner);
    // From 2 above the position, the highest ground under the cylinder of the radius, or for no
    // radius straight down: the geometry's, or an actor's that rays meet and the set doesn't pass
    // by. What it meets is kept, with the way it faces and its ground type.
    float processCollisionTypes(const common::CVector3f &position, float radius) override;
    [[nodiscard]] float rayVoxelHeightQuery(const common::CVector3f &position);
    [[nodiscard]] bool testLineOcclusion(const common::CVector3f &start_pos,
                                         const common::CVector3f &end_pos) override;
    [[nodiscard]] bool testVoxelRaycast(const common::CVector3f &start_pos,
                                        const common::CVector3f &end_pos) const override;
    // How far along the ray, 0 to 1, it first meets the geometry or an actor, past 1 for nothing.
    // The ray, where it met and what it met are kept.
    float raycast(const common::CVector3f &start_pos, const common::CVector3f &end_pos) override;
    float iterativeRaycast(common::CVector3f *start_pos, common::CVector3f *direction);
    // Whether the swept cylinder meets the box, turned and placed, nearer than the nearest it had
    // met, which it then keeps.
    static bool testOBBCylinderCollision(SIntersectXZCylinder &cylinder,
                                         const CBoundingBox3D &bounding_box,
                                         const common::CVector3f &position,
                                         const common::CMatrix3x3f &orientation_matrix);
    // How far along its sweep, 0 to 1, the cylinder first meets the geometry or an actor the set
    // doesn't pass by; past 1 when it meets nothing, and below 0 when it starts within an actor's
    // cylinder, by how far it must be pushed out. The actor met and the way the cylinder is
    // pushed back are kept.
    float testCylinderCollision(float start_x, float start_z, float dir_x, float dir_z,
                                float radius, float bottom_y, float top_y) override;
    // Five deep; a sixth, or a pop with none kept, is fatal.
    void pushRaytraceState() override;
    void popRaytraceState() override;
    // Actors are met as their shapes from now on, not their exact triangles.
    void skipExactCollisions();
    void init() override;
    // Ten at most; more is fatal. Nothing while rays pass through every actor.
    void ignore(CDemonActor *actor) override;
    void disableIgnore();
    void enableCollision() override;
    [[nodiscard]] CDemonActor *getCollisionActor() const override;
    [[nodiscard]] const common::CVector3f &getCollisionNormal() const override;
    [[nodiscard]] int getCollisionGroundType() const override;
    // The part and bone of the actor's skinned model the last collision met, SActorRayHit::kNone
    // for none.
    [[nodiscard]] int getCollisionPart() const override;
    [[nodiscard]] int getCollisionBone() const override;
    // Where the last raycast to meet something met it.
    [[nodiscard]] const common::CVector3f &getImpactPosition() const override;
    // The last raycast's ends.
    [[nodiscard]] const common::CVector3f &getRayOrigin() const override;
    [[nodiscard]] const common::CVector3f &getRayTarget() const override;
    [[nodiscard]] const common::CVector3f &getCameraPosition() const override;
    [[nodiscard]] CDemonActor *getProcessingActor() const override;
    void setRayType(ERayType ray_type) override;
    void setRayTypeLaser(int laser_type, int color_r, int color_g, int color_b);
    void notifyDamageListeners(const common::CVector3f &start, const common::CVector3f &end,
                               const SDamageInfo &damage_info) override;
    void buildCollidableActorList();
    // Marks the voxels the actor's box fills, as the actor is placed and turned, for the path
    // maps to keep out of.
    void castVoxelShadow(CDemonActor &actor) override;
    // Clears the shadow castVoxelShadow marked for the actor, as it is placed and turned now,
    // back to the voxels the set loaded.
    void transferVoxelShadow(CDemonActor &actor) override;
    void commitVoxelBuffer();
    int isPointInWater(common::CVector3f *point);
    // Chooses the camera that shows the actor best and switches to it, returning whether it
    // switched. With no actor it shows the first camera unless one is chosen. Unforced, it waits
    // out a switch's hold and scores a few cameras a frame; a mode of 1 scores every camera at
    // once, and above 1 switches even when a camera is chosen.
    // deferred: the pool of 1500 thumbs and the 2000 nearby actors' boxes, with this
    // nocedit 0x00574790
    int evaluateVirtualDirector(CDemonActor *actor, int force_evaluation_mode);
    // Switches to the camera, holding it for the time unless a script lets go first.
    void setPendingCamera(int camera_index, float hold_time) override;
    // Lets the next frame end a hold.
    void clearCameraSwitchCooldown() override;
    // The camera shown, or -1 for none since the scene began; the one shown before it, and how
    // long it is held back from being chosen again.
    [[nodiscard]] int getSelectedCameraIndex() const override;
    [[nodiscard]] int getPreviousBestCameraIndex() const;
    [[nodiscard]] float getPreviousBestCameraTimer() const;
    // What is left of a switch's hold, and the camera it holds.
    [[nodiscard]] float getCameraSwitchCooldown() const;
    [[nodiscard]] int getPendingCameraIndex() const;
    // Each camera's score as the director last worked it out.
    [[nodiscard]] std::span<const float> getCameraScores() const;
    // Whether the actor stood outside every virtual director box at the last switch.
    [[nodiscard]] bool wasLastSwitchAreaInvalid() const override;
    // The hero this machine plays, drawn first; null for none.
    void setLocalHero(CDemonActor *local_hero);
    // Lists the renderable actors to draw, nearest the camera first, the local hero before them
    // all: those moved since they were last drawn, which take the mask's passes, and those with
    // a pass due.
    void buildDisplayList(std::uint32_t dirty_flags_mask);
    // The actors to draw, as buildDisplayList last listed them.
    [[nodiscard]] std::span<CDemonActor *const> getSortedRenderActors() const;

    // The quick light's direction, and the ambient level it adds, 0xffff being full.
    void setLightDirection(const common::CVector3i &light_direction);
    void setAmbientBaseQuick(int ambient_base_quick);
    [[nodiscard]] const common::CVector3i &getLightDirection() const;
    [[nodiscard]] int getAmbientBaseQuick() const;
    [[nodiscard]] const CColor3i &getFlatColor() const;

    [[nodiscard]] int getSetFileVersion() const;
    [[nodiscard]] float getSetScaleFactor() const;
    [[nodiscard]] float getMinAmbientValue() const;
    [[nodiscard]] const SFog &getSceneFog() const;
    [[nodiscard]] bool getUseEnviroModel() const;
    [[nodiscard]] const std::string &getEnviroModelName() const;
    [[nodiscard]] bool getHasSky() const;
    [[nodiscard]] const std::string &getSkyTextureName() const;
    // 0x4000 is full brightness.
    [[nodiscard]] int getSkyBrightness() const;
    [[nodiscard]] bool getUseWorldGeometry() const;
    [[nodiscard]] const std::string &getWorldGeometryName() const;
    [[nodiscard]] EWeatherType getWeatherType() const;
    [[nodiscard]] bool isAboardMovingVehicle() const;
    [[nodiscard]] std::span<const C3DSLight> getLights() const;
    // The mission's actors in this set, which the mission owns.
    [[nodiscard]] std::span<CDemonActor *const> getActors() const override;
    [[nodiscard]] const IRayGeometry &getGeometry() const override;
    [[nodiscard]] const IVoxelGeometry &getVoxels() const override;
    // The draw order is forgotten until buildDisplayList sorts these.
    void setActors(std::vector<CDemonActor *> actors);
    // Of the actors, as buildActorTypeLists last sorted them: those drawn opaque or transparent,
    // the characters, the enemies among them, the waypoints, and what auto-aim may turn to.
    [[nodiscard]] std::span<CDemonActor *const> getRenderableActors() const;
    [[nodiscard]] std::span<CCharacter *const> getCharacters() const override;
    [[nodiscard]] std::span<CEnemy *const> getEnemies() const override;
    [[nodiscard]] std::span<CWayPoint *const> getWaypoints() const override;
    [[nodiscard]] std::span<CDemonActor *const> getThreats() const override;
    // As buildCollidableActorList last listed them.
    [[nodiscard]] std::span<CDemonActor *const> getCollidableActors() const;
    [[nodiscard]] std::span<const C3DSCamera> getCameras() const;
    [[nodiscard]] std::span<C3DSCamera> getCameras();
    [[nodiscard]] int getDefaultRoomSize() const;
    [[nodiscard]] std::span<const SRoom> getRooms() const;
    [[nodiscard]] int getDefaultGroundType() const;
    [[nodiscard]] int getDefaultMasterReverb() const;
    [[nodiscard]] std::span<const SVDBox> getVdirBoxes() const;
    // The raytrace geometry's .GEO file, as the last load named it.
    [[nodiscard]] const std::string &getGeometryFilename() const;
    // The sound the script's start plays as the set's ambient sound, with any volume as its '@'
    // modifier; empty for none.
    [[nodiscard]] const std::string &getAmbientSound() const;
    // The wind the set blows and the water it laps, as its blocks or its geometry's name say;
    // nothing for none.
    [[nodiscard]] const std::optional<SSetWind> &getWind() const;
    [[nodiscard]] const std::optional<SSetWater> &getWater() const;
    // The sounds of the moving vehicle the set is aboard; nothing when it is aboard none.
    [[nodiscard]] const std::optional<SSetVehicle> &getVehicle() const;
    // The camera's depth thumb, kThumbWidth * kThumbHeight depths.
    [[nodiscard]] std::span<const std::uint32_t> getThumb(std::size_t camera_index) const;
    // For each 16.16 intensity below one, its level after gamma, at least 0x100; empty until
    // setGamma.
    [[nodiscard]] std::span<const int> getIntensityToValueLookupTable() const;
    // The fog the scene shows now: the set's own until a camera brings its own.
    [[nodiscard]] const SFog &getActiveFog() const override;
    // One for each of the set's spotlights, in their order, made by initScene.
    [[nodiscard]] std::span<const std::unique_ptr<CDemonLight>> getMasterLights() const;

private:
    // How lightVerticies lights: as the lights say, or white, as while setCameraView draws the
    // actors into the backdrop.
    enum class ELightingQuality : std::uint8_t { kNormal, kFull };
    // When the spatial lights are next gathered: not until what is lit changes, for every light
    // the camera sees, or for the lighting reference.
    enum class ELightsDue : std::uint8_t { kNone, kAll, kForReference };
    // The world point's colour in the vertex: by the quick light, or by the spatial lights.
    void lightVertexColor(const common::CVector3i &world_position,
                          const std::optional<common::CVector3i> &surface_normal,
                          platform::SRenderVertex &vertex);
    // The buffer's vertices' colours while the quality isn't normal.
    void lightByQuality(std::span<platform::SRenderVertex> vertices);
    // Each vertex lit at its world point without a normal, its alpha the fog.
    void lightWithoutNormals(std::span<platform::SRenderVertex> vertices);
    // Each vertex lit at its world point by its normal, its alpha the fog.
    void lightByNormals(std::span<platform::SRenderVertex> vertices,
                        std::span<const common::CVector3i> world_positions,
                        std::span<const common::CVector3i> normals);
    // The spatial lights whose light reaches what is lit, and the omni lights' colour over it.
    void gatherVisibleLights();
    // Whether the dynamic light or spotlight reaches what is lit, as the lights are due.
    [[nodiscard]] bool isLitBy(CDemonLight &light) const;
    void gatherGlobes();
    // The lighting reference of the actor at its place and turn.
    void setLightingParametersFor(CDemonActor &actor);
    // Each actor of the display list draws its background, opaque and tinted by its scale.
    void renderBackgroundActors(int layer_flag);
    // Fatal unless a camera is shown.
    void checkCameraSelected() const;
    // The lights the camera sees: its spotlights, with their master lights, and its omni lights.
    void gatherCameraLights(std::size_t camera_index);
    // No camera's lights, nor those the last lit point was gathered for.
    void forgetGatheredLights();
    // The display list from its far end, each renderable or transparent actor drawing that pass,
    // tinted by its scale, its bit for the pass kept while it drew something.
    void renderOpaqueActors();
    void renderTransparentActors();
    // What the water is drawn with: the set's renderer, geometry and lights, the camera's tables,
    // the game's frame time and the console.
    [[nodiscard]] SWaterOwners getWaterOwners() const;
    // What the train's terrain is drawn with: the set's renderer and transform.
    [[nodiscard]] SGroundDrawOwners getGroundDrawOwners() const;
    // What each actor draws itself with: the set's renderer and screen, the set, the camera's
    // tables and the events.
    [[nodiscard]] SActorRenderOwners getActorRenderOwners();
    // Frees the enviro model and the terrain.
    void clear();
    std::string loadHeader(common::CTextScanner &scanner);
    void loadFog(common::CTextScanner &scanner);
    void loadEnvironment(common::CTextScanner &scanner, std::string_view geometry_name);
    void loadSky(common::CTextScanner &scanner, std::string_view geometry_name);
    void loadLightsAndCameras(common::CTextScanner &scanner);
    void loadRoomsAndGround(common::CTextScanner &scanner, std::string_view geometry_name);
    void loadVdirBoxesAndVisibility(common::CTextScanner &scanner);
    // The recreation's own blocks after the file's end: the moving ground, with the defaults or
    // what the terrain block asks for, and the ambient sound.
    void loadExtensions(common::CTextScanner &scanner, std::string_view geometry_name);
    // How far along the ray from origin to target, up to max_t, it first meets an actor past
    // min_t, which is kept with how it was met.
    [[nodiscard]] float raycastAgainstActors(float min_t, const common::CVector3f &ray_origin,
                                             const common::CVector3f &ray_target, float max_t);
    // No actor met by the collision about to be looked for.
    void forgetMetActor();
    void showMissingGeometryWarning();
    static void skipDeprecatedVirtualDirectorData(common::CTextScanner &scanner);
    int findVdirBoxRoot(int box_index);
    [[nodiscard]] bool isPointInVdirBox(std::size_t box_index,
                                        const common::CVector3f &point) const;
    int findVdirBoxAtPosition(const common::CVector3f &position);
    void buildVdirBoxGroups();
    // The actor's box as the director draws it into the thumbs: its corners in 24.8, and its
    // faces, each with its plane.
    struct SActorOutline {
        std::array<common::CVector3i, CBoundingBox3D::kCorners> corners{};
        std::array<platform::SMRGLPrimitiveQuad, 6> faces;
    };
    // What the cameras are scored against: the actor's virtual director area, the radius of the
    // sphere tested against each camera's view, and its outline.
    struct SScoringTarget {
        int area = -1;
        float radius = 0.0F;
        const SActorOutline &outline;
    };

    [[nodiscard]] static SActorOutline outlineActor(const CBoundingBox3D &box);
    // How much of the actor the camera sees, from the camera's depth thumb.
    float calculateActorVisibility(std::size_t camera_index, const CDemonActor &actor,
                                   const SActorOutline &outline);
    // Scores up to count cameras from where the last call stopped.
    void scoreCameras(CDemonActor &actor, const SScoringTarget &target, int count,
                      int force_evaluation_mode);
    void refreshThumbs(std::string_view filename);

    SDemonSetOwners owners_;
    // As the original constructor sets them.
    common::CVector3i light_direction_{.x = -37000, .y = -37000, .z = 37000};
    int ambient_base_quick_ = 0x280;
    CColor3i flat_color_{.r = 0x10000, .g = 0x10000, .b = 0x10000};
    int set_file_version_ = 0;
    float set_scale_factor_ = 0.0F;
    float min_ambient_value_ = 0.0F;
    SFog scene_fog_;
    bool use_enviro_model_ = false;
    std::string enviro_model_name_ = "none";
    bool has_sky_ = false;
    std::string sky_texture_name_;
    int sky_brightness_ = 0;
    bool use_world_geometry_ = false;
    std::string world_geometry_name_ = "none";
    EWeatherType weather_type_ = EWeatherType::WEATHER_TYPE_NONE;
    // The original's player_on_train: the set is aboard something that moves, as Nocturne's train
    // is, which the file's vehicle block says, or without one a geometry whose name starts
    // "train". Its noises are heard going by, and it has a moving ground of the defaults unless
    // the file gives its own.
    bool aboard_moving_vehicle_ = false;
    std::optional<SSetVehicle> vehicle_;
    // Whether the set has a moving ground to draw: aboard a moving vehicle, or a set whose file asks
    // for one.
    bool has_terrain_ = false;
    std::string ambient_sound_;
    std::optional<SSetWind> wind_;
    std::optional<SSetWater> water_;
    // Whether collisions pass the actor by: ignored, or a character while characters are.
    [[nodiscard]] bool isActorIgnored(const CDemonActor &actor) const;
    // Whether the actor, met as its collision type, stands under the cylinder down from top no
    // lower than the ground found so far at height, which then becomes how high it stands; the
    // way it faces is kept.
    // Whether the swept cylinder meets the actor, met as its collision type, nearer than the
    // nearest it had met, which it then keeps.
    static bool actorMeetsCylinder(CDemonActor &actor, const SCollisionInfo &collision_info,
                                   ECollisionType collision_type, SIntersectXZCylinder &cylinder);
    bool actorFloorHeight(CDemonActor &actor, const SCollisionInfo &collision_info,
                          ECollisionType collision_type, const common::CVector3f &top, float radius,
                          float &height);

    // What rays and collisions pass by, and what the last collision met.
    struct SRaytraceState {
        // The original's ignore list count of -1, which disableIgnore sets: rays pass through
        // actors.
        bool rays_meet_actors = true;
        std::vector<CDemonActor *> ignored;
        // The original's collision flag, which enableCollision sets.
        bool characters_passed = false;
        bool skip_exact_collisions = false;
        ERayType ray_type = ERayType::kBody;
        common::CVector3f ray_origin;
        common::CVector3f ray_target;
        common::CVector3f impact_position;
        common::CVector3f collision_normal;
        int ground_type = 0;
        CDemonActor *collision_actor = nullptr;
        int collision_part = SActorRayHit::kNone;
        int collision_bone = SActorRayHit::kNone;
    };
    SRaytraceState ray_state_;
    // The states pushRaytraceState kept, the latest last.
    // deferred: the ray's laser kept with each state, with CDemonSet::setRayTypeLaser
    // nocedit 0x005715b0
    std::vector<SRaytraceState> ray_state_stack_;
    CDemonActor *processing_actor_ = nullptr;
    std::vector<C3DSLight> lights_;
    std::vector<CDemonActor *> actors_;
    std::vector<CDemonActor *> renderable_actors_;
    std::vector<CCharacter *> characters_;
    std::vector<CEnemy *> enemies_;
    std::vector<CWayPoint *> waypoints_;
    std::vector<CDemonActor *> threats_;
    std::vector<CDemonActor *> collidable_actors_;
    std::vector<C3DSCamera> cameras_;
    int default_room_size_ = 0;
    std::vector<SRoom> rooms_;
    int default_ground_type_ = 2;
    int default_master_reverb_ = 0;
    std::vector<SVDBox> vdir_boxes_;
    std::string geometry_filename_;
    std::vector<std::uint32_t> thumbs_;
    std::vector<int> intensity_to_value_;
    SFog active_fog_;
    std::vector<std::unique_ptr<CDemonLight>> master_lights_;
    int selected_camera_index_ = -1;
    int previous_best_camera_index_ = -1;
    float previous_best_camera_timer_ = 0.0F;
    float camera_switch_cooldown_ = 0.0F;
    int pending_camera_index_ = 0;
    bool last_switch_area_invalid_ = false;
    // The next camera the director scores, and each camera's last score.
    int next_scored_camera_ = 0;
    std::vector<float> camera_scores_;
    CDemonActor *local_hero_ = nullptr;
    std::vector<CDemonActor *> sorted_render_actors_;
    // A camera has been shown since the scene last started its coronas over.
    bool corona_due_ = false;
    std::vector<SShownSpotlight> spotlights_;
    bool lights_on_ = true;
    // The original's rendering_mode other than 0.
    bool quick_lighting_ = false;
    ELightingQuality lighting_quality_ = ELightingQuality::kNormal;
    // While the backdrop's depths are taken, the actors are drawn black (the original's
    // g_InMirrorRenderPass).
    bool lighting_black_ = false;
    // While the backdrop is drawn, each colour is over the light without the normal, so the
    // backdrop's own lighting isn't taken twice.
    bool directional_light_ratio_ = false;
    bool disable_directional_lighting_ = false;
    // The omni lights the shown camera sees, no more than kMaxOmniLights.
    std::vector<const C3DSLight *> omni_lights_;
    ELightsDue lights_due_ = ELightsDue::kNone;
    SLightingReference lighting_reference_;
    std::vector<CDemonLight *> dynamic_lights_;
    std::vector<CDemonGlobe *> corona_globes_;
    std::vector<CDemonGlobe *> queued_corona_globes_;
    std::vector<CDemonGlobe *> visible_corona_globes_;
    // The dynamic lights and shown spotlights that are on and reach what is lit, the omni lights
    // and globes that reach it.
    std::vector<CDemonLight *> lit_by_dynamic_lights_;
    std::vector<CDemonLight *> lit_by_spotlights_;
    std::vector<const C3DSLight *> lit_by_omni_lights_;
    std::vector<CDemonGlobe *> lit_by_globes_;
    // The omni lights' colour over what is lit, each channel 0xffff full, which the spatial
    // lights' level is tinted by while an omni light reaches it.
    CColor3i omni_tint_;
};

} // namespace nocturne::core
