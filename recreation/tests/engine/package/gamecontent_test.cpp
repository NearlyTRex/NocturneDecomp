#include "engine/package/gamecontent.h"
#include "tests/mocks/common/required.h"
#include "tests/mocks/engine/shippedgamecontent.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::engine {
namespace {

using ::testing::ElementsAre;

SGameStory story(std::string id, std::string name) {
    return {.id = std::move(id),
            .name = std::move(name),
            .title = "T",
            .year = 0,
            .loading = {},
            .unlock = {},
            .required_stories = {},
            .chapters = {{.name = "C", .mission = "c.msn", .needs_full_install = false}}};
}

SLoadingPicture picture(std::string id, bool random) {
    return {.id = std::move(id), .fit = {}, .random = random, .pictures = {}};
}

SMergedGameContent merge(std::initializer_list<const SGameContent *> in_order) {
    const std::vector<const SGameContent *> list(in_order);
    return mergeGameContent(list);
}

TEST(GameContent, NothingMergedIsEmpty) {
    EXPECT_EQ(merge({}).content, SGameContent{});
}

TEST(GameContent, ALaterPackagesValuesWinAndUnsetOnesLeaveTheEarlier) {
    SGameContent base;
    base.title = "Base";
    base.front_end = getShippedGameContent().front_end;
    base.copyright = SCopyright{.bitmap_font = "Base", .os_font = "(c) Base"};
    base.death_banner =
        SDeathBanner{.text = "Dead", .place = {.anchor = EHudAnchor::Centre, .x = 0, .y = 0}};
    base.iris = SIris{.opens_session = false, .black_frames = 3};
    base.battery = SBattery{.gauge = false};
    base.flashlight = SFlashlight{.options = false};
    base.flame = SFlame{.torch_sound = "env-torch.wav"};
    base.smoke = SSmoke{.opacity = 0x4000};
    base.bullet_holes = SBulletHoles{.on_level_ground = true};
    base.blood = SBlood{.splat_opacity = 0x8000};
    base.walk_timeout = SWalkTimeout{.walk = {}, .turn_seconds = 2.0};
    base.script = SScriptRun{.steps_per_frame = 1551};
    base.death = SDeath{.fades = false};
    base.automap = SAutomap{.completion_percent = 50};
    base.automap_look = SAutomapLook{.margin = 3};
    base.health_bar = SHealthBar{.place = {.anchor = EHudAnchor::TopLeft, .x = 1, .y = 2}};
    base.inventory_panel = SInventoryPanel{.place = {.anchor = EHudAnchor::Top, .x = 1, .y = 2}};
    base.inventory_detail_view = true;
    base.status_bars = SStatusBars{.place = {.anchor = EHudAnchor::Left, .x = 1, .y = 2}};
    base.message_line = SMessageLine{.place = {.anchor = EHudAnchor::Right, .x = 1, .y = 2}};
    base.credits = SGameCredits{.text = "a.txt",
                                .image = "a",
                                .fit = {},
                                .music = "a.mp3",
                                .column_scroll = {},
                                .fade_loop = {},
                                .two_column = {}};
    base.menu = getShippedGameContent().menu;
    common::required(base.menu).left = 1;
    base.loading_min_seconds = 3.0;
    SGameContent mod;
    mod.loading_min_seconds = 0.0;
    mod.title = "Mod";
    mod.copyright = SCopyright{.bitmap_font = "Mod", .os_font = "(c) Mod"};
    mod.front_end.loading_indicator = "progress_bar";
    mod.menu = getShippedGameContent().menu;
    common::required(mod.menu).left = 4;
    const SGameContent merged = merge({&base, &mod}).content;
    EXPECT_EQ(merged.title, "Mod");
    EXPECT_EQ(merged.front_end.title_backdrop, "sky_scene");
    EXPECT_EQ(merged.front_end.loading_indicator, "progress_bar");
    EXPECT_EQ(merged.loading_min_seconds, 0.0);
    EXPECT_EQ(merged.copyright, mod.copyright);
    EXPECT_EQ(merged.death_banner, base.death_banner);
    EXPECT_EQ(merged.iris, base.iris);
    EXPECT_EQ(merged.battery, base.battery);
    EXPECT_EQ(merged.flashlight, base.flashlight);
    EXPECT_EQ(merged.flame, base.flame);
    EXPECT_EQ(merged.smoke, base.smoke);
    EXPECT_EQ(merged.bullet_holes, base.bullet_holes);
    EXPECT_EQ(merged.blood, base.blood);
    EXPECT_EQ(merged.walk_timeout, base.walk_timeout);
    EXPECT_EQ(merged.script, base.script);
    EXPECT_EQ(merged.death, base.death);
    EXPECT_EQ(merged.automap, base.automap);
    EXPECT_EQ(merged.automap_look, base.automap_look);
    EXPECT_EQ(merged.health_bar, base.health_bar);
    EXPECT_EQ(merged.inventory_panel, base.inventory_panel);
    EXPECT_EQ(merged.inventory_detail_view, base.inventory_detail_view);
    EXPECT_EQ(merged.status_bars, base.status_bars);
    EXPECT_EQ(merged.message_line, base.message_line);
    EXPECT_EQ(merged.credits, base.credits);
    EXPECT_EQ(merged.menu, mod.menu);
}

TEST(GameContent, AStoryOrPictureWithAnIdTakenReplacesItWhereItStands) {
    SGameContent base;
    base.stories = {story("one", "One"), story("two", "Two")};
    base.loading = {picture("a", true), picture("b", true)};
    SGameContent mod;
    mod.stories = {story("one", "First"), story("three", "Three")};
    mod.loading = {picture("a", false), picture("c", true)};
    const auto view = [](std::string_view model, std::optional<double> turn_y,
                         std::optional<double> distance) {
        return SInventoryItemView{.id = std::string(model),
                                  .turn_x = std::nullopt,
                                  .turn_y = turn_y,
                                  .turn_z = std::nullopt,
                                  .distance = distance,
                                  .spin = std::nullopt};
    };
    const auto weapon = [](std::string_view id, std::string_view class_name) {
        SWeaponSpec spec;
        spec.id = id;
        spec.class_name = class_name;
        return spec;
    };
    base.weapons = {weapon("pistol", "CGun"), weapon("melee", "CMelee")};
    mod.weapons = {weapon("melee", "CAxe"), weapon("colonel_sidearm", "CGun")};
    base.inventory_views = {view("axe1.kfm", 1.0, {}), view("ax.kfm", 2.0, {})};
    mod.inventory_views = {view("ax.kfm", 10.0, {}), view("lamp.kfm", {}, 3.0)};
    const SGameContent merged = merge({&base, &mod}).content;
    EXPECT_THAT(merged.weapons, ElementsAre(base.weapons[0], mod.weapons[0], mod.weapons[1]));
    EXPECT_THAT(merged.inventory_views, ElementsAre(base.inventory_views[0], mod.inventory_views[0],
                                                    mod.inventory_views[1]));
    EXPECT_THAT(merged.stories,
                ElementsAre(story("one", "First"), story("two", "Two"), story("three", "Three")));
    EXPECT_THAT(merged.loading,
                ElementsAre(picture("a", false), picture("b", true), picture("c", true)));
}

TEST(GameContent, TranslationsMergeKeyByKeyPerLanguage) {
    SGameContent base;
    base.translations["de"] = {{"Yes", "Ja"}, {"No", "Nein"}};
    SGameContent mod;
    mod.translations["de"] = {{"No", "Nee"}};
    mod.translations["fr"] = {{"Yes", "Oui"}};
    const SGameContent merged = merge({&base, &mod}).content;
    EXPECT_EQ(merged.translations.at("de"), (TranslationTable{{"Yes", "Ja"}, {"No", "Nee"}}));
    EXPECT_EQ(merged.translations.at("fr"), (TranslationTable{{"Yes", "Oui"}}));
}

TEST(GameContent, LabelsMergeKeyByKey) {
    SGameContent base;
    base.labels = {{"S T A R T", "START"}, {"Q U I T", "QUIT"}};
    SGameContent mod;
    mod.labels = {{"Q U I T", "EXIT"}};
    EXPECT_EQ(merge({&base, &mod}).content.labels,
              (TranslationTable{{"S T A R T", "START"}, {"Q U I T", "EXIT"}}));
}

TEST(GameContent, AStoryNamingWhatNoPackageHasIsNoted) {
    SGameContent content;
    content.loading = {picture("load1", true)};
    SGameStory pictured = story("pictured", "P");
    pictured.loading = "load1";
    SGameStory unpictured = story("unpictured", "U");
    unpictured.loading = "gone";
    SGameStory needy = story("needy", "N");
    needy.required_stories = {"pictured", "absent"};
    content.stories = {pictured, unpictured, needy, story("plain", "Plain")};
    EXPECT_THAT(merge({&content}).notes,
                ElementsAre("the story unpictured names a loading picture gone no package has",
                            "the story needy needs a story absent no package has, so it isn't "
                            "listed"));
}

SActStats layout(std::string id) {
    SActStats stats;
    stats.id = std::move(id);
    return stats;
}

// A later package's set replaces the one with its name in any case, and its layout the one with
// its id; new ones go at the end.
TEST(GameContent, SetsMergeByNameIgnoringCaseAndLayoutsById) {
    SGameContent base;
    base.sets = {{.id = "hq", .act_stats = std::nullopt}, {.id = "town", .act_stats = "a"}};
    base.act_stats = {layout("a"), layout("b")};
    SGameContent mod;
    mod.sets = {{.id = "HQ", .act_stats = "b"}, {.id = "hub", .act_stats = std::nullopt}};
    SActStats wider = layout("a");
    wider.wrap_width = 2;
    mod.act_stats = {wider};
    const SGameContent merged = merge({&base, &mod}).content;
    EXPECT_EQ(merged.sets, (std::vector<SSetMeaning>{{.id = "HQ", .act_stats = "b"},
                                                     {.id = "town", .act_stats = "a"},
                                                     {.id = "hub", .act_stats = std::nullopt}}));
    EXPECT_EQ(merged.act_stats, (std::vector{wider, layout("b")}));
}

TEST(GameContent, ASetNamingALayoutNoPackageHasIsNoted) {
    SGameContent content;
    content.sets = {{.id = "hq", .act_stats = std::nullopt},
                    {.id = "town", .act_stats = "a"},
                    {.id = "mill", .act_stats = "gone"}};
    content.act_stats = {layout("a")};
    EXPECT_THAT(merge({&content}).notes,
                ElementsAre("the set mill names act stats gone no package has"));
}

TEST(GameContent, AFinishedActNamingALayoutNoPackageHasIsNoted) {
    SGameContent content;
    content.act_stats = {layout("a")};
    content.finished_act =
        SFinishedAct{.act_stats = "a", .to_be_continued_seconds = {}, .stats_after_credits = false};
    EXPECT_THAT(merge({&content}).notes, ::testing::IsEmpty());
    content.finished_act = SFinishedAct{};
    EXPECT_THAT(merge({&content}).notes, ::testing::IsEmpty());
    SGameContent mod;
    mod.finished_act = SFinishedAct{
        .act_stats = "gone", .to_be_continued_seconds = 5.0, .stats_after_credits = false};
    const SMergedGameContent merged = merge({&content, &mod});
    EXPECT_EQ(merged.content.finished_act, mod.finished_act);
    EXPECT_THAT(merged.notes, ElementsAre("the finished act names act stats gone no package has"));
}

// The look can come from another package than the automap's.
TEST(GameContent, AnAutomapWithoutALookIsDroppedAndNoted) {
    SGameContent content;
    content.automap = SAutomap{};
    SGameContent look;
    look.automap_look = SAutomapLook{};
    const SMergedGameContent merged = merge({&content, &look});
    EXPECT_EQ(merged.content.automap, content.automap);
    EXPECT_THAT(merged.notes, ::testing::IsEmpty());
    const SMergedGameContent alone = merge({&content});
    EXPECT_EQ(alone.content.automap, std::nullopt);
    EXPECT_THAT(alone.notes,
                ElementsAre("the automap has no [looks.automap] in any package, so the "
                            "game has no automap"));
}

// A set's own table, its name in any case, else the default's, else none.
TEST(GameContent, ASetsMeaningIsItsOwnOrTheDefaults) {
    SGameContent content;
    EXPECT_EQ(findSetMeaning(content, "hq"), nullptr);
    content.sets = {{.id = "HQ", .act_stats = std::nullopt}};
    EXPECT_EQ(findSetMeaning(content, "town"), nullptr);
    EXPECT_EQ(findSetMeaning(content, "hq"), content.sets.data());
    content.sets.push_back({.id = "Default", .act_stats = "a"});
    EXPECT_EQ(findSetMeaning(content, "town"), &content.sets[1]);
    EXPECT_EQ(findSetMeaning(content, "hQ"), content.sets.data());
}

TEST(GameContent, ALayoutIsFoundByItsId) {
    SGameContent content;
    content.act_stats = {layout("a"), layout("b")};
    EXPECT_EQ(findActStats(content, "b"), &content.act_stats[1]);
    EXPECT_EQ(findActStats(content, "B"), nullptr);
}

} // namespace
} // namespace nocturne::engine
