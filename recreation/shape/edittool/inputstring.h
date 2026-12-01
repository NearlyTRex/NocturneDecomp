#pragma once

#include "engine/fwd.h"
#include "shape/fwd.h"

#include <string>
#include <string_view>

namespace nocturne::shape {

// What a field is drawn with: the 2D and 3D state, the editor font at its scale and the height of
// its line, the clock its cursor blinks by, and the dialogs' look.
struct SInputStringDraw {
    engine::C2d &two_d;
    engine::C3d &three_d;
    engine::CBitFont &font;
    int scale;
    int line_height;
    engine::IGameClock &game_clock;
    const engine::SDialogLook &look;
};

// A line of typed text: fewer characters than its length, a cursor, and a selection from where it
// started to the cursor. Masked, it shows as stars.
class CInputString {
public:
    // The start of the text that fits, the cursor at its end with nothing selected; the length is
    // held to 299.
    void init(std::string_view text, int max_length, bool masked);
    [[nodiscard]] const std::string &getText() const;
    // The text, past the length if it must be, the cursor at its end with nothing selected.
    void setText(std::string_view text);
    // 'a' to 'z' as capitals.
    void uppercase();
    // Nothing selected.
    void setSelectionToCursor();
    // At the cursor, which advance_cursor moves past it. Full, the last character falls off; at the
    // last place, nothing goes in.
    void insertChar(char character, bool advance_cursor);
    // From start up to end, held inside the text; the cursor stays within it.
    void deleteRange(int start, int end);
    void deleteSelection();
    // The character before the cursor, and nothing selected.
    void backspace();
    void copySelectionToClipboard(CEditorTools &tools) const;
    // The clipboard's printable characters at the cursor, and nothing selected.
    void pasteFromClipboard(CEditorTools &tools);
    // The numpad's keys, which the arrows, Home, End, Insert and Delete fold to, move the cursor,
    // a move with Shift or Ctrl held keeping the selection's start. Alone, Delete takes the
    // selection or else the character at the cursor; with Shift, Insert pastes and Delete cuts;
    // with Ctrl, X cuts, Insert and C copy, V pastes and Delete deletes, and the characters typed
    // are dropped.
    void handleKeyboardInput(engine::CKeys &keys, engine::IRawInput &raw_input,
                             CEditorTools &tools);
    // How far in the character at index is drawn, held inside the text.
    [[nodiscard]] int calcX(int index, const engine::CBitFont &font, int scale) const;
    // The selection's fill, the text, and every other blink of its clock the cursor.
    void draw(const SInputStringDraw &owners, int x_pos, int y_pos) const;

private:
    // The numpad's moves; true when one was pressed.
    [[nodiscard]] bool moveCursor(engine::CKeys &keys);
    void handleControlKeys(engine::CKeys &keys, CEditorTools &tools);
    // What's drawn of the text up to count characters.
    [[nodiscard]] std::string shown(int count) const;
    [[nodiscard]] int getLength() const;

    std::string text_;
    int max_length_ = 0;
    int cursor_position_ = 0;
    int selection_start_ = 0;
    bool masked_ = false;
};

} // namespace nocturne::shape
