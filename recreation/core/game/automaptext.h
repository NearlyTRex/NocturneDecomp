#pragma once

#include "engine/fwd.h"

#include <cstddef>
#include <functional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {

// A control the automap screen borrows, as its help line names it: its label, then the names of
// the bindings that drive it.
struct SAutomapHelpControl {
    std::string label;
    std::vector<std::string> names;
};

// The automap screen's text, as the game names it: the font, the place the heading names, the
// label after the explored share once the map is complete, the labels of the look's marker key
// items from the first, which are as many of them as the key shows, and the controls borrowed.
// Without a font there is no text, and the map has the whole window.
struct SAutomapText {
    engine::CBitFont *font = nullptr;
    std::string place;
    std::string complete;
    std::vector<std::string> legend;
    std::vector<SAutomapHelpControl> help;
};

// A run of the help line: a control's label, or a binding's name, which stands out from it.
struct SAutomapHelpRun {
    std::string text;
    bool is_name = false;
};

// Blocks flowed into rows: each block's row and left edge, each row centred in the room.
struct SFlowedRows {
    int rows = 0;
    std::vector<int> row;
    std::vector<int> x;
};

// How long a start the names share, cut back to the last space in it, which it leaves out; none
// for fewer than two names. A pad's four stick directions share the stick's name, and a
// keyboard's keys share nothing.
[[nodiscard]] std::size_t getSharedPrefixLength(std::span<const std::string> names);
// The control's label, then the start its names share, or else each name with a space between.
[[nodiscard]] std::vector<SAutomapHelpRun> getHelpRuns(const SAutomapHelpControl &control);
// The blocks, gap apart, onto as few rows as the room takes: a row breaks before a block that
// would overrun it, and a block wider than the room has a row of its own.
[[nodiscard]] SFlowedRows flowRows(std::span<const int> widths, int gap, int room);
// The largest scale, no larger than the HUD's, at which a block's one row fits the room, given its
// width at a scale: the HUD's, or the width's share of it, or 1. When even 1 overruns, the HUD's,
// as small and wrapped reads worse than either.
[[nodiscard]] float getFittingScale(float hud_scale, int room,
                                    const std::function<int(float)> &width_at);
// The heading: the place, the explored share, and the complete label once the map is complete.
[[nodiscard]] std::string getAutomapHeading(std::string_view place, int percent,
                                            std::string_view complete, bool is_complete);

// The automap screen's text laid out on a screen width by height: a band above the map for the
// heading, or the marker key in its place, and one below it for the help line. Each band is as
// tall as its text's rows and the padding round them, and at least the margin; the heading's is
// as tall as the taller of the two, so showing the key doesn't move the map. Without a font both
// are the margin.
class CAutomapOverlay {
public:
    CAutomapOverlay(engine::C2d &two_d, const engine::SAutomapLook &look, const SAutomapText &text,
                    int width, int height);

    [[nodiscard]] int getTopBand() const;
    [[nodiscard]] int getBottomBand() const;
    // The heading, or the key when shown, centred in the top band; the help line's rows centred in
    // the bottom one, which starts at bottom_band_top.
    void draw(std::string_view heading, bool legend_shown, int bottom_band_top) const;

private:
    // A run of the help line, and the control it belongs to.
    struct SRun {
        SAutomapHelpRun run;
        std::size_t control = 0;
    };

    [[nodiscard]] int getTextHeight(float scale) const;
    [[nodiscard]] int getLegendItemWidth(std::size_t item, float scale) const;
    [[nodiscard]] std::vector<int> getLegendWidths(float scale) const;
    [[nodiscard]] std::vector<int> getControlWidths(float scale) const;
    [[nodiscard]] int getSwatchReach(std::size_t item, float scale) const;
    void drawLegend() const;
    void drawHelp(int bottom_band_top) const;

    engine::C2d &two_d_;
    const engine::SAutomapLook &look_;
    const SAutomapText &text_;
    int width_;
    int room_;
    float hud_scale_ = 1.0F;
    int heading_height_ = 0;
    float legend_scale_ = 1.0F;
    SFlowedRows legend_rows_;
    int legend_row_height_ = 0;
    std::vector<SRun> runs_;
    float help_scale_ = 1.0F;
    SFlowedRows help_rows_;
    int help_row_height_ = 0;
    int top_band_;
    int bottom_band_;
};

} // namespace nocturne::core
