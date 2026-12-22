#include "common/error/error.h"
#include "common/math/extendedfloat.h"
#include "core/charactr/character.h"
#include "core/motion/motionlist.h"
#include "core/skeleton/deformablemodelinstance.h"

#include <algorithm>
#include <cstddef>
#include <string>
#include <string_view>

namespace nocturne::core {

namespace {

using common::CExtendedFloat;

// A pose no layer action reaches takes this long to reach.
constexpr float kUnreachable = 1e10F;
// The time a layer action's search starts from, longer than any it finds.
constexpr float kLongestChoice = 999.0F;
// Within so much of either end, a layer action is at that end.
constexpr double kAtStart = 1e-5;
constexpr double kAtEnd = 0.99999;

// A place in a layer action kept within its ends, a NaN one at its end.
float withinEnds(float t) {
    t = std::max(t, 0.0F);
    return t <= 1.0F ? t : 1.0F;
}

[[noreturn]] void invalidLayerAction(std::string_view function) {
    common::displayErrorAndQuit(
        std::string("CCharacter::").append(function).append(" - invalid layerActionIndex"));
}

} // namespace

// More than the table holds is fatal.
// nocedit 0x0042e5d0
// nocturne 0x0042a760
// bw1 0x00434320
// bw2 0x0042a330
// bw3 0x004337e0
void CCharacter::addLayerAction(int from_pose, int to_pose, std::string_view motion_name,
                                int direction) {
    if (layer_actions_.size() >= kMaxLayerActions) {
        common::displayErrorAndQuit("CCharacter::addLayerAction - too many");
    }
    layer_actions_.push_back({.from_pose = from_pose,
                              .to_pose = to_pose,
                              .motion_name = std::string(motion_name),
                              .direction = direction});
}

// Only with a model. Each action's motion must be in its motion list. The quickest times are
// relaxed once, in the original's order, each sum held at the x87's precision as it is compared.
// nocedit 0x0042e670
// nocturne 0x0042a800
// bw1 0x004343c0
// bw2 0x0042a3d0
// bw3 0x00433880
void CCharacter::buildLayerActionTimes() {
    if (model_.getModelName().empty()) {
        return;
    }
    for (std::array<float, kPoseCount> &row : pose_times_) {
        row.fill(kUnreachable);
    }
    const CMotionList &motions = *model_.getMotionList();
    for (SLayerAction &action : layer_actions_) {
        const SMotion &motion = motions.getMotions()[static_cast<std::size_t>(
            motions.findMotionIndex(action.motion_name, true))];
        action.duration = static_cast<float>(motion.frame_count) / motion.fps;
        const auto from = static_cast<std::size_t>(action.from_pose);
        const auto to = static_cast<std::size_t>(action.to_pose);
        if (action.direction >= 0) {
            pose_times_[from][to] = action.duration;
        }
        if (action.direction <= 0) {
            pose_times_[to][from] = action.duration;
        }
    }
    for (std::size_t pose = 0; pose < kPoseCount; ++pose) {
        pose_times_[pose][pose] = 0.0F;
    }
    for (std::array<float, kPoseCount> &from : pose_times_) {
        for (std::size_t via = 0; via < kPoseCount; ++via) {
            for (std::size_t to = 0; to < kPoseCount; ++to) {
                const CExtendedFloat through =
                    CExtendedFloat(from[via]) + CExtendedFloat(pose_times_[via][to]);
                if (!(through >= CExtendedFloat(from[to]))) {
                    from[to] = through.toFloat();
                }
            }
        }
    }
}

// The action's place is first kept within its ends, a NaN one at its end. An action either way
// goes the way that reaches the pose sooner, the rest of the action and the time on from its end,
// each sum rounded but the backward one first compared at the x87's precision; even, it goes
// forward unless its start is the quicker from the pose, or either time is NaN. Not enough time moves it on by the time,
// worked at the x87's precision, kept within its ends.
// nocedit 0x0042e370
// nocturne 0x0042a500
// bw1 0x004340b0
// bw2 0x0042a0c0
// bw3 0x00433580
int CCharacter::advanceLayerAction(float &remaining_time, int target_pose) {
    if (layer_action_index_ < 0 ||
        static_cast<std::size_t>(layer_action_index_) >= layer_actions_.size()) {
        invalidLayerAction("advanceLayerAction");
    }
    const SLayerAction &action = layer_actions_[static_cast<std::size_t>(layer_action_index_)];
    layer_action_t_ = withinEnds(layer_action_t_);
    const float forward_left =
        ((CExtendedFloat(1.0) - CExtendedFloat(layer_action_t_)) * CExtendedFloat(action.duration))
            .toFloat();
    const float back_left = layer_action_t_ * action.duration;
    int direction = action.direction;
    if (direction == kEitherWayLayerAction) {
        const auto target = static_cast<std::size_t>(target_pose);
        const float to_time = pose_times_[static_cast<std::size_t>(action.to_pose)][target];
        const float from_time = pose_times_[static_cast<std::size_t>(action.from_pose)][target];
        const float forward_total =
            (CExtendedFloat(to_time) + CExtendedFloat(forward_left)).toFloat();
        const CExtendedFloat back_total = CExtendedFloat(from_time) + CExtendedFloat(back_left);
        if (!(back_total >= CExtendedFloat(forward_total))) {
            direction = kBackLayerAction;
        } else if (!(forward_total >= back_total.toFloat())) {
            direction = kForwardLayerAction;
        } else {
            direction = !(from_time >= to_time) ? kBackLayerAction : kForwardLayerAction;
        }
    }
    const float needed = direction < 0 ? back_left : forward_left;
    if (!(remaining_time >= needed)) {
        layer_action_t_ =
            withinEnds((CExtendedFloat(static_cast<double>(direction)) *
                            CExtendedFloat(remaining_time) / CExtendedFloat(action.duration) +
                        CExtendedFloat(layer_action_t_))
                           .toFloat());
        remaining_time = 0.0F;
        return -1;
    }
    remaining_time -= needed;
    if (direction >= 0) {
        layer_action_t_ = 1.0F;
        return action.to_pose;
    }
    layer_action_t_ = 0.0F;
    return action.from_pose;
}

// Between its ends, or at the pose, it keeps on. Otherwise of the actions that can leave the end
// it is at, the one whose length and time on from its far end is least, that sum held at the
// x87's precision as it is compared; a NaN sum is taken. A NaN place is at its start.
// nocedit 0x0042e8c0
// nocturne 0x0042aa50
// bw1 0x00434610
// bw2 0x0042a620
// bw3 0x00433ae0
void CCharacter::chooseNextLayerAction(int target_pose) {
    if (layer_action_index_ < 0 ||
        static_cast<std::size_t>(layer_action_index_) >= layer_actions_.size()) {
        invalidLayerAction("chooseNextLayerAction");
    }
    const SLayerAction &current = layer_actions_[static_cast<std::size_t>(layer_action_index_)];
    int pose = current.from_pose;
    if (static_cast<double>(layer_action_t_) >= kAtStart) {
        if (static_cast<double>(layer_action_t_) <= kAtEnd) {
            return;
        }
        pose = current.to_pose;
    }
    if (pose == target_pose) {
        return;
    }
    const auto target = static_cast<std::size_t>(target_pose);
    float best = kLongestChoice;
    for (std::size_t index = 0; index < layer_actions_.size(); ++index) {
        const SLayerAction &action = layer_actions_[index];
        const bool leaves_forward = action.direction >= 0 && action.from_pose == pose;
        const bool leaves_back = action.direction <= 0 && action.to_pose == pose;
        if (!leaves_forward && !leaves_back) {
            continue;
        }
        const int far_end = leaves_forward ? action.to_pose : action.from_pose;
        const CExtendedFloat time =
            CExtendedFloat(action.duration) +
            CExtendedFloat(pose_times_[static_cast<std::size_t>(far_end)][target]);
        if (!(time >= CExtendedFloat(best))) {
            layer_action_t_ = leaves_forward ? 0.0F : 1.0F;
            layer_action_index_ = static_cast<int>(index);
            best = time.toFloat();
        }
    }
}

// Summed at the x87's precision. An index past the actions is fatal, where the original read
// past them.
// nocedit 0x0042e840
// nocturne 0x0042a9d0
// bw1 0x00434590
// bw2 0x0042a5a0
// bw3 0x00433a60
float CCharacter::getLayerActionBlendWeight(int pose) {
    if (layer_action_index_ < 0 ||
        static_cast<std::size_t>(layer_action_index_) >= layer_actions_.size()) {
        invalidLayerAction("getLayerActionBlendWeight");
    }
    const SLayerAction &action = layer_actions_[static_cast<std::size_t>(layer_action_index_)];
    const float toward = pose == action.to_pose ? layer_action_t_ : 0.0F;
    if (pose != action.from_pose) {
        return toward;
    }
    return ((CExtendedFloat(1.0) - CExtendedFloat(layer_action_t_)) + CExtendedFloat(toward))
        .toFloat();
}

} // namespace nocturne::core
