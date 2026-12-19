#pragma once

#include "common/fwd.h"
#include "common/math/matrix3x3f.h"
#include "common/math/matrix3x4f.h"
#include "common/math/vector3f.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/fwd.h"
#include "engine/fwd.h"
#include "platform/fwd.h"

#include <array>
#include <cstddef>
#include <numbers>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {

// A point of the cloth: where it is, how it moves, the points above it it is tied to and how far
// apart they rest, and for a pinned point the model's bones it follows.
struct SClothVertex {
    // The most points one is tied to.
    static constexpr std::size_t kMaxConnections = 15;
    // The most bones a pinned point follows.
    static constexpr std::size_t kMaxBones = 3;

    common::CVector3f position;
    // Where it was before the last step.
    common::CVector3f previous_position;
    common::CVector3f force;
    common::CVector3f velocity;
    common::CVector3f secondary_velocity;
    std::vector<int> connected_indices;
    std::vector<float> rest_lengths;
    bool locked = false;
    // The bone whose end holds it; -1 for none.
    int collide_bone_index = -1;
    bool body_collision = false;
    bool floor_collision = false;
    // Where the cloth's model has it, in world units.
    common::CVector3f offset_pos;
    int bone_influence_count = 0;
    std::array<int, kMaxBones> bone_index{};
    std::array<common::CVector3f, kMaxBones> bone_positions{};
    std::array<float, kMaxBones> bone_weights{};
};

// A pin's join to the body it hangs from: the body's vertex nearest it at each of the model's
// levels, and the colour the body was last lit with there, which the pin is drawn in.
struct SClothJoin {
    // The most levels a model has.
    static constexpr std::size_t kMaxLods = 5;

    std::array<int, kMaxLods> body_vertex{};
    int r = 0;
    int g = 0;
    int b = 0;
};

// A bone of the character the cloth can't pass through: an elliptic cylinder of the two radii
// along the bone, as long as its longest child is or as the file says.
struct SClothBone {
    std::string name;
    float radius1 = 0.0F;
    float radius2 = 0.0F;
    common::CVector3f euler1;
    common::CVector3f euler2;
    float length = 0.0F;
    float inv_radius1 = 0.0F;
    float inv_radius2 = 0.0F;
    int parent_bone_index = 0;
    float child_distance = 0.0F;
    common::CMatrix3x4f world_matrix;
    common::CMatrix3x3f local_matrix;
    common::CVector3f position_offset;
};

// A piece of cloth a character wears, as a models\*.cth file holds it: a keyframed model whose
// points swing on their ties, the pinned ones following the character's bones.
class CCloth {
public:
    // The newest version of the file it reads.
    static constexpr int kLatestVersion = 3;
    // How far inside the body a point can be and still be pushed out of it, and how far outside
    // its surface it is put, in feet. Further in, the nearest surface may be the far side of an
    // arm or a leg, and the bones keep it out instead.
    static constexpr float kBodyReach = 0.1F;
    static constexpr float kBodyClearance = 0.02F;
    // How far the cloth is drawn nearer the viewer than it is, in eye-space units, 256 to the
    // foot: a ninth of a foot, as far as the Stranger's chest stands through the coat pinned
    // across it, whatever the cloth does.
    static constexpr int kDepthPull = 28;
    // How often the cloth steps, whatever the frame rate, and each step's time. Every setting is
    // per step: stepped once a frame, Svetlana's cape swayed with her idle over a foot at 60
    // frames a second and over two and a half at 144, against a fifth of a foot at 30.
    static constexpr float kStepsPerSecond = 30.0F;
    static constexpr float kStepTime = 1.0F / kStepsPerSecond;
    // The most steps one frame catches up on. A longer frame, a load or a pause, drops the rest
    // rather than stepping on and on to make it up.
    static constexpr int kMostStepsAFrame = 4;
    // Cloth set up and not yet moved on is stepped where the character stands until its free
    // points have moved no further a step on average, in feet, for half a second: a hundredth
    // of a foot, under three of the model's units. On average, as a point pressed between a bone
    // and the body can keep jittering. One still step can be a swing turning back. Five seconds at
    // most, as cloth bunched against a bone can keep a slow whirl.
    static constexpr float kStillEnough = 0.01F;
    static constexpr int kStillSteps = static_cast<int>(kStepsPerSecond) / 2;
    static constexpr int kMostSettleSteps = 5 * static_cast<int>(kStepsPerSecond);
    // No one on foot goes this many feet a second or turns this many radians a second, twice
    // round: a character that does was put there, by a warp or a skipped cutscene, and its cloth
    // comes to rest there instead of swinging by the whole way at once.
    static constexpr float kFastestMove = 60.0F;
    static constexpr float kFastestTurn = 2.0F * 2.0F * std::numbers::pi_v<float>;
    // Followed unseen over more than one frame and this many seconds, the cloth comes to rest
    // where the character is when it is next drawn or moved on. A shorter while, or one long
    // frame, it steps on by the time.
    static constexpr float kLongestUnseen = 0.5F;
    // Unseen that long, it only comes to rest if the character went more than this many feet or
    // turned more than this many radians since its last step, or was posed anew. A cloth already
    // at rest on a body standing as it was is still at rest, and steps on.
    static constexpr float kMovedUnseen = 0.1F;
    static constexpr float kTurnedUnseen = 0.1F;
    // Posed anew is a pin more than this many feet from where the body is now posed to have it:
    // an idle sways pins a fraction of a foot, which steps follow; a new pose moves them feet.
    static constexpr float kPosedUnseen = 0.5F;

    // Its model is loaded from disk, its textures captured by the models.
    CCloth(const engine::CDosIo &dosio, IKeyFramedModels &models);
    ~CCloth();
    CCloth(const CCloth &) = delete;
    CCloth &operator=(const CCloth &) = delete;
    CCloth(CCloth &&) = delete;
    CCloth &operator=(CCloth &&) = delete;

    // Fatal when it can't be opened or is too new.
    void load(std::string_view filename);
    // The cloth at rest as its model has it, at the character's place and turn; with a model, the
    // pinned points take the bones of the nearest of the model's vertices.
    void setup(const common::CVector3f &position, const common::CVector3f &euler,
               CDeformableModelInstance *model_ptr);
    // The cloth moved on by the time, the character's movement and turn swinging it, the wind
    // blowing it and the floor and the character's bones stopping it. It steps a steady 30 times
    // a second, the time short of a step carried to the next call, and its model is put that far
    // between its last two steps, the pins where the bones now have them. Moved on for the first
    // time since it was set up or followed, or with the character gone or turned further since
    // its last step than anyone on foot can, or followed unseen too long, it first comes to rest
    // where the character stands. The time it was followed unseen is moved on by too.
    void process(const common::CVector3f &position, const common::CVector3f &euler,
                 float delta_time, float floor_y, CDeformableModelInstance *model_ptr,
                 const common::CVector3f &wind);
    // The character's place and turn, the floor and wind there and the frame's time kept while
    // the cloth isn't moved on, for when it next is.
    void follow(const common::CVector3f &position, const common::CVector3f &euler, float delta_time,
                float floor_y, const common::CVector3f &wind);
    // Followed since it was last moved on, it is moved on to where it was followed to, before it
    // is drawn.
    void catchUp(CDeformableModelInstance *model_ptr);
    // Each pin takes the colour the renderer's buffer has for its body vertex at the level the
    // body was last drawn at; how many pins there are. Fatal when the body wasn't drawn.
    int saveJoinedLight(const CDeformableModelInstance &model,
                        const engine::CDemonRenderer &renderer);
    // The cloth drawn as transparent as the file says, and not at all when nearly clear. Joined to
    // a body, the pins take the body's colour.
    void render(bool joined_to_body, const SActorRenderOwners &owners);
    // The point held at the end of the bone it collides with of that name, fatal when it has none.
    void grabCloth(std::string_view bone_name, int vertex_index);
    // The point let go, free.
    void resetState(int vertex_index);
    // A wind of the cloth's own, blowing it on its next step only.
    [[nodiscard]] const common::CVector3f &getWindVelocity() const;
    void setWindVelocity(const common::CVector3f &wind_velocity);
    void applyRotation(common::CVector3f *euler);

    [[nodiscard]] const CKeyFramedModel &getModel() const;
    [[nodiscard]] std::span<const SClothVertex> getVertices() const;
    [[nodiscard]] std::span<const SClothBone> getCollideBones() const;
    [[nodiscard]] std::span<const int> getLockedVertexIndices() const;
    // A pin's each, in the order of the locked points.
    [[nodiscard]] std::span<const SClothJoin> getJoins() const;
    // The points from the highest down, the nearer the middle first where they are as high.
    [[nodiscard]] std::span<const int> getVertexOrder() const;
    // Where the character was when the cloth was last moved on.
    [[nodiscard]] const common::CVector3f &getLastPosition() const;
    [[nodiscard]] int getVersion() const;
    [[nodiscard]] float getWeight() const;
    [[nodiscard]] float getGravity() const;
    [[nodiscard]] float getDampen() const;
    [[nodiscard]] float getSpring() const;
    [[nodiscard]] float getBodyFriction() const;
    [[nodiscard]] float getFloorFriction() const;
    [[nodiscard]] float getWindArea() const;
    [[nodiscard]] float getMomentOfInertia() const;
    [[nodiscard]] float getTransparency() const;
    [[nodiscard]] bool isDoubleSided() const;

private:
    void allocMemory();
    void initializeConnections();
    void tie(SClothVertex &vertex, int other);
    // The points from the highest down, the nearer the middle first where they are as high.
    void orderFromTheTop();
    // Each pin takes the bones of the nearest of the model's vertices at rest.
    void pinToModel(CDeformableModelInstance &model);
    // Each pin's nearest vertex of the model at each of its levels, as it is posed.
    void joinToModel(std::span<const SLodMesh> lods, const SPose &pose);
    // The model's vertices where the points are.
    void movePointsToModel();
    // The model's vertices the share along of the way from where the free points were before the
    // last step to where they are, and where the pins are.
    void movePointsToModelBetweenSteps(float along);
    // The polygons lit, the pins in the body's colour when joined, and drawn.
    void lightAndDraw(std::span<const platform::SMRGLPrimitiveQuad> polygons, bool joined_to_body,
                      int render_flags, const SActorRenderOwners &owners) const;
    // The pins where their bones now have them, and the bones the points can't pass through.
    void followBones(const CDeformableModelInstance &model);
    // The pins where their bones now have them.
    void followPins(const CDeformableModelInstance &model);
    // Whether a pin is more than kPosedUnseen from where its bones now have it.
    [[nodiscard]] bool havePinsMoved(const CDeformableModelInstance &model) const;
    void applyFriction();
    void applyConstraints(SClothVertex &vertex);
    // The point pushed out of each bone it has gone into.
    void collideWithBones(SClothVertex &vertex);
    // Each free point a little inside the body put just outside it, no longer moving in. Only the
    // body's triangles on the bones the cloth collides with count, so a blade or a hand held in
    // front of the cloth is no surface it is pushed off.
    void pushOutOfBody(CDeformableModelInstance &model);
    void step(const common::CVector3f &position, const common::CVector3f &euler, float delta_time,
              float floor_y, CDeformableModelInstance *model_ptr, const common::CVector3f &wind);
    // Stepped with the character standing still until it has been still for half a second.
    void settle(const common::CVector3f &position, const common::CVector3f &euler, float floor_y,
                CDeformableModelInstance *model_ptr, const common::CVector3f &wind);
    // Whether the free points moved no further than kStillEnough in the last step on average.
    [[nodiscard]] bool wasStepStill() const;

    const engine::CDosIo &dosio_;
    IKeyFramedModels &models_;
    CKeyFramedModel model_;
    std::vector<SClothVertex> vertices_;
    float weight_ = 0.0F;
    float gravity_ = 0.0F;
    float dampen_ = 0.0F;
    float spring_ = 0.0F;
    float body_friction_ = 0.0F;
    float floor_friction_ = 0.0F;
    float wind_area_ = 0.0F;
    float mom_inert_ = 0.0F;
    bool double_sided_ = false;
    float transparency_ = 0.0F;
    std::vector<SClothBone> collide_bones_;
    std::vector<int> locked_vertex_indices_;
    std::vector<SClothJoin> joins_;
    std::vector<int> vertex_order_;
    float inv_delta_time_ = 0.0F;
    float floor_y_ = 0.0F;
    common::CVector3f last_position_;
    common::CVector3f last_euler_;
    common::CVector3f wind_velocity_;
    // The time it has been moved on by and not yet stepped.
    float unstepped_time_ = 0.0F;
    // Whether it has come to rest since it was set up or followed.
    bool settled_ = false;
    // Whether it was followed since it was last moved on: where to, the floor and wind there, and
    // for how long and how many frames.
    bool followed_ = false;
    common::CVector3f followed_position_;
    common::CVector3f followed_euler_;
    float followed_floor_y_ = 0.0F;
    common::CVector3f followed_wind_;
    float followed_time_ = 0.0F;
    int followed_frames_ = 0;
    int version_ = 0;
};

} // namespace nocturne::core
