#pragma once

#include "common/fwd.h"
#include "core/enemy/bipedbones.h"
#include "core/enemy/enemy.h"
#include "core/fwd.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <string>

namespace nocturne::core {

// An enemy that shambles after the heroes, picks up what it can throw and may rise from a grave.
class CZombie : public CEnemy {
public:
    static const CDemonActorType kType;

    explicit CZombie(CActor &classes);
    ~CZombie() override;
    CZombie(const CZombie &) = delete;
    CZombie &operator=(const CZombie &) = delete;
    CZombie(CZombie &&) = delete;
    CZombie &operator=(CZombie &&) = delete;

    void setup() override;
    void process(float delta_time) override;
    int renderOpaque(const SActorRenderOwners &owners) override;
    int renderTransparent(const SActorRenderOwners &owners) override;
    int getTargetPoints(common::CVector3f *out_points_array) override;
    int shouldIgnoreForTargeting() override;
    [[nodiscard]] const CDemonActorType &getActorType() const override;
    void archive(CActorArchive &actor_archive) override;
    int isGrabbable(CDemonActor *grabber) override;
    // Only what drags it off, by kDraggingGrab.
    int canBeGrabbed(CDemonActor *grabber, int grab_type) override;
    int getGrabbed(CDemonActor *grabber, int grab_type) override;
    void processDamage(SDamageInfo *damage_info) override;
    // Between its hands, while it grabs.
    int canBeAttracted(common::CVector3f *out_attract_position) override;
    common::CMatrix3x4f *getCarryObjToBodyXForm(int hand_index,
                                                common::CMatrix3x4f *out_matrix) override;

    // How far it reaches for things to pick up, as a fraction of the most.
    [[nodiscard]] float getPickupRangeFactor() const;
    // Which things it picks up first.
    [[nodiscard]] int getPickupSeed() const;
    // The condition under which it rises from its grave.
    [[nodiscard]] const std::string &getRiseFromGraveCondition() const;
    [[nodiscard]] CDemonActor *getGraveActor() const;
    // A miner, in the mine.
    [[nodiscard]] bool isMinerZombie() const;
    [[nodiscard]] bool alwaysChasesFast() const;
    [[nodiscard]] const SBipedBones &getBones() const;
    // The model's parts, each fatal when it hasn't it but the right forearm and waist: the arms,
    // upper then lower, left then right, the waist, torso and head. -1 for no waist.
    [[nodiscard]] std::span<const int> getParts() const;
    // How long, from 0 to 1 second, it waits before rising.
    [[nodiscard]] float getRiseDelay() const;

    static constexpr int kDraggingGrab = 1;
    static constexpr std::size_t kPartCount = 7;
    // Where a model without a right forearm keeps one, hidden.
    static constexpr int kSpareForearmPart = 29;

private:
    // Where each part it looks to sits among the parts.
    static constexpr std::size_t kLeftArm = 0;
    static constexpr std::size_t kLeftForearm = 1;
    static constexpr std::size_t kRightArm = 2;
    static constexpr std::size_t kRightForearm = 3;
    static constexpr std::size_t kWaist = 4;
    static constexpr std::size_t kTorso = 5;
    static constexpr std::size_t kHead = 6;

    static constexpr std::size_t kLeftHand = 0;
    // The only hand it picks anything up in.
    static constexpr std::size_t kRightHand = 1;
    // Not bleeding out, once it has.
    static constexpr float kBledOut = -1.0F;

    // What a thing is good for: a club to swing, or something to throw.
    enum class EObjectShape : std::uint8_t {
        kNone,
        kClub,
        kMissile,
    };
    // How far off its victim an attack has it keep, and how fast it steps to; and the club that
    // strikes this frame, if one does.
    struct SAttack {
        float reach = 0.0F;
        float step_rate = 0.0F;
        CDemonActor *club = nullptr;
    };

    static std::unique_ptr<CDemonActor> create(CActor &classes);
    [[nodiscard]] bool isPartShown(std::size_t part);
    [[nodiscard]] SLimbs getLimbs() const;
    // What the blow takes off, and how much more or less it harms for where it lands.
    void processDismemberment(SDamageInfo &damage_info);
    void die();
    void dropAndClearTarget();

    // Drawn to whatever holds it, which it is free of once that lets it go.
    void beDragged(CDemonActor &grabber);
    // The frame's motion played on, each signal it gives acted on.
    void advanceMotion(float delta_time);
    void actOnSignal(int signal);
    void takeUpTarget();
    void grabVictim();
    [[nodiscard]] bool isInArms(const CCharacter &victim);
    [[nodiscard]] bool isBlockedFrom(CCharacter &victim);
    void biteVictim();
    [[nodiscard]] bool canBite(CCharacter &victim, const common::CVector3f &head);
    void toss();
    // The way to its victim, in its own space, a unit long; straight ahead with none.
    [[nodiscard]] common::CVector3f aim(CDemonActor &missile);
    void bangDoor();
    void digOrEat();

    void bleedOut(float delta_time);
    void walkAsScripted(int state);
    [[nodiscard]] std::optional<SAttack> act(float delta_time);
    void keepReach(const SAttack &attack, float delta_time);
    void moveInState(float delta_time);
    // What it ran into, a door it faces, it bangs on.
    void noticeDoor();
    void poseForFrame(float delta_time);
    void bleed();

    // One whose skeleton has a fast chase, which chases a dead hero too.
    [[nodiscard]] bool isFast();
    void resetChaseState();
    void raiseAlarm();
    // With no victim, one that is fast has the local hero, once he isn't alive.
    void turnOnDeadHero();
    [[nodiscard]] bool isFacing(const common::CVector3f &point, double most_off);
    void stand(float delta_time);
    void chase(float delta_time);
    void closeIn();
    void tossFromAfar(const CCharacter &victim);
    [[nodiscard]] int chooseAttack(CCharacter &victim);
    [[nodiscard]] std::optional<SAttack> swing();
    [[nodiscard]] std::optional<SAttack> grab();
    void eatJohn(float delta_time);
    void munch(float delta_time);
    void waitInGrave(float delta_time);
    void riseFromGrave();
    void waitToGetUp(float delta_time);

    [[nodiscard]] bool hasPickupHand();
    [[nodiscard]] bool canPickupWithHand();
    // What it carries where it picks things up; null for nothing.
    [[nodiscard]] CDemonActor *getHeldObject();
    // How long the club is reaches half as far again.
    [[nodiscard]] static float getClubReach(CDemonActor &club);
    // Whether it goes to pick something up rather than for its victim.
    [[nodiscard]] bool processPickup(float delta_time);
    [[nodiscard]] static EObjectShape classifyObjectShape(const common::CVector3f &size);
    [[nodiscard]] EObjectShape judgeObject(CDemonActor &object);
    [[nodiscard]] bool choosePickup();
    [[nodiscard]] bool goToPickup(float delta_time);
    [[nodiscard]] int walkToPickup();
    void abandonPickup(float wait);

    CActor &classes_;
    // A woman, by her model, who groans as one.
    bool female_ = false;
    // How long until it groans again when hurt.
    float pain_cooldown_ = 0.0F;
    // How long it has bled without its head or forearms.
    float bleedout_timer_ = 0.0F;
    // The handle of its last cry of alarm, 0 for none.
    std::uint32_t alert_sound_ = 0;
    SBipedBones bones_;
    std::array<int, kPartCount> parts_{};
    float rise_delay_ = 0.0F;
    // The seconds until it next tries to get up.
    float buried_timer_ = 0.0F;
    float pickup_range_factor_;
    int pickup_seed_;
    // What it is on the way to pick up, and what that, or what it holds, is good for.
    CDemonActor *pickup_target_ = nullptr;
    EObjectShape object_shape_ = EObjectShape::kNone;
    // Below 0, how long it still tries to reach that; above, how long until it looks for another.
    float approach_progress_ = 0.0F;
    // The door it bangs on.
    CDoor *target_door_ = nullptr;
    std::string rise_from_grave_condition_ = "true";
    CDemonActor *grave_actor_ = nullptr;
    bool miner_zombie_ = false;
    bool always_chase_fast_ = false;
};

} // namespace nocturne::core
