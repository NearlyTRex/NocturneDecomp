#include "common/text/ascii.h"
#include "engine/2d/2d.h"
#include "engine/3d/3d.h"
#include "engine/font/bitfont.h"
#include "engine/keys/keys.h"
#include "engine/package/gamecontent.h"
#include "engine/rawinput.h"
#include "engine/screendevice.h"
#include "shape/edittool/editortools.h"
#include "shape/edittool/inputstring.h"
#include "support/newmsg/newmsg.h"

#include <format>
#include <string>
#include <string_view>

namespace nocturne::shape {
namespace {

// The field's length, its terminator's place included, and the window's least size, in widest
// characters across and lines down.
constexpr int kFilenameLength = 20;
constexpr int kWindowChars = 30;
constexpr int kWindowLines = 2;
// The scancode bits kept while it is open, which fold the arrows and the keys above them onto
// the numpad's.
constexpr int kDialogKeyMask = 0x7f;
constexpr int kOpaqueAlpha = 0xffff;
constexpr int kEscapeKey = 0x1b;
constexpr int kEnterKey = '\r';
constexpr int kBackspaceKey = '\b';

// Printable, and neither a space nor a path's separator.
bool isFilenameCharacter(int key) {
    const auto character = static_cast<char>(key);
    return common::isAsciiPrint(character) && character != ' ' && character != '\\' &&
           character != ':';
}

} // namespace

// The original's waited on a closed window, which here cancels as Escape does. Its window, label
// and field are measured and drawn at the HUD scale (the decomp's NOCTURNE_AUTHENTIC_HUD_SCALE).
// deferred: the system's own keyboard brought up while it is open, where the platform doesn't
//   type by itself (the decomp's NOCTURNE_AUTHENTIC_TEXT_PROMPTS), with a platform switch for
//   text input
// nocedit 0x0049fb70
// bw1 0x004958d0
// bw2 0x0047d270
// bw3 0x0047e470
bool CEditorTools::showFilenameInputDialog(const support::CNewMsg &messages,
                                           std::string_view dialog_title,
                                           std::string_view directory_path,
                                           std::string_view file_extension,
                                           std::string &output_filename, bool keep_current) {
    static_cast<void>(requireEditorFont());
    initEditorFontMetrics();
    createCenteredModal(editor_font_max_char_width_ * kWindowChars,
                        editor_font_line_height_ * kWindowLines, dialog_title, 0);
    CInputString input;
    input.init(keep_current ? std::string_view(output_filename) : std::string_view(),
               kFilenameLength, false);
    const int saved_mask = raw_input_.getInputKeyMask();
    raw_input_.setInputKeyMask(kDialogKeyMask);
    EFilenameInput state = EFilenameInput::Open;
    while (true) {
        input.uppercase();
        drawFilenameInput(messages, directory_path, input, state == EFilenameInput::Taken);
        if (state == EFilenameInput::Taken) {
            break;
        }
        state = takeFilenameKeys(input, file_extension);
        if (state == EFilenameInput::Cancelled) {
            output_filename.clear();
            restoreWindowAndCleanup();
            two_d_.clearInputAndWait();
            screen_.swapBuffers();
            raw_input_.setInputKeyMask(saved_mask);
            return false;
        }
        input.handleKeyboardInput(keys_, raw_input_, *this);
    }
    output_filename = input.getText();
    restoreWindowAndCleanup();
    raw_input_.setInputKeyMask(saved_mask);
    return true;
}

// Every waiting character is taken, even past Enter.
CEditorTools::EFilenameInput CEditorTools::takeFilenameKeys(CInputString &input,
                                                            std::string_view file_extension) {
    EFilenameInput state = EFilenameInput::Open;
    while (raw_input_.wasKeyPressed() != 0) {
        const int key = keys_.getInputKey();
        if (key == kEscapeKey) {
            return EFilenameInput::Cancelled;
        }
        if (key == kEnterKey && !input.getText().empty()) {
            if (!input.getText().contains('.')) {
                const std::string_view dot = file_extension.starts_with('.') ? "" : ".";
                input.setText(std::format("{}{}{}", input.getText(), dot, file_extension));
            }
            two_d_.clearInputAndWait();
            state = EFilenameInput::Taken;
        }
        if (key == kBackspaceKey) {
            input.backspace();
        } else if (isFilenameCharacter(key)) {
            input.deleteSelection();
            input.insertChar(static_cast<char>(key), true);
            input.setSelectionToCursor();
        }
    }
    return raw_input_.getInputDisabled() ? EFilenameInput::Cancelled : state;
}

void CEditorTools::drawFilenameInput(const support::CNewMsg &messages,
                                     std::string_view directory_path, const CInputString &input,
                                     bool taken) {
    paintCurrentWindow();
    engine::CBitFont &font = *editor_font_;
    const int scale = getScale();
    const engine::SDialogLook &look = getDialogLook();
    const engine::SClipRect clip = two_d_.getClipRect();
    if (!directory_path.empty()) {
        three_d_.setRenderAlpha(kOpaqueAlpha);
        font.drawText(
            std::format("{}{}", messages.getLocalizedString("Directory: "), directory_path),
            clip.left, clip.top, look.field_label_colour, engine::CBitFont::kNoShadow, scale);
    }
    three_d_.setRenderAlpha(kOpaqueAlpha);
    const int y = clip.top + editor_font_line_height_;
    const std::string_view label = messages.getLocalizedString("Filename: ");
    font.drawText(label, clip.left, y,
                  taken ? look.field_taken_label_colour : look.field_label_colour,
                  engine::CBitFont::kNoShadow, scale);
    input.draw({.two_d = two_d_,
                .three_d = three_d_,
                .font = font,
                .scale = scale,
                .line_height = editor_font_line_height_,
                .game_clock = game_clock_,
                .look = look},
               clip.left + font.getTextWidth(label, scale), y);
    screen_.swapBuffers();
}

} // namespace nocturne::shape
