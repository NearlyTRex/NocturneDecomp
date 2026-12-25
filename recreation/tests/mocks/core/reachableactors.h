#pragma once

#include "common/math/vector3f.h"
#include "core/boxactor/boxactor.h"
#include "core/door/door.h"
#include "core/door/doortype.h"
#include "core/lever/lever.h"
#include "core/lever/levertype.h"
#include "tests/mocks/core/testfieldsarchive.h"

#include <format>
#include <string>
#include <string_view>
#include <utility>

namespace nocturne::core {

// Doors, levers and boxes for a hero to use, read as their classes' latest versions with the
// model "one.kfm", then put where the test says.

inline std::string ruleBlock(std::string_view rule) {
    return rule.empty() ? "{\n0\n}" : std::format("{{\n1\n{}\n}}", rule);
}

// A closed door that opens from either side, raising "Open", without a lock.
struct SDoorFields {
    EDoorType type = EDoorType::kVertical;
    EDoorSide side = EDoorSide::kRight;
    EDoorState state = EDoorState::kClosed;
    EDoorSwing swing = EDoorSwing::kClockwise;
    int key_mask = 0;
    // As its file lists one: "condition" => "event".
    std::string_view rule{};
    EDoorOpenSides sides = EDoorOpenSides::kBoth;
    common::CVector3f position{};
};

inline void readDoor(CDoor &door, const SDoorFields &fields) {
    CTestFieldsArchive archive(
        door, CDoor::kType, 11,
        std::format("\"one.kfm\"\n{}\n{}\n{}\n{}\n\"Open\"\n\"Close\"\n\"\"\n\"\"\n{}\n{},{},{}\n"
                    "0,0,0\n0\n1\n1\n1\n0\n\"\"\n\"\"\n0\n{}\n0\n0\n{}\n1\n\"rattle.wav\"\n",
                    std::to_underlying(fields.type), std::to_underlying(fields.side),
                    std::to_underlying(fields.state), std::to_underlying(fields.swing),
                    fields.key_mask, fields.position.x, fields.position.y, fields.position.z,
                    ruleBlock(fields.rule), std::to_underlying(fields.sides)));
    door.archive(archive.get());
    door.setLocation({.position = fields.position});
    door.updateOrientationMatrix();
}

// Set up and standing where it is reached for: three and a half above it, unless it swings.
inline void placeDoor(CDoor &door, const SDoorFields &fields) {
    readDoor(door, fields);
    door.setup();
    door.process(0.0F);
}

// An unthrown lever, its handle its model's second vertex.
struct SLeverFields {
    std::string_view rule{};
    ELeverOpenSides sides = ELeverOpenSides::kBoth;
    common::CVector3f position{};
};

inline void placeLever(CLever &lever, const SLeverFields &fields) {
    CTestFieldsArchive archive(
        lever, CLever::kType, 8,
        std::format("\"one.kfm\"\n0\n\"\"\n\"\"\n\"\"\n0\n1\n\"(none)\"\n1\n0\n0\n{}\n{}\n1\n",
                    ruleBlock(fields.rule), std::to_underlying(fields.sides)));
    lever.archive(archive.get());
    lever.setup();
    lever.setLocation({.position = fields.position});
}

// A weightless box, sounding of "scrape.wav" when pushed.
inline void placeBox(CBoxActor &box, bool can_be_pushed, const common::CVector3f &position) {
    CTestFieldsArchive archive(
        box, CBoxActor::kType, 15,
        std::format("\"one.kfm\"\n0\n0\n0,0,0\n\"\"\n\"\"\n0\n\"(none)\"\n{}\n\"(none)\"\n0\n"
                    "{{\nv\n1\ns\n0,0,0\n0,0,0\n0,0,0\n0\n0,0,0\n0,0,0\n0\n}}\n1\n1\n0\n0\n"
                    "\"(none)\"\n\"\"\n0\n\"scrape.wav\"\n1\n",
                    can_be_pushed ? 1 : 0));
    box.archive(archive.get());
    box.setup();
    box.setLocation({.position = position});
}

} // namespace nocturne::core
