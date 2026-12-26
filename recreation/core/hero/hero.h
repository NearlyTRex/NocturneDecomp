#pragma once

#include "common/fwd.h"
#include "core/charactr/character.h"
#include "core/fwd.h"
#include "core/hero/gasmaskstate.h"
#include "core/hero/herocontroltype.h"
#include "core/hero/herotask.h"
#include "core/inv/inventory.h"
#include "core/path/pathmap.h"
#include "core/playerinput.h"

#include <cstdint>
#include <string_view>

namespace nocturne::core {

// A character the player, or the game for the player's partner, controls. The virtual functions
// not ported yet quit when called.
class CHero : public CCharacter {
public:
    // Abstract: missions can't hold one.
    static const CDemonActorType kType;

    explicit CHero(CActor &classes);
    ~CHero() override;
    CHero(const CHero &) = delete;
    CHero &operator=(const CHero &) = delete;
    CHero(CHero &&) = delete;
    CHero &operator=(CHero &&) = delete;

    // Finds its model, sets the character up, then each item it carries.
    void setup() override;
    int isInMotion() override;
    int testCylinderCollision(SCollisionReturnInfo *collision_info, float tolerance) override;
    int testLineIntersection(common::CVector3f *line_start, common::CVector3f *line_end,
                             common::CVector3f *out_intersection_point) override;
    CPathMap *getPathMap() override;
    void archive(CActorArchive &actor_archive) override;
    // Even while invincible.
    void kill(EDamageType damage_type, const common::CVector3f *damage_direction,
              float impact_force) override;
    int isInvulnerable() override;
    int isGrabbable(CDemonActor *grabber) override;
    // Any way but the ordinary one, which its skeleton needs a state for.
    int canBeGrabbed(CDemonActor *grabber, int grab_type) override;
    // Held by the grabber from now, posed so; 0 when it can't be.
    int getGrabbed(CDemonActor *grabber, int grab_type) override;
    void releaseFromGrab() override;
    virtual void createDefaultWeapon();
    virtual void drawWeapon(int drawn) = 0;
    virtual int isWeaponDrawn() = 0;
    virtual void reset();
    // Whether the hero's flashlight is on: only the Stranger has one to switch.
    [[nodiscard]] virtual bool isFlashlightOn() const;

    // What each found to do with what is in front of the hero; false for nothing.
    // The actor answering the action button nearest used, which takes the button.
    bool tryInteract();
    // A character with something to say when talked to, talked to.
    bool tryTalkToNearbyCharacter();
    // A closed door, for tryOpenDoor to open: how it moves. kByItself once its rules have run, or
    // it opens by itself; kNone for none, or one that won't open.
    EDoorMove tryOpenNearbyDoor();
    // The door found opened, with a key when it takes one; false, said and heard, without it.
    bool tryOpenDoor();
    // A lever for executeLeverPull to pull. True takes the action button; false too for one whose
    // rules ran instead.
    bool tryPullLever();
    bool executeLeverPull();
    // A box to push, now or already.
    bool tryPushNearbyBox();
    // For a hero whose body plays no part in it: the first of an actor to use, a door to open,
    // someone to talk to and a lever to pull, done at once.
    bool interactWithWorld();
    void stopPushingBox();
    int tryApproachNearbyActor();
    void stopNearbyInteraction();
    int tryUseSelectedItem();
    void executeObjectPickup(int hand_index);
    void addCarriedItemToInventory(int hand_index);
    void removeMatchingKeys(std::uint32_t key_mask);
    // The task, the hero's controls let go.
    void setAiTask(EHeroTask ai_task);
    void setControlType(EHeroControlType control_type);
    // The nearest live enemy with a point to aim at, counting height double, and how far it is;
    // none about 100 away or more, and then 9999.9.
    CEnemy *closestEnemy(float *out_distance);

    [[nodiscard]] EHeroControlType getControlType() const;
    // What the hero was on the way to, as the file names it; null for nothing.
    [[nodiscard]] CDemonActor *getObjectToPickUp() const;
    [[nodiscard]] CDemonActor *getDoorToOpen() const;
    [[nodiscard]] CDemonActor *getLeverToPull() const;
    [[nodiscard]] CDemonActor *getLadderToClimb() const;
    [[nodiscard]] CDemonActor *getPushedObject() const;
    [[nodiscard]] EHeroTask getAiTask() const;
    [[nodiscard]] EGasMaskState getGasMaskState() const;
    [[nodiscard]] CInventory &getInventory();
    // The controls it acts on, which the player's machine fills for a player's hero.
    [[nodiscard]] SPlayerInput &getPlayerInput();

protected:
    // What the hero was on the way to, but not what it pushed, for a derived class whose older
    // files held them.
    void archiveInteractionTargets(CActorArchive &actor_archive);
    // Nothing pushed, and no lever or ladder to go to.
    void clearPushLeverAndLadder();
    void clearLadderToClimb();
    void clearObjectToPickUp();
    void setGasMaskState(EGasMaskState gas_mask_state);

    // What a blow came to: no harm, some, or no hit points left.
    enum class EBlow : std::uint8_t { kHarmless, kHurt, kFatal };
    // The blow's harm taken off the hit points, none while invincible or while the script allows
    // none, and invincible from now for the seconds given.
    EBlow takeBlow(SDamageInfo &damage_info, float invincible_seconds);
    // A killing blow's harm made up with a health item, when the player's game uses them so and
    // it is an attack.
    void spendHealthItemOn(const SDamageInfo &damage_info);
    // Let go of and put in the state, with flies on their way.
    void startDying(int dying_state);
    [[nodiscard]] bool isInvincible() const;
    void setInvincible(float seconds);
    void passInvincibility(float delta_time);

private:
    // Whether its skeleton, once its model is loaded, has the state.
    [[nodiscard]] bool hasMotionState(std::string_view state_name);

    CActor &classes_;
    // Kept at the hero, for those following it to find their way by.
    CPathMap path_map_;
    CInventory inventory_;
    SPlayerInput player_input_;
    EHeroControlType control_type_ = EHeroControlType::kAi;
    CDemonActor *object_to_pick_up_ = nullptr;
    CDemonActor *door_to_open_ = nullptr;
    CDemonActor *lever_to_pull_ = nullptr;
    CDemonActor *ladder_to_climb_ = nullptr;
    CDemonActor *pushed_object_ = nullptr;
    EHeroTask ai_task_ = EHeroTask::kKill;
    EGasMaskState gas_mask_state_ = EGasMaskState::kAway;
    // The seconds nothing harms the hero for, after a blow.
    float invincibility_timer_ = 0.0F;
};

} // namespace nocturne::core
