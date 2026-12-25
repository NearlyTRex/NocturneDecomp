#pragma once

#include "common/random/watcomrandom.h"
#include "core/actor/actor.h"
#include "tests/mocks/core/deformablemodelfixture.h"
#include "tests/mocks/core/fakeactormission.h"
#include "tests/mocks/core/fakeactorset.h"
#include "tests/mocks/core/gameparts.h"
#include "tests/mocks/core/mockactorsounds.h"
#include "tests/mocks/core/mockeventconditions.h"
#include "tests/mocks/core/mockfireeffects.h"
#include "tests/mocks/core/mockgoreeffects.h"
#include "tests/mocks/core/mockkeyframedmodels.h"
#include "tests/mocks/engine/mockgameclock.h"
#include "tests/mocks/sound/mocksfxplayer.h"

#include <gmock/gmock.h>

#include <algorithm>
#include <array>
#include <format>
#include <map>
#include <set>
#include <span>
#include <string>
#include <string_view>

namespace nocturne::core {

// Actor classes whose characters find their models on the fixture's disk.
class CCharacterModelFixture : public CDeformableModelFixture {
protected:
    static constexpr std::array<std::string_view, 1> kOnePart = {"body"};
    static constexpr std::array<std::string_view, 1> kStandMotion = {"stand"};

    // models\<model> of one level and the parts, on data\CHAR.SKL: a root, then the bones each
    // on it, with the motions, each one frame long but in motion_lengths_, at motion_fps_'s speed.
    // A bone, part or motion named missing is left out. A bone's origin is in bone_origins_, by
    // name; otherwise it is at 0. The motions in turned_motions_ play the turned frame, the rest
    // the unturned.
    void givenCharacterModel(std::string_view model, std::span<const std::string_view> bones,
                             std::span<const std::string_view> parts = kOnePart,
                             std::string_view missing = "",
                             std::span<const std::string_view> motions = kStandMotion) {
        givenModel(model, characterModelFile(bones, parts, missing, motions));
    }

    // As givenCharacterModel, but part n is a triangle on the root, a unit wide and two high at z
    // n, and its dominant bone is bone n.
    void givenCuttableModel(std::string_view model, std::span<const std::string_view> bones,
                            std::span<const std::string_view> parts, std::string_view missing = "",
                            std::span<const std::string_view> motions = kStandMotion) {
        SDfmFile file = characterModelFile(bones, parts, missing, motions);
        file.parts.clear();
        file.vertices.clear();
        int part_count = 0;
        for (const std::string_view part : parts) {
            if (part != missing) {
                file.parts += std::format("\"{}\", {}, 0\n1,0\n", part, part_count);
                file.vertices +=
                    std::format("1\n0,1,0,0,{0}\n1\n0,1,1,0,{0}\n1\n0,1,0,2,{0}\n", part_count);
                const int first = part_count * 3;
                file.tris += std::format("0,{},0,0,{},0,0,{},0,0\n", first, first + 1, first + 2);
                ++part_count;
            }
        }
        file.lods = std::format("{},{},0,100,0\n", part_count * 3, part_count);
        givenModel(model, file);
    }

    // The skeleton as givenCharacterModel puts it on disk, and the model's file.
    SDfmFile characterModelFile(std::span<const std::string_view> bones,
                                std::span<const std::string_view> parts, std::string_view missing,
                                std::span<const std::string_view> motions) {
        std::string bone_lines = "\"Bip01\",-1\n";
        std::string angles = "1,0,0,0\n";
        std::string turned_angles = "1,0,0,0\n";
        std::string origins = originOf("Bip01");
        std::string bone_parts = "0\n";
        int bone_count = 1;
        for (const std::string_view bone : bones) {
            if (bone != missing) {
                bone_lines += std::format("\"{}\",0\n", bone);
                angles += "1,0,0,0\n";
                const auto turned = turned_bones_.find(bone);
                turned_angles +=
                    std::format("{}\n", turned == turned_bones_.end() ? "1,0,0,0" : turned->second);
                origins += originOf(bone);
                bone_parts += "0\n";
                ++bone_count;
            }
        }
        const int short_frames = turned_bones_.empty() ? 1 : 2;
        const std::string unturned_angles = angles;
        if (short_frames > 1) {
            angles += turned_angles;
        }
        int frame_count = short_frames;
        for (const auto &[motion, length] : motion_lengths_) {
            frame_count = std::max(frame_count, short_frames + length);
        }
        for (int frame = short_frames; frame < frame_count; ++frame) {
            angles += unturned_angles;
        }
        std::string root_lines;
        for (int frame = 0; frame < frame_count; ++frame) {
            root_lines += "0,0,0\n";
        }
        // State 0 is S, unless the first motion takes it; each motion after it is in a state of
        // its own, named as state_names_ has it.
        const int first_state = first_motion_in_state_zero_ ? 0 : 1;
        std::string motion_lines;
        std::string state_lines = first_motion_in_state_zero_ ? "" : "S\n";
        int motion_count = 0;
        for (const std::string_view motion : motions) {
            if (motion != missing) {
                const auto signals = motion_signals_.find(motion);
                const auto fps = motion_fps_.find(motion);
                const auto length = motion_lengths_.find(motion);
                const auto markers = motion_markers_.find(motion);
                const auto transitions = motion_transitions_.find(motion);
                const bool is_long = length != motion_lengths_.end();
                const int first_frame = turned_motions_.contains(motion) ? 1 : 0;
                motion_lines += std::format(
                    "// m\n\"{}\",{},{},{},{}\n// exit\n{},0,0\n// cmd\n1,0,0\n// back\n0,0\n"
                    "// transitions\n{}// signals\n{}// markers\n{}\n",
                    motion, fps == motion_fps_.end() ? kMotionFps : fps->second,
                    motion_count + first_state, is_long ? short_frames : first_frame,
                    is_long ? length->second : 1, is_long ? length->second : 1,
                    transitions == motion_transitions_.end() ? "0\n" : transitions->second,
                    signals == motion_signals_.end() ? "0\n" : signals->second,
                    markers == motion_markers_.end() ? "0" : markers->second);
                ++motion_count;
                const auto state_name = state_names_.find(motion);
                state_lines += std::format(
                    "{}\n", state_name == state_names_.end() ? motion : state_name->second);
            }
        }
        givenFile("data\\CHAR.SKL",
                  std::format("// v\n3\n// counts\n{},{}\n// bones\n{}// angles\n{}// roots\n{}"
                              "// canceled\n{}// motion list version\n2\n// states\n{}\n{}"
                              "// motions\n{}\n{}// origins\n{}",
                              bone_count, frame_count, bone_lines, angles, root_lines, root_lines,
                              motion_count + first_state, state_lines, motion_count, motion_lines,
                              origins));
        std::string part_lines;
        int part_count = 0;
        for (const std::string_view part : parts) {
            if (part != missing) {
                part_lines += std::format("\"{}\", 0, 0\n0,0\n", part);
                ++part_count;
            }
        }
        return {.counts = std::format("1,1,1,{},{}\n", bone_count, part_count),
                .lods = "1,0,0,100,0\n",
                .skeleton = "CHAR.SKL\n",
                .parts = part_lines,
                .vertices = "1\n0,1,0,0,0\n",
                .tris = "",
                .caps = "",
                .textures = "SKIN.RAW\n",
                .origins = origins,
                .scale = "1,1,1\n",
                .bias = "0,0,0\n",
                .bone_parts = bone_parts};
    }

    [[nodiscard]] std::string originOf(std::string_view bone) const {
        const auto found = bone_origins_.find(bone);
        return std::format("{}\n", found == bone_origins_.end() ? "0,0,0" : found->second);
    }

    std::map<std::string_view, std::string_view> bone_origins_;
    // A motion's signals, by name, as the file lists them: their count, then each frame and value.
    // A motion not here has none.
    std::map<std::string_view, std::string_view> motion_signals_;
    // A motion's frames a second, by name; a motion not here plays kMotionFps.
    static constexpr int kMotionFps = 30;
    std::map<std::string_view, int> motion_fps_;
    // A motion longer than a frame, by name: that many, all unturned.
    std::map<std::string_view, int> motion_lengths_;
    // A motion's markers, by name, as the file lists them: their count, then each frame.
    std::map<std::string_view, std::string_view> motion_markers_;
    // A motion's transitions, by name, as the file lists them: their count, then each one's state
    // wanted, command, motion and frame to go to, seconds and whether it keeps the state.
    std::map<std::string_view, std::string_view> motion_transitions_;
    // The first motion in state 0, as a character's stand is, rather than after an empty S.
    bool first_motion_in_state_zero_ = false;
    // The name of a motion's own state, by the motion's; a motion not here names its state.
    std::map<std::string_view, std::string_view> state_names_;
    // A second frame, in which the bones here, by name, are turned as given (w,x,y,z) and the
    // rest aren't; none without any. The motions named play it.
    std::map<std::string_view, std::string_view> turned_bones_;
    std::set<std::string_view> turned_motions_;
    ::testing::NiceMock<engine::MockGameClock> clock_;
    CGameParts game_parts_{clock_, dosio_};
    common::CWatcomRandom crt_;
    ::testing::NiceMock<MockKeyFramedModels> keyframed_models_;
    ::testing::NiceMock<MockEventConditions> actor_events_;
    CFakeActorSet actor_set_;
    CFakeActorMission actor_mission_;
    ::testing::NiceMock<sound::MockSfxPlayer> actor_sfx_;
    ::testing::NiceMock<MockActorSounds> actor_sounds_;
    ::testing::NiceMock<MockFireEffects> fire_effects_;
    ::testing::NiceMock<MockGoreEffects> gore_effects_;
    CActor classes_{game_parts_.getGame(), crt_,          models_,        keyframed_models_,
                    actor_events_,         actor_set_,    actor_mission_, actor_sfx_,
                    actor_sounds_,         fire_effects_, gore_effects_,  game_parts_.getConsole()};
};

} // namespace nocturne::core
