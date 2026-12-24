#pragma once

#include "core/fwd.h"
#include "core/hero/hero.h"
#include "core/skeleton/deformablemodelinstance.h"

#include <memory>
#include <string>

namespace nocturne::core {

// The hero Moloch, who morphs between a man and a demon.
class CMoloch : public CHero {
public:
    static const CDemonActorType kType;

    explicit CMoloch(CActor &classes);
    ~CMoloch() override;
    CMoloch(const CMoloch &) = delete;
    CMoloch &operator=(const CMoloch &) = delete;
    CMoloch(CMoloch &&) = delete;
    CMoloch &operator=(CMoloch &&) = delete;

    void setup() override;
    void process(float delta_time) override;
    int renderOpaque(const SActorRenderOwners &owners) override;
    [[nodiscard]] const CDemonActorType &getActorType() const override;
    void archive(CActorArchive &actor_archive) override;
    void processDamage(SDamageInfo *damage_info) override;
    void drawWeapon(int drawn) override;
    int isWeaponDrawn() override;

    // The conditions that turn Moloch into the demon and back into the human.
    [[nodiscard]] const std::string &getHumanToDemonCondition() const;
    [[nodiscard]] const std::string &getDemonToHumanCondition() const;
    [[nodiscard]] bool isInHumanForm() const;
    [[nodiscard]] bool isMorphing() const;
    [[nodiscard]] float getMorphTimer() const;
    // The model of the form Moloch isn't in, which he morphs into.
    [[nodiscard]] CDeformableModelInstance &getOtherFormModel();

private:
    static std::unique_ptr<CDemonActor> create(CActor &classes);

    // His own model and the other form's, as his form has them, each found.
    void initFormModels();
    // His motion played on by the time, with each signal it gives.
    void advanceMotion(float delta_time);
    // His controls, as the game steers him.
    void processAI(float delta_time);
    void moveByControls(float turn_speed);
    // On a walk he is given: standing or walking as it goes, standing with no way.
    void walkAsScripted();
    void moveForFrame(float delta_time);
    void startMorph();
    // The other form following his motion, and the forms swapped once the morph is over.
    void continueMorph(float delta_time);
    // Whether the event condition for leaving his form holds.
    [[nodiscard]] bool wantsOtherForm() const;

    CActor &classes_;
    CDeformableModelInstance other_form_model_;
    std::string human_to_demon_condition_ = "molochToDemon";
    std::string demon_to_human_condition_ = "molochToHuman";
    bool in_human_form_ = true;
    bool morphing_ = false;
    float morph_timer_ = 0.0F;
};

} // namespace nocturne::core
