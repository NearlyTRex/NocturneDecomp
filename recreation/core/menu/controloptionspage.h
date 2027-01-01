#pragma once

#include "core/fwd.h"
#include "core/menu/menupage.h"

#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {

// Control Options as the enhanced game has it: the control type, what a moved pan-and-scan view
// does, the key bindings, the mouse's sensitivity, inversion and capture, and for a gamepad what its
// right stick does up and down, its sticks' tuning and its calibration. Always run, aiming and auto
// health moved to the Gameplay options.
class CControlOptionsPage final : public CMenuPage {
public:
    CControlOptionsPage(CMenu &menu, const SMenuOwners &owners);

    [[nodiscard]] std::optional<std::string> title() override;
    [[nodiscard]] std::string_view getLayoutId() const override;
    void build(std::vector<SMenuLine> &lines) override;
    EMenuOutcome choose(int id, EMenuStep step) override;
    // Cancel leaves, but a gamepad nobody has centred is calibrated first.
    EMenuOutcome endFrame() override;

private:
    // The game's text for a label id.
    [[nodiscard]] std::string label(std::string_view id) const;
    [[nodiscard]] std::string getSensitivityText(std::string_view id, int sensitivity) const;
    // Either way, wrapping, with the new type's default bindings.
    void stepControlType(EMenuStep step);
    // Off, In game and Always, either way, wrapping.
    void stepMouseCapture(EMenuStep step);

    const SMenuOwners &owners_;
};

} // namespace nocturne::core
