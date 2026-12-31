// =============================================================================
// OS FONT SCALE — the OS fonts made again at the text's scale
// =============================================================================
//
// Which fonts are made, at what height, and when they are made again; and the
// text routines drawing and measuring through them.

#include "core/os_font_scale.h"
#include "core/ui_scale.h"
#include "nocturne.h"
#include "nocturne_test.h"
#include "screen_sprites_support.h"
#include "ui_support.h"

#include <memory>
#include <string>
#include <vector>

namespace {

using ui_support::stand;
screen_sprites_support::Stand &screens = screen_sprites_support::stand;

// A bit font drawing through `os_font`, its lines 10 and 2 apart.
std::unique_ptr<CBitFont> os_font_user(CWinFont *os_font) {
    std::unique_ptr<CBitFont> font(new CBitFont());
    font->win_font_enabled = 1;
    font->win_font_helper = os_font;
    font->current_line_height = 10;
    font->line_spacing = 2;
    return font;
}

} // namespace

// Only one of the four initFonts makes, asked for at a scale other than 1, is
// made again; at its height and offsets times the scale, once for each scale
// and OS font it is asked for.
NOCTURNE_TEST(an_os_font_is_made_again_at_the_scale) {
    stand.reset();
    CWinFont medium = {};
    CWinFont theme = {};
    CWinFont other = {};
    g_MediumWinFont = &medium;
    g_ThemeWinFont = &theme;
    std::unique_ptr<CBitFont> font = os_font_user(&theme);
    CHECK(nocturne_os_font_scaled(nullptr, 2.0f) == nullptr);
    font->win_font_enabled = 0;
    CHECK(nocturne_os_font_scaled(font.get(), 2.0f) == nullptr);
    font->win_font_enabled = 1;
    font->win_font_helper = nullptr;
    CHECK(nocturne_os_font_scaled(font.get(), 2.0f) == nullptr);
    font->win_font_helper = &theme;
    CHECK(nocturne_os_font_scaled(font.get(), 1.0005f) == nullptr);
    font->win_font_helper = &other;
    CHECK(nocturne_os_font_scaled(font.get(), 2.0f) == nullptr);
    CHECK_EQ(stand.os_fonts.size(), (size_t)0);

    font->win_font_helper = &theme;
    CWinFont *made = nocturne_os_font_scaled(font.get(), 2.0f);
    CHECK(made != nullptr);
    CHECK(nocturne_os_font_scaled(font.get(), 2.0f) == made);
    CHECK_EQ(stand.os_fonts.size(), (size_t)1);
    CHECK_EQ(stand.os_fonts[0], std::string("36 0 0"));

    CHECK(nocturne_os_font_scaled(font.get(), 1.5f) == made);
    CHECK_EQ(stand.os_fonts.back(), std::string("27 0 0"));
    CHECK_EQ(stand.os_fonts_freed, 1);

    // initFonts again: another theme font, and the scaled one made from it.
    g_ThemeWinFont = &other;
    font->win_font_helper = &other;
    nocturne_os_font_scaled(font.get(), 1.5f);
    CHECK_EQ(stand.os_fonts.size(), (size_t)3);
    CHECK_EQ(stand.os_fonts_freed, 2);

    font->win_font_helper = &medium;
    nocturne_os_font_scaled(font.get(), 2.25f);
    CHECK_EQ(stand.os_fonts.back(), std::string("32 5 5"));
    g_MediumWinFont = nullptr;
    g_ThemeWinFont = nullptr;
}

// Text drawn at a scale goes through the font made at it a line at a time,
// the lines the bit font's apart at that scale, and is measured through it;
// the bit font's own OS font is put back after. At 1 it is drawn whole
// through its own.
NOCTURNE_TEST(text_is_drawn_and_measured_through_the_scaled_font) {
    ui_support::screen(64, 64, 32);
    stand.reset();
    CWinFont medium = {};
    medium.cached_string_height = 14;
    g_MediumWinFont = &medium;
    std::unique_ptr<CBitFont> font = os_font_user(&medium);
    char text[] = "ab\ncd";

    nocturne_ui_draw_text_f(font.get(), text, 10, 20, 7, 0, 2.0f);
    CHECK_EQ(stand.os_drawn.size(), (size_t)2);
    CHECK_EQ(stand.os_drawn[0], std::string("ab 10 20 28"));
    CHECK_EQ(stand.os_drawn[1], std::string("cd 10 44 28"));
    CHECK(font->win_font_helper == &medium);
    CHECK_EQ(std::string(text), std::string("ab\ncd"));
    char abc[] = "abc";
    CHECK_EQ(nocturne_ui_text_width_f(font.get(), abc, 2.0f), 84);
    CHECK_EQ(nocturne_ui_char_height_f(font.get(), 'X', 2.0f), 20);

    stand.os_drawn.clear();
    nocturne_ui_draw_text_f(font.get(), text, 10, 20, 7, 0, 1.0f);
    CHECK_EQ(stand.os_drawn.size(), (size_t)1);
    CHECK_EQ(stand.os_drawn[0], std::string("ab\ncd 10 20 14"));
    CHECK_EQ(nocturne_ui_char_height_f(font.get(), 'X', 1.0f), 10);

    // The whole-number routines, at 2 and unscaled.
    char ab[] = "ab";
    stand.os_drawn.clear();
    nocturne_ui_draw_text(font.get(), ab, 0, 0, 7, 0, 2);
    CHECK_EQ(stand.os_drawn[0], std::string("ab 0 0 28"));
    CHECK_EQ(nocturne_ui_text_width(font.get(), abc, 2), 84);
    CHECK_EQ(nocturne_ui_text_width(font.get(), abc, 1), 42);
    CHECK_EQ(nocturne_ui_text_height(font.get(), abc, 2), 20);
    CHECK_EQ(nocturne_ui_text_height(font.get(), abc, 1), 10);
    CHECK_EQ(nocturne_ui_char_height(font.get(), 'X', 2), 20);

    // Wrapped, it is measured as drawn, so the box is not shrunk to the scale.
    char lines[4][32];
    int pitch = 0;
    nocturne_ui_wrap_to_width_f(font.get(), text, &lines[0][0], 4, 32, 99, 2.0f, &pitch);
    CHECK_EQ(stand.wrap_width, 99);
    CHECK_EQ(pitch, 20);
    CHECK(font->win_font_helper == &medium);
    g_MediumWinFont = nullptr;
}

// Where the renderer has the frame each line is drawn once, below the screen,
// into its font's bitmap, and stamped from there at the font's offset. The
// magenta round the letters is clear. Its lines are as far apart as before.
NOCTURNE_TEST(a_line_is_stamped_where_the_renderer_has_the_frame) {
    ui_support::screen(64, 64, 32);
    stand.reset();
    screens.reset();
    screens.on_target = 1;
    CWinFont medium = {};
    medium.cached_string_height = 14;
    medium.y_offset1 = 3;
    g_MediumWinFont = &medium;
    std::unique_ptr<CBitFont> font = os_font_user(&medium);
    char text[] = "ab\ncde";

    CHECK_EQ(nocturne_ui_draw_text_f(font.get(), text, 10, 20, 7, 0, 2.0f), 3 * 28);
    CHECK(stand.os_bitmaps == (std::vector<std::string>{"ab 0 64", "cde 0 64"}));
    CHECK(stand.os_drawn.empty());
    CHECK_EQ(screens.stamps.size(), (size_t)2);
    CHECK_EQ(screens.stamps[0].x, 10);
    CHECK_EQ(screens.stamps[0].y, 20 + 4); // the offset initFonts gives it, 2, doubled
    CHECK_EQ(screens.stamps[1].y, 44 + 4);
    CHECK(screens.stamps[0].pixels == (std::vector<unsigned>{0, 0xff123456u}));
    CHECK_EQ(screens.stamps[0].colour, 0xffffffffu);

    // Again, from what is kept; in another colour, or at its own size, drawn.
    nocturne_ui_draw_text_f(font.get(), text, 10, 20, 7, 0, 2.0f);
    CHECK_EQ(stand.os_bitmaps.size(), (size_t)2);
    nocturne_ui_draw_text_f(font.get(), text, 10, 20, 8, 0, 2.0f);
    CHECK_EQ(stand.os_bitmaps.size(), (size_t)4);
    nocturne_ui_draw_text_f(font.get(), text, 10, 20, 7, 0, 1.0f);
    CHECK_EQ(stand.os_bitmaps.size(), (size_t)6);
    CHECK_EQ(screens.stamps.back().y, 20 + 12 + 3);
    g_MediumWinFont = nullptr;
}

// A line of nothing stamps nothing; one the renderer cannot hold is the
// engine's to draw.
NOCTURNE_TEST(a_line_there_is_no_stamping_is_drawn) {
    ui_support::screen(64, 64, 32);
    stand.reset();
    screens.reset();
    screens.on_target = 1;
    CWinFont medium = {};
    medium.cached_string_height = 14;
    std::unique_ptr<CBitFont> font = os_font_user(&medium);
    char text[] = "ab";
    stand.os_bitmap_width = 0;
    nocturne_ui_draw_text_f(font.get(), text, 10, 20, 7, 0, 1.0f);
    CHECK_EQ(stand.os_bitmaps.size(), (size_t)1);
    medium.cached_string_height = 0;
    stand.os_bitmap_width = 2;
    nocturne_ui_draw_text_f(font.get(), text, 10, 20, 7, 0, 1.0f);
    CHECK(screens.stamps.empty());
    CHECK(stand.os_drawn.empty());

    medium.cached_string_height = 14;
    screens.holds_images = 0;
    nocturne_ui_draw_text_f(font.get(), text, 10, 20, 7, 0, 1.0f);
    CHECK_EQ(screens.settles, 1);
    CHECK(stand.os_drawn == std::vector<std::string>{"ab 10 20 14"});
    screens.reset();
}

NOCTURNE_TEST_MAIN()
