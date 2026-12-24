#include "core/flies/flies.h"

#include "common/math/vector3f.h"
#include "common/render/renderstate.h"
#include "core/actor/actor.h"
#include "core/actor/actorarchive.h"
#include "core/actor/actorrenderowners.h"
#include "core/actor/collisiontype.h"
#include "core/actor/demonactortype.h"
#include "core/box/boundingbox3d.h"
#include "core/fire/billboard.h"
#include "core/spline/spline.h"
#include "engine/2d/2d.h"
#include "engine/drender/demonrenderer.h"
#include "engine/special/special.h"
#include "platform/mrglheaderprimitive.h"
#include "platform/rendervertex.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>

namespace nocturne::core {
namespace {

// Of the class's fields, as save files write them.
constexpr int kVersion = 3;
// The versions that first held whom they follow and the box.
constexpr int kFollowVersion = 2;
constexpr int kBoxVersion = 3;

constexpr float kSecondsPerMinute = 60.0F;
// The control points a fly passes a second.
constexpr float kPointsPerSecond = 2.0F;
// How far from one control point the next may be.
constexpr float kNearestStep = 1.0F;
constexpr float kFarthestStep = 4.0F;
// How much of the way to whom they follow the flies are left behind.
constexpr float kTrail = 0.5F;

// A fly is a pixel on a screen this many lines high, 16.16.
constexpr int kLinesPerPixel = 480;
constexpr int kScreenOne = 0x10000;
constexpr int kTextureCentre = 0x800000;
constexpr std::size_t kFlyCorners = 3;
constexpr int kFlyFlags = common::kRenderTextured | common::kRenderBlend | common::kRenderSmooth |
                          common::kRenderSourceAlpha | common::kRenderDepthTest |
                          common::kRenderDepthWrite | common::kRenderVertexAlpha |
                          common::kRenderVertexColor;

} // namespace

// nocedit 0x004cbcf0
constinit const CDemonActorType CFlies::kType =
    makeActorType("CFlies", &CDemonActor::kType, &CFlies::create, kVersion);

// nocedit 0x004cbd60
// nocturne 0x0048eef0
// bw1 0x004bfa60
// bw2 0x004a6a90
// bw3 0x004ad7b0
CFlies::CFlies(CActor &classes) : CDemonActor(classes), classes_(classes), flies_(kDefaultFlies) {}

CFlies::~CFlies() = default;

// nocedit 0x004cbd50
// nocturne 0x0048eee0
// bw1 0x004bfa50
// bw2 0x004a6a80
// bw3 0x004ad7a0
const CDemonActorType &CFlies::getActorType() const {
    return kType;
}

// nocedit 0x004cbd20
// nocturne 0x0048eec0
// bw1 0x004bfa30
// bw2 0x004a6a60
// bw3 0x004ad780
std::unique_ptr<CDemonActor> CFlies::create(CActor &classes) {
    return std::make_unique<CFlies>(classes);
}

// nocedit 0x004cbe20
// nocturne 0x0048efb0
// bw1 0x004bfb20
// bw2 0x004a6b50
// bw3 0x004ad870
void CFlies::setup() {
    CDemonActor::setup();
    std::ranges::generate(flies_, [this] { return makeFly(); });
    visible_ = true;
}

// Version 1's were a count alone. The original read more flies than it had room for past their
// end.
// nocedit 0x004cbe60
// nocturne 0x0048eff0
// bw1 0x004bfb60
// bw2 0x004a6b90
// bw3 0x004ad8b0
void CFlies::archive(CActorArchive &actor_archive) {
    CDemonActor::archive(actor_archive);
    auto count = static_cast<int>(flies_.size());
    actor_archive.archiveInteger(count, "count");
    flies_.resize(static_cast<std::size_t>(std::clamp(count, 0, static_cast<int>(kMaxFlies))));
    const int version = actor_archive.getSavedVersion(kType);
    if (version >= kFollowVersion) {
        actor_archive.archiveActor(followed_actor_, "followActor");
        actor_archive.archiveInteger(gather_count_, "gatherCount");
        actor_archive.archiveFloat(gather_time_, "gatherTime");
    }
    if (version >= kBoxVersion) {
        actor_archive.archiveVector(box_size_, "boxSize");
    }
}

// Every draw of theirs is cosmetic, the enhanced game's fx door (the decomp's
// NOCTURNE_AUTHENTIC_RNG).
// nocedit 0x004cc760
// nocturne 0x0048f8f0
// bw1 0x004c0530
// bw2 0x004a7560
// bw3 0x004ae280
CFlies::SFly CFlies::makeFly() {
    SFly fly;
    const common::CVector3f *from = nullptr;
    for (common::CVector3f &point : fly.control_points) {
        point = generateRandomPoint(from);
        from = &point;
    }
    fly.t = classes_.getCosmeticFloatFromRange(0.0F, 1.0F);
    return fly;
}

// Its draws are cosmetic too (the decomp's NOCTURNE_AUTHENTIC_RNG).
// nocedit 0x004cc820
// nocturne 0x0048f9b0
// bw1 0x004c0630
// bw2 0x004a7660
// bw3 0x004ae380
common::CVector3f CFlies::generateRandomPoint(const common::CVector3f *from) {
    const auto across = [this](float size) {
        return classes_.getCosmeticFloatFromRange(size * -0.5F, size * 0.5F);
    };
    common::CVector3f point;
    const float height = classes_.getCosmeticFloatFromRange(0.0F, 1.0F);
    point.y = height * height * box_size_.y;
    point.x = across(box_size_.x);
    point.z = across(box_size_.z);
    if (from == nullptr) {
        return point;
    }
    const common::CVector3f step = {
        .x = point.x - from->x, .y = point.y - from->y, .z = point.z - from->z};
    const float length = step.length();
    const float kept = std::clamp(length, kNearestStep, kFarthestStep);
    if (length == kept || !(0.0F < length)) {
        return point;
    }
    const float by = kept / length;
    return {
        .x = from->x + (step.x * by), .y = from->y + (step.y * by), .z = from->z + (step.z * by)};
}

// Flies whose followed actor is no longer in play go too, as BW's do; Nocturne's went on circling
// where it had been.
// nocedit 0x004cbf00
// nocturne 0x0048f090
// bw1 0x004bfc00
// bw2 0x004a6c30
// bw3 0x004ad950
void CFlies::process(float delta_time) {
    if (!visible_) {
        return;
    }
    if (followed_actor_ != nullptr) {
        if (followed_actor_->getLifecycleState() != EActorLifecycleState::kCreated) {
            setLifecycleState(EActorLifecycleState::kDestroyed);
            return;
        }
        follow();
    }
    gather(delta_time);
    for (SFly &fly : flies_) {
        fly.t += delta_time * kPointsPerSecond;
        if (fly.t >= 1.0F) {
            fly.t -= std::floor(fly.t);
            std::ranges::shift_left(fly.control_points, 1);
            fly.control_points[3] = generateRandomPoint(&fly.control_points[2]);
        }
    }
}

void CFlies::follow() {
    const CLocation &there = followed_actor_->getLocation();
    const common::CVector3f &here = getLocation().position;
    common::CVector3f way = {.x = there.position.x - here.x,
                             .y = there.position.y - here.y,
                             .z = there.position.z - here.z};
    if (0.0F < way.length()) {
        common::CVector3f in_swarm;
        inverseTransformVector(&in_swarm, &way);
        for (SFly &fly : flies_) {
            for (common::CVector3f &point : fly.control_points) {
                point.x -= in_swarm.x * kTrail;
                point.y -= in_swarm.y * kTrail;
                point.z -= in_swarm.z * kTrail;
            }
        }
    }
    setLocation(there);
}

void CFlies::gather(float delta_time) {
    if (gather_count_ <= 0) {
        return;
    }
    gather_timer_ -= delta_time;
    if (gather_timer_ > 0.0F) {
        return;
    }
    if (flies_.size() >= kMaxFlies) {
        gather_count_ = 0;
        return;
    }
    flies_.push_back(makeFly());
    gather_timer_ = gather_time_;
    --gather_count_;
}

// Black, as far as the fog lets them through.
// dropped: drawFlyPixel, the software renderer's own pixels, where the polygon is drawn too
// nocedit 0x004cc300
// nocturne 0x0048f490
// bw1 0x004c0080
// bw2 0x004a70b0
// bw3 0x004addd0
int CFlies::renderOpaque(const SActorRenderOwners &owners) {
    if (owners.renderer.isShadowPass() != 0) {
        return 0;
    }
    visible_ = renderIfBoxVisible(owners, [this, &owners] { drawFlies(owners); });
    return static_cast<int>(visible_);
}

// The original took each fly's place from a table of 64 steps between two control points.
void CFlies::drawFlies(const SActorRenderOwners &owners) {
    engine::CDemonRenderer &renderer = owners.renderer;
    renderer.captureTexture(texture_);
    const int alpha = getShareThroughFog(owners, getLocation().position);
    const std::span<platform::SRenderVertex> corners =
        renderer.getVertexBuffer().first(kFlyCorners);
    const int pixel = std::max(owners.two_d.getViewportHeight() / kLinesPerPixel, 1);
    for (std::size_t fly = 0; fly < flies_.size(); ++fly) {
        platform::SRenderVertex corner{
            .projected_vertex = {}, .u = kTextureCentre, .v = kTextureCentre, .a = alpha};
        owners.special.transformAndProjectPoint(corner.projected_vertex,
                                                getFlyPosition(fly).toFixed8());
        const int x = corner.projected_vertex.screen_x / kScreenOne;
        const int y = corner.projected_vertex.screen_y / kScreenOne;
        if (corner.projected_vertex.screen_x < 0 || x + pixel > owners.two_d.getClipRight() ||
            y + pixel > owners.two_d.getClipBottom()) {
            continue;
        }
        corner.projected_vertex.screen_x = x * kScreenOne;
        corner.projected_vertex.screen_y = y * kScreenOne;
        std::ranges::fill(corners, corner);
        corners[1].projected_vertex.screen_x += pixel * kScreenOne;
        corners[2].projected_vertex.screen_y += pixel * kScreenOne;
        renderer.renderTexturedDirect({.surface_normal = {}, .vertex_indices = {0, 1, 2}},
                                      kFlyFlags);
    }
}

// nocedit 0x004cc700
// nocturne 0x0048f890
// bw1 0x004c04b0
// bw2 0x004a74e0
// bw3 0x004ae200
CBoundingBox3D *CFlies::getBoundingBox(CBoundingBox3D *out_box) {
    *out_box = {.min = {.x = box_size_.x * -0.5F, .y = 0.0F, .z = box_size_.z * -0.5F},
                .max = {.x = box_size_.x * 0.5F, .y = box_size_.y, .z = box_size_.z * 0.5F}};
    return out_box;
}

// nocedit 0x004cc750
// nocturne 0x0048f8e0
// bw1 0x004c0520
// bw2 0x004a7550
// bw3 0x004ae270
ECollisionType CFlies::getCollisionType(SCollisionInfo * /*collision_info*/) {
    return ECollisionType::kNone;
}

void CFlies::gatherAbout(CDemonActor &actor, int gather_count, float flies_per_minute) {
    setLocation(actor.getLocation());
    followed_actor_ = &actor;
    flies_.clear();
    gather_count_ = gather_count;
    gather_time_ = kSecondsPerMinute / flies_per_minute;
}

void CFlies::forgetActor(const CDemonActor &actor) {
    if (followed_actor_ == &actor) {
        followed_actor_ = nullptr;
    }
}

const CDemonActor *CFlies::getFollowedActor() const {
    return followed_actor_;
}

std::size_t CFlies::getFlyCount() const {
    return flies_.size();
}

common::CVector3f CFlies::getFlyPosition(std::size_t fly) const {
    const SFly &at = flies_.at(fly);
    return evaluateSplinePoint3D(computeSplineBasis(at.t, 0.0F), at.control_points);
}

} // namespace nocturne::core
