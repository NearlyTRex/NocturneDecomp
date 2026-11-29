#pragma once

#include <string>
#include <string_view>

namespace nocturne::common {

// 'A'..'Z' to lower case; every other byte, Windows-1252 letters included, as it is.
[[nodiscard]] char foldAscii(char c);
// 'a'..'z' to upper case, as the CRT's toupper; every other byte as it is.
[[nodiscard]] char upperAscii(char c);
[[nodiscard]] std::string toUpperAscii(std::string_view text);
// 'A'..'Z', 'a'..'z' and '0'..'9', as the CRT's isalnum; Windows-1252 letters are not.
[[nodiscard]] bool isAsciiAlnum(char c);
// ' ' to '~', as the CRT's isprint; tabs and Windows-1252 letters are not.
[[nodiscard]] bool isAsciiPrint(char c);
[[nodiscard]] bool equalsIgnoringAsciiCase(std::string_view a, std::string_view b);
// _strnicmp(text, prefix, strlen(prefix)) == 0.
[[nodiscard]] bool startsWithIgnoringAsciiCase(std::string_view text, std::string_view prefix);
// _stricmp's order: negative, zero or positive, comparing folded bytes as unsigned.
[[nodiscard]] int compareIgnoringAsciiCase(std::string_view a, std::string_view b);

} // namespace nocturne::common
