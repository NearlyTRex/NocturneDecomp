#pragma once

#include "common/fwd.h"
#include "core/fwd.h"
#include "core/motion/motiontransitioncmd.h"

#include <string>
#include <string_view>

namespace nocturne::core {

// The two of the skeleton's frames a point in a motion lies between, and how far towards the
// second it is.
struct SInterpolationFrames {
    int frame_1 = 0;
    int frame_2 = 0;
    float blend_weight = 0.0F;
};

// Plays an actor's motions from its motion list: which motion and frame it is at, and how it is
// moving to the next.
class CMotionController {
public:
    // jumpToMotion's frame for the one findPatchToFrame picks.
    static constexpr float kPatchFrame = -1.0F;

    CMotionController();
    virtual ~CMotionController();
    CMotionController(const CMotionController &) = delete;
    CMotionController &operator=(const CMotionController &) = delete;
    CMotionController(CMotionController &&) = delete;
    CMotionController &operator=(CMotionController &&) = delete;

    virtual int findPatchToFrame(int source_motion_index, float source_frame,
                                 int target_motion_index);
    virtual void accumulateScaledRootMotion(float start_frame, float end_frame, float scale_factor);

    // Plays the time on, in at most five steps, each first taking any route to the wanted state:
    // the motion runs to its exit, or the tween to its midpoint, where the motions swap, and on to
    // its end. A step stops at a signal, and the signal is returned with the time not yet played
    // left in delta_time. Otherwise 0, and delta_time is 0.
    int advance(float &delta_time);
    // From the motion list.
    [[nodiscard]] const SMotion &getCurrentMotion() const;
    // Wants the state, -1 for none; one past the list's states is fatal. A new state drops the
    // transition under way, turning a tween back from before its midpoint. Forced, the current
    // motion's route to the state is taken at once.
    void setDesiredState(int desired_state_index, bool force_immediate);
    // setDesiredState of the state of that name; a name the motion list lacks is fatal.
    void setDesiredStateByName(std::string_view state_name, bool force_immediate);
    // Looks up the motion a file named, which isn't ported yet.
    void setMotionList(const CMotionList &motion_list);
    // Null until setMotionList.
    [[nodiscard]] const CMotionList *getMotionList() const;
    // The current motion's state, from the motion list.
    [[nodiscard]] std::string_view getCurrentStateName() const;
    // How much of the pose is the state's: all of it when its motion plays, none when another's
    // does, and in a tween the share of whichever end is the state's.
    [[nodiscard]] float getStateBlendWeight(int desired_state_index) const;
    // jumpToMotion of the motion of that name in the motion list; a name it lacks is fatal.
    void jumpToMotionByName(std::string_view motion_name, float frame_number);
    // Starts the motion at the frame, or at the frame findPatchToFrame gives for kPatchFrame,
    // dropping any transition or tween under way.
    void jumpToMotion(int target_motion_index, float target_frame_number);
    [[nodiscard]] float frameToMarkerPosition() const;
    // The motion's frame at the place among its markers.
    float markerPositionToFrame(int motion_index, float marker_position);
    // From the motion's first frame up to its last; past the last, towards where its forward
    // exit jumps to when it jumps from there.
    [[nodiscard]] SInterpolationFrames getFramesForInterpolation(int motion_index,
                                                                 float frame_number) const;
    // Reads the motion and frame a file saved, as an index or a quoted name, to the end of the
    // line. Neither is fatal.
    void load(common::CTextScanner &scanner);
    // The motion by name and the frame, on a line at the save's level. With no name it is the
    // motion list's current motion's; with no motion list that is fatal.
    void save(CSaveText &save) const;
    void render(CDemonActor *actor);

    [[nodiscard]] int getCurrentMotionIndex() const;
    [[nodiscard]] float getCurrentFrameNumber() const;
    // The motion a file named instead of giving its index, until it is looked up; empty for none.
    [[nodiscard]] const std::string &getCurrentMotionName() const;
    // The state setDesiredState last moved to, or -1.
    [[nodiscard]] int getStateIndex() const;
    [[nodiscard]] const SMotionTransition *getInTransition() const;
    [[nodiscard]] EMotionTransitionCmd getTweenType() const;
    // From 0 to 1 through a tween, -1 outside one.
    [[nodiscard]] float getTweenProgress() const;
    // The motion and frame the tween blends towards.
    [[nodiscard]] int getTweenTargetMotion() const;
    [[nodiscard]] float getTweenTargetFrame() const;
    // Of the tween, a second.
    [[nodiscard]] float getTweenSpeed() const;
    // Once it has swapped its motions at the midpoint.
    [[nodiscard]] bool isTweenPastMidpoint() const;
    // keepState: the midpoint makes the state landed in the one wanted.
    [[nodiscard]] bool getTweenSetsNewState() const;

private:
    // The progress a tween starts at, as the original's float holds it.
    static constexpr float kTweenStartProgress = 0.001F;

    void reset();
    void clearTweenState();
    // The current motion's route to the wanted state, taken unless it is the one under way.
    // True when it cut straight to the motion.
    bool findAndStartTransition();
    // Cuts to the motion at once without a tween time, else starts the tween towards it.
    void startTransition(const SMotionTransition &transition);
    // Swaps the motion and frame with the tween's target, and the tween's progress runs back.
    void reverseTransition();
    // One step of advance outside a tween: as far as the exit, then through it.
    int stepToExit(float &step_time);
    // One step of advance in a tween: as far as its midpoint or end, playing the motions it plays.
    int stepTween(float &step_time);
    // The frame played on for the time, gathering the root motion scaled; past the motion's end
    // it holds the last frame for a tween exit, else takes the exit.
    int advanceFrameAndCheckSignals(int &motion_index, float &frame_number, float delta_time,
                                    float scale_factor);
    // The frame played on towards the exit; out_transition is where the step goes and
    // delta_time is cut to the time it took.
    int advanceFrameToExitPoint(int motion_index, float current_frame, float &delta_time,
                                SMotionTransition &out_transition);
    // remaining_time cut to what the motion can play from the frame.
    void advanceTween(int motion_index, float current_frame, float &remaining_time) const;

    const CMotionList *motion_list_ = nullptr;
    int current_motion_index_ = 0;
    float current_frame_number_ = 0.0F;
    std::string current_motion_name_;
    int state_index_ = -1;
    const SMotionTransition *in_transition_ = nullptr;
    EMotionTransitionCmd tween_type_ = EMotionTransitionCmd::MOTION_CMD_NONE;
    float tween_progress_ = -1.0F;
    float tween_speed_ = 0.0F;
    int tween_target_motion_ = 0;
    float tween_target_frame_ = 0.0F;
    // Past the midpoint from the start, so a new controller has no stale tween to turn back.
    bool tween_past_midpoint_ = true;
    bool tween_sets_new_state_ = false;
};

} // namespace nocturne::core
