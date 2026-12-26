#pragma once

#include "core/charactr/character.h"
#include "core/fwd.h"
#include "core/path/pathmap.h"

#include <memory>

namespace nocturne::core {

// A character the heroes don't fight: one that stands, walks and talks. The virtual functions not
// ported yet quit when called.
class CNPC : public CCharacter {
public:
    static const CDemonActorType kType;

    explicit CNPC(CActor &classes);
    ~CNPC() override;
    CNPC(const CNPC &) = delete;
    CNPC &operator=(const CNPC &) = delete;
    CNPC(CNPC &&) = delete;
    CNPC &operator=(CNPC &&) = delete;

    void setup() override;
    void process(float delta_time) override;
    void renderBackground(int layer_flag, const SActorRenderOwners &owners) override;
    CPathMap *getPathMap() override;
    [[nodiscard]] const CDemonActorType &getActorType() const override;
    void archive(CActorArchive &actor_archive) override;
    // Unless it is one the heroes may shoot.
    int isInvulnerable() override;
    void processDamage(SDamageInfo *damage_info) override;

    // Whether the heroes may shoot it.
    [[nodiscard]] bool isShootable() const;
    // Whether, once dead, it has left its pool of blood.
    [[nodiscard]] bool hasLeftBloodPool() const;
    // Told to stand if its motion walks or runs with no walk under way.
    void standUnlessSent();

private:
    static std::unique_ptr<CDemonActor> create(CActor &classes);
    // Its motion as its walk goes.
    void walkAsScripted();
    // Its motion in the state of the name, or one of those numbered after it, NAME_1 on, at
    // random; false when it has none.
    bool playOneOf(std::string_view state_name);

    CActor &classes_;
    // Kept at the NPC, for those heading to it to find their way by.
    CPathMap path_map_;
    bool shootable_ = false;
    bool left_blood_pool_ = false;
};

} // namespace nocturne::core
