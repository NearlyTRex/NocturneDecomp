#pragma once

#include "common/fwd.h"
#include "common/math/vector3f.h"
#include "core/actor/demonactor.h"
#include "core/actor/groundtype.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/door/doortype.h"
#include "core/event/rulelist.h"
#include "core/fwd.h"
#include "core/oneshotstate.h"

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>

namespace nocturne::core {

// A door in the set, opened and closed by events, keys and its rules. The virtual functions not
// ported yet quit when called.
class CDoor : public CDemonActor {
public:
    static const CDemonActorType kType;

    // Its model is found among those the classes hold.
    explicit CDoor(CActor &classes);
    ~CDoor() override;
    CDoor(const CDoor &) = delete;
    CDoor &operator=(const CDoor &) = delete;
    CDoor(CDoor &&) = delete;
    CDoor &operator=(CDoor &&) = delete;

    // Finds its model; events left at their defaults are named after the door, as <name>Open and
    // <name>Close.
    void setup() override;
    void process(float delta_time) override;
    int renderOpaque(const SActorRenderOwners &owners) override;
    void renderBackground(int layer_flag, const SActorRenderOwners &owners) override;
    // Its model's first frame's box.
    CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box) override;
    ECollisionType getCollisionType(SCollisionInfo *collision_info) override;
    EGroundType getGroundType() override;
    int getBlockVirtualDirectorFlag() override;
    int allowBulletHoles() override;
    // A closed door is put where it is closed and keeps paths out of where it stands.
    void updateCollisionData(CDemonSet &set) override;
    [[nodiscard]] const CDemonActorType &getActorType() const override;
    void archive(CActorArchive &actor_archive) override;

    void onOpened();
    void setSwingRange(float swing_range);
    common::CVector3f *getOpenStandPos(common::CVector3f *out_pos, common::CVector3f *direction,
                                       common::CVector3f *actor_pos);
    // How it moves for the opener, by the side it is on; locked from that side only, it rattles and
    // says so. An unknown type is fatal.
    EDoorMove getMoveType(CDemonActor *opener);
    // Rattled, unless it still rattles.
    void onLocked();

    [[nodiscard]] const CKeyFramedModelInstance &getModel() const;
    [[nodiscard]] EDoorType getDoorType() const;
    [[nodiscard]] EDoorSide getDoorSide() const;
    [[nodiscard]] EDoorState getDoorState() const;
    [[nodiscard]] EDoorSwing getDoorSwing() const;
    // The events that open and close the door.
    [[nodiscard]] const std::string &getOpenEvent() const;
    [[nodiscard]] const std::string &getCloseEvent() const;
    [[nodiscard]] const std::string &getOpenSound() const;
    [[nodiscard]] const std::string &getCloseSound() const;
    [[nodiscard]] const std::string &getLockedSound() const;
    // The keys that open the door, a bit each; none for a door that isn't locked.
    [[nodiscard]] int getKeyMask() const;
    // Where the door is when closed, and how it is turned.
    [[nodiscard]] const common::CVector3f &getOriginalPosition() const;
    [[nodiscard]] const common::CVector3f &getOriginalOrientation() const;
    // How far open the door is, out of the most it opens.
    [[nodiscard]] float getParam() const;
    [[nodiscard]] float getMaxParam() const;
    [[nodiscard]] float getOpenSpeed() const;
    [[nodiscard]] float getCloseSpeed() const;
    // The events the door raises once open and once closed.
    [[nodiscard]] const std::string &getEventWhenOpen() const;
    [[nodiscard]] const std::string &getEventWhenClosed() const;
    // Whether the door opens only once, and how far it has got.
    [[nodiscard]] EOneShotState getOneShotState() const;
    // What the door runs as it is asked to open.
    [[nodiscard]] const CRuleList &getOpenRules() const;
    [[nodiscard]] bool isPlottedAsBoxInShadow() const;
    [[nodiscard]] EDoorOpenSides getAllowedSides() const;
    [[nodiscard]] float getSwingRange() const;
    // Where whoever opens the door reaches for it, in the world.
    [[nodiscard]] const common::CVector3f &getOpenPosition() const;

private:
    static std::unique_ptr<CDemonActor> create(CActor &classes);

    // Moves and turns the door as far open as its param has it, from where it is closed, and
    // finds where it is reached for. A swing range nudges it once by up to that much along x and
    // z, then is spent. An unknown type is fatal.
    void reposition();
    // Nothing for a door without the sound.
    void playDoorSound(std::string &sound_name);

    CActor &classes_;
    common::CVector3f open_position_;
    static constexpr std::string_view kDefaultOpenEvent = "defaultDoorOpen";
    static constexpr std::string_view kDefaultCloseEvent = "defaultDoorClose";

    CKeyFramedModelInstance model_;
    EDoorType door_type_ = EDoorType::kSwing;
    EDoorSide door_side_ = EDoorSide::kRight;
    EDoorState door_state_ = EDoorState::kClosed;
    EDoorSwing door_swing_ = EDoorSwing::kClockwise;
    std::string open_event_{kDefaultOpenEvent};
    std::string close_event_{kDefaultCloseEvent};
    std::string open_sound_;
    std::string close_sound_;
    std::string locked_sound_ = "door-locked.wav";
    std::uint32_t locked_sfx_handle_ = 0;
    int key_mask_ = 0;
    common::CVector3f original_position_;
    common::CVector3f original_orientation_;
    float param_ = 0.0F;
    float max_param_ = 1.0F;
    float open_speed_ = 1.0F;
    float close_speed_ = 1.0F;
    EGroundType ground_type_ = EGroundType::kDefault;
    std::string event_when_open_;
    std::string event_when_closed_;
    EOneShotState one_shot_ = EOneShotState::kNo;
    CRuleList open_rules_;
    bool block_virtual_director_ = true;
    bool plot_as_box_in_shadow_ = false;
    EDoorOpenSides allowed_sides_ = EDoorOpenSides::kBoth;
    bool allow_bullet_holes_ = true;
    float swing_range_ = 0.0F;
};

} // namespace nocturne::core
