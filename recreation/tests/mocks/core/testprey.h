#pragma once

#include "core/actor/demonactor.h"
#include "core/box/boundingbox3d.h"
#include "core/charactr/damageinfo.h"
#include "tests/mocks/core/testhero.h"

#include <algorithm>
#include <vector>

namespace nocturne::core {

// A hero an enemy may hunt, held or refusing it as the test says, that keeps the blows it takes
// and is harmed no more than the test lets it.
class CTestPrey : public CTestHero {
public:
    using CTestHero::CTestHero;

    CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box) override {
        *out_box = {.min = {.x = -1.0F, .z = -1.0F}, .max = {.x = 1.0F, .y = 6.0F, .z = 1.0F}};
        return out_box;
    }

    int canBeGrabbed(CDemonActor * /*grabber*/, int /*grab_type*/) override {
        return can_be_grabbed ? 1 : 0;
    }

    int getGrabbed(CDemonActor *new_grabber, int /*grab_type*/) override {
        if (!lets_itself_be_grabbed) {
            return 0;
        }
        grabber = new_grabber;
        return 1;
    }

    CDemonActor *getGrabber() override {
        return grabber;
    }

    void releaseFromGrab() override {
        grabber = nullptr;
    }

    void processDamage(SDamageInfo *damage_info) override {
        blows.push_back(*damage_info);
        damage_info->damage_amount = std::min(damage_info->damage_amount, most_harm);
        setHitPoints(getHitPoints() - damage_info->damage_amount);
    }

    bool can_be_grabbed = true;
    bool lets_itself_be_grabbed = true;
    CDemonActor *grabber = nullptr;
    float most_harm = 1000.0F;
    std::vector<SDamageInfo> blows;
};

} // namespace nocturne::core
