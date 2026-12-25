#pragma once

#include "common/fwd.h"
#include "core/charactr/character.h"
#include "core/charactr/damageinfo.h"
#include "core/enemy/bipedbones.h"
#include "core/fwd.h"

#include <cstdint>
#include <string>
#include <string_view>

namespace nocturne::core {

// A character that hunts the heroes: one it has as its victim, else one it can see or reach, and
// a patrol or a post to guard between.
class CEnemy : public CCharacter {
public:
    // Abstract: missions can't hold one.
    static const CDemonActorType kType;

    // Its speed and size are a little different from every other enemy's, drawn from the
    // classes' random numbers.
    explicit CEnemy(CActor &classes);
    ~CEnemy() override;
    CEnemy(const CEnemy &) = delete;
    CEnemy &operator=(const CEnemy &) = delete;
    CEnemy(CEnemy &&) = delete;
    CEnemy &operator=(CEnemy &&) = delete;

    void setup() override;
    void renderBackground(int layer_flag, const SActorRenderOwners &owners) override;
    int getTargetPoints(common::CVector3f *out_points_array) override;
    void archive(CActorArchive &actor_archive) override;
    void releaseVictim() override;
    void onVictimLost(CDemonActor *lost_actor) override;
    void processDamage(SDamageInfo *damage_info) override;
    // Where it sees from, in its own space.
    virtual common::CVector3f *getTargetPoint(common::CVector3f *out_point);
    // Its victim chosen, kept or let go as the frame's time passes.
    virtual void updateVictim(float delta_time);

    // Whether the blow, at the point or along the line in the world, strikes its victim, which
    // then takes it and bleeds.
    bool testAttackRadius(common::CVector3f *point, float radius, SDamageInfo *damage_info);
    bool testAttackLine(common::CVector3f *start, common::CVector3f *end, SDamageInfo *damage_info);
    // Whether no voxel stands between them; false for no target.
    [[nodiscard]] bool canSeeTarget(CDemonActor *target);
    // The victim a script gives it, over any it would choose; with none it chooses again.
    void setVictim(CDemonActor *victim);
    // A script's word that it is to have no victim at all, until setVictim.
    void keepFromVictims();
    // Whether it is walking its patrol.
    bool updatePatrol(float delta_time);

    // How fast it moves, as a multiple of its kind's.
    [[nodiscard]] float getSpeed() const;
    // Whether, once dead, it has left its pool of blood.
    [[nodiscard]] bool hasLeftBloodPool() const;
    // Whether the editor's randomizer may swap it for another enemy.
    [[nodiscard]] bool isRandomizable() const;
    // The victim a script gave it, if any.
    [[nodiscard]] CDemonActor *getScriptVictim() const;
    [[nodiscard]] bool isKeptFromVictims() const;
    // Whether it was hurt and still turns on whoever hurt it.
    [[nodiscard]] bool isInCombat() const;
    // The waypoints it patrols, by name.
    [[nodiscard]] const std::string &getPatrolNamePattern() const;
    // How far from where it stands it will chase.
    [[nodiscard]] float getGuardDistance() const;
    // How far above or below it a victim may be.
    [[nodiscard]] float getVictimHeight() const;
    [[nodiscard]] CDemonActor *getVictim() const;

protected:
    // The range the ghoul, mobster, werewolf and zombie each give themselves.
    static constexpr SDetectionRange kEnemyDetectionRange{.min = 50.0F, .max = 100.0F};

    // The model's parts a blow may land on, -1 for one it hasn't.
    struct SLimbs {
        int left_arm = SDamageInfo::kNoPart;
        int left_forearm = SDamageInfo::kNoPart;
        int right_arm = SDamageInfo::kNoPart;
        int right_forearm = SDamageInfo::kNoPart;
        int waist = SDamageInfo::kNoPart;
        int torso = SDamageInfo::kNoPart;
        int head = SDamageInfo::kNoPart;
    };
    // A blow that may cut, but met no part, given an arm, a forearm, the head or the torso.
    void chooseHitPart(SDamageInfo &damage_info, const SLimbs &limbs);
    // The part the blow met taken off if the odds have it, its own for a limb and fixed for the
    // head and torso: an arm with its forearm, the torso with all it holds. Whether it was.
    bool loseHitPart(SDamageInfo &damage_info, const SLimbs &limbs, float torso_chance);
    // A blow to the head harms more, and one to neither it nor the body less.
    static void weighHitPart(SDamageInfo &damage_info, const SLimbs &limbs);

    // For a derived class that saved these again with its own fields.
    void archiveSpeed(CActorArchive &actor_archive);
    void archiveGuardDistance(CActorArchive &actor_archive);
    void setVictimHeight(float victim_height);
    // Whether it goes after a victim it can't see but could walk to.
    void setPathsToNewTargets(bool paths_to_new_targets);
    // Its victim, which only a character is; null for none.
    [[nodiscard]] CCharacter *getVictimCharacter() const;
    void clearVictim();
    // The character its victim, whatever it would choose itself.
    void turnOn(CCharacter &victim);
    void setGuardDistance(float guard_distance);

    // Its motion taken to the state at once.
    void sendTo(int state);
    void say(std::string_view sound_name);
    // Unless the handle's sound still plays, the sound, its handle kept.
    void sayOnce(std::uint32_t &handle, std::string_view sound_name);
    // The points it is aimed at: its spine, then whichever of its upper arms, head and torso
    // still show, the first turning with its place in the set's list, so those side by side are
    // aimed at differently. How many there are.
    int takeTargetPoints(common::CVector3f *out_points_array, const SLimbs &limbs,
                         const SBipedBones &bones);
    [[nodiscard]] static common::CVector3f findMiddle(const common::CVector3f &a,
                                                      const common::CVector3f &b);
    // Moved by its motion, its steps and its fall, passing by the victim it holds.
    void moveForFrame(float delta_time);
    // From where each part it lost was, an arm's stump only once.
    void bleedFromStumps(const SLimbs &limbs, const SBipedBones &bones);
    // Whether its cylinder, moved a little each of four ways, meets nothing.
    [[nodiscard]] bool hasRoomToRise();

    // Dead, a pool of red blood left under its root bone, once, unless it lies on a platform.
    void leaveBloodPool();
    // The seconds before it attacks again.
    [[nodiscard]] bool isAttackCoolingDown() const;
    void setAttackCooldown(float seconds);
    void passAttackCooldown(float delta_time);

private:
    // Out of combat, and due to look for a victim again.
    void standDown();
    [[nodiscard]] bool areEnemiesHeld() const;
    [[nodiscard]] CCharacter *findVictim();
    // Whether the target's path map has a way from here.
    [[nodiscard]] bool canReach(CCharacter &target);
    bool drawBlood(const common::CVector3f &at, const SDamageInfo &damage_info);

    static constexpr float kDefaultGuardDistance = 100.0F;
    static constexpr float kDefaultVictimHeight = 6.0F;

    CActor &classes_;
    float speed_ = 1.0F;
    bool left_blood_pool_ = false;
    bool randomizable_ = true;
    CDemonActor *script_victim_ = nullptr;
    // The original's marker of a victim, no actor's address.
    bool kept_from_victims_ = false;
    std::string patrol_name_pattern_;
    float guard_distance_ = kDefaultGuardDistance;
    float victim_height_ = kDefaultVictimHeight;
    CDemonActor *victim_ = nullptr;
    // The seconds until it looks for a victim again.
    float victim_search_timer_ = 0.0F;
    bool in_combat_ = false;
    bool paths_to_new_targets_ = true;
    float attack_cooldown_ = 0.0F;
};

} // namespace nocturne::core
