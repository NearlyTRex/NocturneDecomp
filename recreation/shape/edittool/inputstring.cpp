#include "shape/edittool/inputstring.h"

#include "common/text/ascii.h"
#include "engine/2d/2d.h"
#include "engine/3d/3d.h"
#include "engine/font/bitfont.h"
#include "engine/gameclock.h"
#include "engine/keys/inputcodetype.h"
#include "engine/keys/keys.h"
#include "engine/package/gamecontent.h"
#include "engine/rawinput.h"
#include "shape/edittool/editortools.h"

#include <algorithm>
#include <cstddef>
#include <string>
#include <string_view>

namespace nocturne::shape {
namespace {

using engine::EInputCodeType;

// The most a field holds, its terminator's place included.
constexpr int kMaxLength = 299;
constexpr int kOpaqueAlpha = 0xffff;
// The cursor shows while this bit of the clock is set.
constexpr int kCursorBlinkBit = 0x40000;
constexpr char kMaskCharacter = '*';

std::size_t at(int index) {
    return static_cast<std::size_t>(index);
}

bool take(engine::CKeys &keys, EInputCodeType code) {
    return keys.getAndClearKeyState(code) != 0;
}

} // namespace

// The original's unsigned test held a negative length to 299 as well.
// nocedit 0x0049d3d0
// bw1 0x00492ec0
// bw2 0x0047a9d0
// bw3 0x0047ba60
void CInputString::init(std::string_view text, int max_length, bool masked) {
    max_length_ = (max_length < 0 || max_length > kMaxLength) ? kMaxLength : max_length;
    text_ = text.substr(0, at(max_length_));
    selection_start_ = 0;
    cursor_position_ = getLength();
    masked_ = masked;
}

const std::string &CInputString::getText() const {
    return text_;
}

void CInputString::setText(std::string_view text) {
    text_ = text;
    cursor_position_ = getLength();
    setSelectionToCursor();
}

void CInputString::uppercase() {
    text_ = common::toUpperAscii(text_);
}

// nocedit 0x0049d460
// bw1 0x00492f50
// bw2 0x0047aa60
// bw3 0x0047baf0
void CInputString::setSelectionToCursor() {
    selection_start_ = cursor_position_;
}

// nocedit 0x0049d480
// bw1 0x00492f70
// bw2 0x0047aa80
// bw3 0x0047bb10
void CInputString::insertChar(char character, bool advance_cursor) {
    const int last = max_length_ - 1;
    if (cursor_position_ >= last) {
        return;
    }
    const bool full = getLength() >= last;
    text_.insert(at(cursor_position_), 1, character);
    if (full) {
        text_.pop_back();
    }
    if (advance_cursor) {
        ++cursor_position_;
    }
}

// nocedit 0x0049d510
// bw1 0x00493000
// bw2 0x0047ab10
// bw3 0x0047bba0
void CInputString::deleteRange(int start, int end) {
    start = std::max(start, 0);
    end = std::min(end, getLength());
    if (start >= end) {
        return;
    }
    text_.erase(at(start), at(end - start));
    cursor_position_ = std::min(cursor_position_, getLength());
}

// nocedit 0x0049d580
// bw1 0x00493070
// bw2 0x0047ab80
// bw3 0x0047bc10
void CInputString::deleteSelection() {
    if (selection_start_ < cursor_position_) {
        deleteRange(selection_start_, cursor_position_);
        cursor_position_ = selection_start_;
    } else if (selection_start_ > cursor_position_) {
        deleteRange(cursor_position_, selection_start_);
        selection_start_ = cursor_position_;
    }
}

// nocedit 0x0049d5d0
// bw1 0x004930c0
// bw2 0x0047abd0
// bw3 0x0047bc60
void CInputString::backspace() {
    if (cursor_position_ > 0) {
        --cursor_position_;
        deleteRange(cursor_position_, cursor_position_ + 1);
    }
    setSelectionToCursor();
}

// nocedit 0x0049d610
// bw1 0x00493100
// bw2 0x0047ac10
// bw3 0x0047bca0
void CInputString::copySelectionToClipboard(CEditorTools &tools) const {
    if (selection_start_ == cursor_position_) {
        return;
    }
    const int start = std::min(selection_start_, cursor_position_);
    const int end = std::max(selection_start_, cursor_position_);
    tools.setClipboardText(std::string_view(text_).substr(at(start), at(end - start)));
}

// The original turned a tab into a space, but a tab isn't printable, so none ever got that far.
// nocedit 0x0049d660
// bw1 0x00493150
// bw2 0x0047ac60
// bw3 0x0047bcf0
void CInputString::pasteFromClipboard(CEditorTools &tools) {
    for (const char character : tools.getClipboardText()) {
        if (common::isAsciiPrint(character)) {
            insertChar(character, true);
        }
    }
    setSelectionToCursor();
}

// nocedit 0x0049d6c0
// bw1 0x004931b0
// bw2 0x0047acc0
// bw3 0x0047bd50
void CInputString::handleKeyboardInput(engine::CKeys &keys, engine::IRawInput &raw_input,
                                       CEditorTools &tools) {
    const bool moved = moveCursor(keys);
    if (keys.getKeyState(EInputCodeType::DIK_LCONTROL) != 0) {
        handleControlKeys(keys, tools);
        raw_input.clearKeypresses();
    } else if (keys.getKeyState(EInputCodeType::DIK_LSHIFT) != 0) {
        if (take(keys, EInputCodeType::DIK_NUMPAD0)) {
            deleteSelection();
            pasteFromClipboard(tools);
        }
        if (take(keys, EInputCodeType::DIK_DECIMAL)) {
            copySelectionToClipboard(tools);
            deleteSelection();
        }
    } else {
        if (moved) {
            setSelectionToCursor();
        }
        if (take(keys, EInputCodeType::DIK_DECIMAL)) {
            if (cursor_position_ != selection_start_) {
                deleteSelection();
            } else {
                deleteRange(cursor_position_, cursor_position_ + 1);
            }
        }
    }
}

bool CInputString::moveCursor(engine::CKeys &keys) {
    bool moved = false;
    if (take(keys, EInputCodeType::DIK_NUMPAD4)) {
        moved = true;
        cursor_position_ = std::max(cursor_position_ - 1, 0);
    }
    if (take(keys, EInputCodeType::DIK_NUMPAD6)) {
        moved = true;
        cursor_position_ = std::min(cursor_position_ + 1, getLength());
    }
    if (take(keys, EInputCodeType::DIK_NUMPAD7)) {
        moved = true;
        cursor_position_ = 0;
    }
    if (take(keys, EInputCodeType::DIK_NUMPAD1)) {
        moved = true;
        cursor_position_ = getLength();
    }
    return moved;
}

void CInputString::handleControlKeys(engine::CKeys &keys, CEditorTools &tools) {
    if (take(keys, EInputCodeType::DIK_X)) {
        copySelectionToClipboard(tools);
        deleteSelection();
    }
    if (take(keys, EInputCodeType::DIK_NUMPAD0)) {
        copySelectionToClipboard(tools);
    }
    if (take(keys, EInputCodeType::DIK_C)) {
        copySelectionToClipboard(tools);
    }
    if (take(keys, EInputCodeType::DIK_V)) {
        deleteSelection();
        pasteFromClipboard(tools);
    }
    if (take(keys, EInputCodeType::DIK_DECIMAL)) {
        deleteSelection();
    }
}

// The original's stars went through a buffer of 1024, too big a field being fatal, which no field
// of 299 can be. The width is at the caller's scale, the HUD scale (the decomp's
// NOCTURNE_AUTHENTIC_HUD_SCALE).
// nocedit 0x0049d8f0
// bw1 0x004933e0
// bw2 0x0047aef0
// bw3 0x0047bf80
int CInputString::calcX(int index, const engine::CBitFont &font, int scale) const {
    if (index < 0) {
        return 0;
    }
    return font.getTextWidth(shown(std::min(index, getLength())), scale);
}

// The text is drawn at the owners' scale, the HUD scale (the decomp's
// NOCTURNE_AUTHENTIC_HUD_SCALE).
// nocedit 0x0049d9b0
// bw1 0x004934b0
// bw2 0x0047afb0
// bw3 0x0047c050
void CInputString::draw(const SInputStringDraw &owners, int x_pos, int y_pos) const {
    const int bottom = y_pos + owners.line_height;
    if (selection_start_ != cursor_position_) {
        const int from = x_pos + calcX(selection_start_, owners.font, owners.scale);
        const int to = x_pos + calcX(cursor_position_, owners.font, owners.scale);
        owners.two_d.fillRectColor(std::min(from, to), y_pos, std::max(from, to), bottom,
                                   owners.look.field_selection_colour);
    }
    owners.three_d.setRenderAlpha(kOpaqueAlpha);
    owners.font.drawText(shown(getLength()), x_pos, y_pos, owners.look.field_text_colour,
                         engine::CBitFont::kNoShadow, owners.scale);
    if ((owners.game_clock.getTime() & kCursorBlinkBit) != 0) {
        owners.two_d.setActiveRenderColor(owners.look.field_cursor_colour);
        const int x = x_pos + calcX(cursor_position_, owners.font, owners.scale);
        owners.two_d.drawLine(x, y_pos, x, bottom);
    }
}

std::string CInputString::shown(int count) const {
    return masked_ ? std::string(at(count), kMaskCharacter) : text_.substr(0, at(count));
}

int CInputString::getLength() const {
    return static_cast<int>(text_.size());
}

} // namespace nocturne::shape
