#include "common/math/vector3f.h"
#include "core/dtrace/demonraytrace.h"
#include "core/game/automap.h"
#include "engine/package/gamecontent.h"

#include <algorithm>
#include <cmath>

namespace nocturne::core {
namespace {

constexpr float kPercentScale = 100.0F;

// 1 for plus, -1 for minus, 0 for both or neither.
[[nodiscard]] float getAxis(bool plus, bool minus) {
    return static_cast<float>(static_cast<int>(plus) - static_cast<int>(minus));
}

} // namespace

// The zoom multiplies by the same share a second, so it feels even from far out to close in. The
// pad's triggers sweep the other storeys gently as they are pulled part way, and the bindings
// only count while both are released, as the pad's own codes come on past their press threshold.
void CAutomap::process(const SAutomapControls &controls, bool blocked,
                       const common::CVector3f &hero, float delta_time, int &zoom_percent) {
    if (settings_ == nullptr) {
        open_ = false;
        return;
    }
    if (blocked) {
        open_ = false;
        map_was_down_ = controls.map;
        return;
    }
    const engine::SAutomap &settings = *settings_;
    const auto zoom_min = static_cast<float>(settings.zoom_min);
    const auto zoom_max = static_cast<float>(settings.zoom_max);
    if (controls.map && !map_was_down_) {
        open_ = !open_;
        if (open_) {
            pan_x_ = hero.x;
            pan_z_ = hero.z;
            recentre_was_down_ = controls.recentre;
            legend_shown_ = false;
            legend_was_down_ = controls.legend;
            zoom_ =
                std::clamp(static_cast<float>(zoom_percent) / kPercentScale, zoom_min, zoom_max);
        }
    }
    map_was_down_ = controls.map;
    if (!open_) {
        return;
    }
    pan(controls, delta_time);
    if (controls.recentre && !recentre_was_down_) {
        pan_x_ = hero.x;
        pan_z_ = hero.z;
    }
    recentre_was_down_ = controls.recentre;
    if (controls.legend && !legend_was_down_) {
        legend_shown_ = !legend_shown_;
    }
    legend_was_down_ = controls.legend;
    const float zoom_axis = getAxis(controls.zoom_in, controls.zoom_out);
    zoom_ = std::clamp(
        zoom_ * (1.0F + (static_cast<float>(settings.zoom_rate) * zoom_axis * delta_time)),
        zoom_min, zoom_max);
    zoom_percent = static_cast<int>(std::lround(zoom_ * kPercentScale));
    const auto deadzone = static_cast<float>(settings.trigger_deadzone);
    const auto pulled = [deadzone](float trigger) { return trigger < deadzone ? 0.0F : trigger; };
    float dim_axis = pulled(controls.axes.right_trigger) - pulled(controls.axes.left_trigger);
    if (dim_axis == 0.0F) {
        dim_axis = getAxis(controls.brighten, controls.darken);
    }
    if (dim_axis != 0.0F) {
        other_storeys_ = std::clamp(
            other_storeys_ + (dim_axis * static_cast<float>(settings.dim_rate) * delta_time), 0.0F,
            1.0F);
        other_storeys_moved_ = true;
    }
}

bool CAutomap::isOpen() const {
    return open_;
}

bool CAutomap::isLegendShown() const {
    return legend_shown_;
}

bool CAutomap::closeOnCancel() {
    const bool was_open = open_;
    open_ = false;
    return was_open;
}

// A pad's stick reads past its deadzone already, so a gentle push pans slowly; the bindings only
// count while it is centred, as its own codes come on past their threshold. A pan crosses the
// same share of the screen whatever the zoom.
void CAutomap::pan(const SAutomapControls &controls, float delta_time) {
    float across = controls.axes.move_x;
    if (across == 0.0F) {
        across = getAxis(controls.strafe_right, controls.strafe_left);
    }
    if (across == 0.0F) {
        across = getAxis(controls.turn_right, controls.turn_left);
    }
    float up = -controls.axes.move_y;
    if (up == 0.0F) {
        up = getAxis(controls.walk, controls.backup);
    }
    if (across == 0.0F && up == 0.0F) {
        return;
    }
    const engine::SAutomap &settings = *settings_;
    const float rate = static_cast<float>(settings.pan_rate) * delta_time / zoom_;
    const auto margin = static_cast<float>(settings.pan_margin);
    const common::CVector3f low = raytrace_.getBBoxMin();
    const common::CVector3f high = raytrace_.getBBoxMax();
    pan_x_ = std::clamp(pan_x_ + (across * rate), low.x - margin, high.x + margin);
    pan_z_ = std::clamp(pan_z_ + (up * rate), low.z - margin, high.z + margin);
}

} // namespace nocturne::core
