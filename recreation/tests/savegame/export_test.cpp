#include "savegame/container.h"
#include "savegame/export.h"
#include "savegame/originalformat.h"
#include "savegame/recreationformat.h"
#include "savegame/save.h"
#include "savegame/testing/testsaves.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <string>
#include <string_view>

namespace nocturne::savegame {
namespace {

using test::blairWitch1Text;
using test::blairWitch3Text;
using test::kBlocks;
using test::nocturneText;

std::string recreationFile(std::string_view text, const std::string &game) {
    SSave save = readOriginalText(text, game).save.value_or(SSave{});
    save.game = game;
    return pack(writeRecreationText(save), EContainer::Recreation);
}

// The text an export holds, its CR LFs made LF; empty when a line ends any other way.
std::string exportedText(const SExport &made) {
    std::string text = unpack(made.bytes);
    for (std::size_t end = text.find('\n'); end != std::string::npos; end = text.find('\n', end)) {
        if (end == 0 || text[end - 1] != '\r') {
            return "";
        }
        text.erase(end - 1, 1);
    }
    return text;
}

TEST(SaveExport, AnExportIsTheFileTheGameWrote) {
    const SExport nocturne = exportToOriginal(recreationFile(nocturneText(), "nocturne"));
    EXPECT_EQ(nocturne.error, "");
    EXPECT_EQ(nocturne.extension, "noc");
    EXPECT_FALSE(isRecreationSave(nocturne.bytes));
    EXPECT_EQ(exportedText(nocturne), nocturneText());
    const SExport bw1 = exportToOriginal(recreationFile(blairWitch1Text(), "blairwitch1"));
    EXPECT_EQ(exportedText(bw1), blairWitch1Text());
    const SExport bw3 = exportToOriginal(recreationFile(blairWitch3Text(), "blairwitch3"));
    EXPECT_EQ(bw3.extension, "sav");
    EXPECT_EQ(exportedText(bw3), blairWitch3Text());
}

// The map, the walks and the cameras' extra state are the recreation's own.
TEST(SaveExport, AnExportHasNothingTheGameDidntWrite) {
    const std::string blocks(kBlocks);
    EXPECT_EQ(exportedText(exportToOriginal(recreationFile(nocturneText() + blocks, "nocturne"))),
              nocturneText());
    EXPECT_EQ(
        exportedText(exportToOriginal(recreationFile(blairWitch3Text() + blocks, "blairwitch3"))),
        blairWitch3Text());
    const std::string bw2 =
        exportedText(exportToOriginal(recreationFile(blairWitch1Text() + blocks, "blairwitch2")));
    EXPECT_EQ(bw2.rfind("// .NOC file version\n10\n", 0), 0U);
    EXPECT_EQ(bw2.find("//-- BEGIN Automap"), std::string::npos);
    EXPECT_EQ(bw2.find("//-- BEGIN Walks"), std::string::npos);
    EXPECT_EQ(bw2.find("//-- BEGIN Cameras"), std::string::npos);
}

TEST(SaveExport, WhatCantBeExportedSaysWhy) {
    EXPECT_EQ(exportToOriginal(nocturneText()).error, "it is an original game's save already");
    EXPECT_NE(exportToOriginal("nsav 1\nnonsense").error, "");
    EXPECT_EQ(exportToOriginal(recreationFile(nocturneText(), "mine")).error,
              "no original game is called mine");
}

} // namespace
} // namespace nocturne::savegame
