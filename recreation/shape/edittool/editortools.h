#pragma once

#include "common/fwd.h"
#include "engine/2d/2d.h"
#include "engine/fwd.h"
#include "platform/fwd.h"
#include "shape/fwd.h"
#include "support/fwd.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::shape {

// What the dialogs draw with, wait on, read the mouse and the clocks from, and copy to, and the
// packages' content that gives their look.
struct SEditorToolsOwners {
    engine::C2d &two_d;
    engine::CMatrix &matrix;
    engine::C3d &three_d;
    engine::IScreenDevice &screen;
    engine::CSpecial &special;
    engine::CKeys &keys;
    engine::IRawInput &raw_input;
    engine::IGameClock &game_clock;
    platform::IClock &clock;
    platform::IClipboard &clipboard;
    const engine::SGameContent &content;
};

// The dialog layer: a stack of modal windows drawn over whatever the screen holds, each saving
// the pixels under it and the clip it narrowed, in the editor font. Everything is measured and
// drawn at the HUD scale.
class CEditorTools {
public:
    // Up to five windows open at once.
    static constexpr std::size_t kMaxWindows = 5;
    // A window that doesn't save the screen under it.
    static constexpr std::uint32_t kNoBackup = 1;

    // The mouse pointer's shapes: a cross, an I-beam, and a cross turned on its diagonals.
    enum class EMouseCursorType : std::uint8_t { Cross, IBeam, Diagonal };

    explicit CEditorTools(const SEditorToolsOwners &owners);
    CEditorTools(const CEditorTools &) = delete;
    CEditorTools &operator=(const CEditorTools &) = delete;
    CEditorTools(CEditorTools &&) = delete;
    CEditorTools &operator=(CEditorTools &&) = delete;
    ~CEditorTools();

    // gEdFont: which font the dialogs use, which the application must set.
    void setEditorFont(engine::CBitFont *font);
    [[nodiscard]] engine::CBitFont *getEditorFont() const;

    // A box titled "Message" holding the message, until a key is pressed.
    void showMessage(std::string_view message);
    // A box titled "Warning" holding the message, until a key is pressed.
    void showWarning(std::string_view message);
    // A box titled "Error" holding the message, until a key is pressed.
    void showError(std::string_view message);
    // A cleared screen with the message in its middle, shown at once. The caller formats it.
    void displayCenteredStatusMessage(std::string_view message);
    // A pick list of the files in search_directory matching file_pattern, which may be several
    // with ';' between them, on the file named
    // output_filename when start_on_current is set, which writes the picked file's name there.
    // False when cancelled, or after an error box when nothing matches.
    [[nodiscard]] bool showFileSelectionDialog(const SFileSelectionOwners &owners,
                                               std::string_view dialog_title,
                                               std::string_view search_directory,
                                               std::string_view file_pattern,
                                               std::string &output_filename, bool start_on_current);
    // A pick list titled message, of a yes and a no that Y and N pick; true for the yes.
    [[nodiscard]] static bool showDestructiveActionConfirmDialog(const SPickListOwners &pick_list,
                                                                 const support::CNewMsg &messages,
                                                                 std::string_view message);
    // A window titled dialog_title, under the directory when one is named, taking a filename of
    // up to 19 characters, in capitals, and without a space, '\' or ':'; with keep_current, the
    // one in output_filename is there to edit. Enter takes a name, the extension added when it has
    // no dot, into output_filename. Escape, or the window closing, empties it and answers false.
    [[nodiscard]] bool showFilenameInputDialog(const support::CNewMsg &messages,
                                               std::string_view dialog_title,
                                               std::string_view directory_path,
                                               std::string_view file_extension,
                                               std::string &output_filename, bool keep_current);
    int promptForValidInteger(char *prompt_text, int *result_ptr, int enable_range_check,
                              int min_value, int max_value, int show_current_value);
    int promptForValidFloat(char *prompt_text, float *result_ptr, int enable_range_check,
                            float min_value, float max_value, int show_current_value);
    int showTextInputDialog(char *prompt_text, char *input_buffer, int buffer_size,
                            int dialog_flags);
    int showCheatInputDialog(char *prompt_text, char *input_buffer, int buffer_size,
                             int dialog_flags);
    // A window titled message_text, at least half the screen wide, showing a progress bar from 0%.
    void showCenteredProgressDialog(std::string_view message_text);
    // Redraws the top window's bar when the percentage changes or every four seconds, with the
    // time left once five seconds have passed. Fatal with no window open.
    void updatePercentage(float current_progress, float total_progress);
    // A window at least min_width by min_height, wide enough for its title, in the middle of
    // the screen and no bigger than it.
    void createCenteredModal(int min_width, int min_height, std::string_view text_content,
                             std::uint32_t window_flags);
    // A window around the rectangle, with a margin and room for its title, which leaves the clip
    // on its inside.
    void createModalWindow(int left, int top, int right, int bottom, std::string_view text_content,
                           std::uint32_t window_flags);
    // Puts back the screen under the top window and closes it.
    void restoreWindowAndCleanup();
    // Closes the top window, putting back the clip and projection it narrowed.
    void popWindowState();
    // Draws the top window: its frame, then its title over a rule.
    void paintCurrentWindow();
    // Black, white, green and magenta in turn, each for an eighteenth of a second.
    [[nodiscard]] int getTimeCycledColorByte();
    // The pointer at the mouse in the cycling colour, which it leaves as the line colour, kept
    // inside the clip when use_clipping is set.
    void drawMousePointer(bool use_clipping);
    // The pointer's shape and size; a size below 1 takes the default. The crosses are 11 tall and
    // as wide as looks square on the screen, an I-beam 11 tall and half as wide. The crosses are
    // rounded up to odd both ways, an I-beam only across.
    void setMousePointerType(EMouseCursorType cursor_type, int height, int width);
    // The clipboard's text, or the text last set or read when it holds none.
    [[nodiscard]] std::string getClipboardText();
    void setClipboardText(std::string_view text_data);
    void draw3DAxisLabels(float scale_factor, int text_color);
    void draw3DAxisLabelsAt(float scale_factor, int text_color, common::CVector3f *world_position,
                            common::UOrientationVector *orientation);
    // The heap's use, as its allocator gives it.
    [[nodiscard]] static std::string displayMemoryDiagnostics(platform::IHeap &heap);
    void draw3DProjectedLine(common::CVector3f *world_point, int line_length);

    [[nodiscard]] std::size_t getWindowCount() const;
    // Measures the editor font's widest glyph and line, which the dialogs space by.
    void initEditorFontMetrics();
    // The height of a 'j' at the HUD scale, as last measured.
    [[nodiscard]] int getEditorFontLineHeight() const;
    // The HUD scale everything here is measured and drawn at.
    [[nodiscard]] int getScale() const;
    // The editor font; fatal when the application hasn't set one.
    [[nodiscard]] engine::CBitFont &requireEditorFont();
    // The packages' look for the lists and the dialogs; without one, fatal.
    [[nodiscard]] const engine::SListLook &getListLook() const;
    [[nodiscard]] const engine::SDialogLook &getDialogLook() const;

private:
    struct SWindow {
        engine::SClipRect rect;
        engine::SClipRect saved_clip;
        engine::SProjectionParams saved_projection;
        int saved_viewport_width = 0;
        int saved_viewport_height = 0;
        std::string text_buffer;
        // What was on the screen under the window: held by the hardware renderer, or its bytes, row
        // by row; neither when it saved none.
        bool screen_held = false;
        std::vector<std::byte> screen_backup_buffer;
        // A progress window's last drawn percentage, -1 before the first, and in seconds when it
        // opened and was last drawn.
        int progress_percentage = -1;
        double progress_start_time = 0.0;
        double progress_timestamp = 0.0;
    };

    // Where a filename dialog stands after its keys: still open, a name taken, or cancelled.
    enum class EFilenameInput : std::uint8_t { Open, Taken, Cancelled };

    void showPrompt(std::string_view title, std::string_view message, int text_color);
    // The typed characters waiting, into the field.
    [[nodiscard]] EFilenameInput takeFilenameKeys(CInputString &input,
                                                  std::string_view file_extension);
    // The dialog's lines and field, presented.
    void drawFilenameInput(const support::CNewMsg &messages, std::string_view directory_path,
                           const CInputString &input, bool taken);
    void drawProgress(int percentage, float fraction);
    void drawTimeRemaining(float current_progress, float total_progress, double elapsed);
    void drawCentredLine(std::string_view text, int y, int color);
    [[nodiscard]] double getSeconds() const;
    void plotPointerPixel(int x, int y, bool use_clipping);
    void drawCrossPointer(int x, int y, bool use_clipping);
    void drawIBeamPointer(int x, int y, bool use_clipping);
    void drawDiagonalPointer(int x, int y, bool use_clipping);
    // The pointer's size as the last cursor set it, or the look's before one does.
    [[nodiscard]] int getCursorWidth() const;
    [[nodiscard]] int getCursorHeight() const;
    void pullExternalFrame();

    engine::C2d &two_d_;
    engine::CMatrix &matrix_;
    engine::C3d &three_d_;
    engine::IScreenDevice &screen_;
    engine::CSpecial &special_;
    engine::CKeys &keys_;
    engine::IRawInput &raw_input_;
    engine::IGameClock &game_clock_;
    platform::IClock &clock_;
    platform::IClipboard &clipboard_;
    const engine::SGameContent &content_;
    engine::CBitFont *editor_font_ = nullptr;
    int editor_font_max_char_width_ = 0;
    // The height of a 'j'.
    int editor_font_line_height_ = 0;
    std::array<SWindow, kMaxWindows> window_stack_;
    std::size_t window_stack_count_ = 0;
    EMouseCursorType mouse_cursor_type_ = EMouseCursorType::Cross;
    // Across and down, once a cursor sets them.
    std::optional<std::pair<int, int>> cursor_size_;
    // The text last set on the clipboard or read from it.
    std::string clipboard_backup_;
};

} // namespace nocturne::shape
