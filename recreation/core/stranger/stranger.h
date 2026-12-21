#pragma once

#include "common/fwd.h"
#include "common/math/vector3f.h"
#include "core/dmodel/keyframedmodelinstance.h"
#include "core/fwd.h"
#include "core/hero/hero.h"
#include "core/hero/herobones.h"
#include "core/stranger/strangerstates.h"

#include <array>
#include <memory>

namespace nocturne::core {

// The bones and motions of the Stranger's skeleton his own code poses and plays.
struct SStrangerBones {
    SHeroBones bones;
    int neck = 0;
    int spine1 = 0;
    int pelvis = 0;
    // The motions that start his turns on the spot, left then right.
    int turn_left_start_motion = 0;
    int turn_right_start_motion = 0;
};

// The hero the Stranger. The virtual functions not ported yet quit when called.
class CStranger : public CHero {
public:
    static const CDemonActorType kType;

    explicit CStranger(CActor &classes);
    ~CStranger() override;
    CStranger(const CStranger &) = delete;
    CStranger &operator=(const CStranger &) = delete;
    CStranger(CStranger &&) = delete;
    CStranger &operator=(CStranger &&) = delete;

    void setup() override;
    void process(float delta_time) override;
    int renderOpaque(const SActorRenderOwners &owners) override;
    int renderTransparent(const SActorRenderOwners &owners) override;
    void setPositionAndOrientation(common::CVector3f *new_position,
                                   common::CVector3f *new_orientation) override;
    void drop(CDemonActor *carrier, common::CVector3f *drop_position) override;
    [[nodiscard]] const CDemonActorType &getActorType() const override;
    void archive(CActorArchive &actor_archive) override;
    int getGrabbed(CDemonActor *grabber, int grab_type) override;
    void processDamage(SDamageInfo *damage_info) override;
    EDeathState getDeathState() override;
    void dropCarriedObject(int hand_index, common::CVector3f *drop_direction) override;
    common::CMatrix3x4f *getCarryObjToBodyXForm(int hand_index,
                                                common::CMatrix3x4f *out_matrix) override;
    void drawWeapon(int drawn) override;
    int isWeaponDrawn() override;
    void reset() override;

    // The ladder the Stranger was on the way down; null for none.
    [[nodiscard]] CDemonActor *getLadderToDescend() const;
    [[nodiscard]] bool areGunsDrawn() const;
    // His own flashlight, each hero having one (the decomp's hero_light.h).
    [[nodiscard]] bool isFlashlightOn() const override;
    // The weapon in the Stranger's hands; null for none.
    [[nodiscard]] CDemonActor *getWeapon() const;
    // The action waiting to start, 0 for none.
    [[nodiscard]] int getActionPending() const;
    [[nodiscard]] const SStrangerBones &getBones() const;
    // Where his right hand and right upper arm are as he picks something up, in his model's space:
    // the reach his arm is aimed by.
    [[nodiscard]] const common::CVector3f &getPickupRightHandPosition() const;
    [[nodiscard]] const common::CVector3f &getPickupRightUpperArmPosition() const;
    [[nodiscard]] const CKeyFramedModelInstance &getHat() const;
    [[nodiscard]] int getHeadPart() const;

protected:
    // One step of his frame, which process takes in quarters for the finer motions. Virtual only
    // so a test can stand in for it; the original's isn't.
    virtual void processFrame(float delta_time);
    // His motion played on by the time, with each signal it gives.
    void processMotionEvents(float delta_time);
    // While the DebugActionPending condition holds, the console's line for each thing that holds
    // him back this frame.
    void noteWhatHoldsHim();

private:
    static constexpr auto kNoStateIndices = [] {
        std::array<int, stranger::kStateNames.size()> indices{};
        indices.fill(-1);
        return indices;
    }();

    static std::unique_ptr<CDemonActor> create(CActor &classes);

    // Whether his controls move him this frame: not while he picks something up, opens a door,
    // sits, or is hurt or dead.
    [[nodiscard]] bool maySteer();
    // Whether he handles his weapons: not while he sits, or is hurt or dead.
    [[nodiscard]] bool mayWield();
    [[nodiscard]] bool isHurtOrDead();
    // Picking something up, or about to.
    [[nodiscard]] bool isPickingUp() const;
    // Opening a door, or about to.
    [[nodiscard]] bool isOpeningDoor();
    // His draw control drawing his guns or putting them away, a put-away putting his flashlight
    // out; his light control lighting it or putting it out, where his weapon can take it.
    void drawAndLight();
    // His arms' layer actions played on toward the pose his weapons, his gas mask and his actions
    // call for, in up to two goes.
    void updateWeaponLayerActions(float delta_time);
    // The pose his arms are to take, part of updateWeaponLayerActions in the original.
    [[nodiscard]] int chooseWeaponPose();
    // The action button: fire acts.
    void handleActionButton();
    // Posed as his motion has him, his arms' layer action over it, and turned to what he reaches
    // for.
    void updateProceduralAnimation();
    // His arms' layer action blended over his upper body, by as much as it is away from his stand
    // and his state lets it.
    void makeDrawDecision();
    // His coat held by his forearms as his arms pass it, and blown by his climbing.
    void updateClothSimulation();
    // The move his controls ask for, his turn over the frame and his strafe, and a jump from it.
    void steerByControls(float delta_time, float turn_speed);
    // On a walk he is given: standing, walking or running as it goes, standing with no way, his
    // own motion's move dropped.
    void walkAsScripted();
    // Whether any of the motion playing is in the state, or a NaN share of it.
    [[nodiscard]] bool isInState(stranger::EStrangerState state);
    // His skeleton's number for the state, -1 where it has none.
    [[nodiscard]] int stateIndex(stranger::EStrangerState state) const;
    // The state of the motion playing, by its name.
    [[nodiscard]] stranger::EStrangerState currentState();
    // How much of the motion playing is in the state: none of a state his skeleton lacks, which
    // no motion is in.
    [[nodiscard]] float stateBlendWeight(stranger::EStrangerState state);
    // The state asked of his motion; asking for one his skeleton lacks asks for none, as asking
    // for a state numbered below 0 always did.
    void setDesiredState(stranger::EStrangerState state, bool force_immediate);
    // Whether he moves this frame: not sitting on his ground, off a platform.
    [[nodiscard]] bool movesThisFrame();
    // Moved by his motion, and through his jumps and falls, landing and falling as they end.
    void moveForFrame(float delta_time);
    // His jump's descent slowing by the deceleration, until he falls.
    void descend(float deceleration, float delta_time, common::CVector3f &move,
                 common::CVector3f &velocity);
    // The landing that ends the state's fall or jump, hurt from a high fall.
    void land(stranger::EStrangerState state);

    void handleMotionSignal(int signal);
    // A step of the foot's bone: on a ladder at its rungs' ground, else on the ground while he
    // walks, runs or backs up.
    void stepWith(int foot_bone);
    // The object he reached for in hand, or forgotten when it can't be picked up.
    void takeInHand();
    // A kick at the enemy grabbing him, which lets him go.
    void kickGrabber();
    // A grunt for a blow from a grabber in front of him.
    void gruntAtGrabber();
    void jump(float speed);

    CActor &classes_;
    IEventConditions &events_;
    SStrangerBones bones_;
    // His skeleton's number for each of his states, by name, -1 where it has none.
    std::array<int, stranger::kStateNames.size()> state_indices_ = kNoStateIndices;
    common::CVector3f pickup_right_hand_position_;
    common::CVector3f pickup_right_upper_arm_position_;
    CKeyFramedModelInstance hat_;
    int head_part_ = 0;
    CDemonActor *ladder_to_descend_ = nullptr;
    bool guns_drawn_ = false;
    CDemonActor *weapon_ = nullptr;
    int action_pending_ = 0;
    // His jump's speed forward.
    float jump_speed_ = 0.0F;
    // How long he has been off the ground.
    float airborne_time_ = 0.0F;
    // How fast he rose or fell as his last move started.
    float fall_speed_ = 0.0F;
    bool flashlight_on_ = false;
};

} // namespace nocturne::core
