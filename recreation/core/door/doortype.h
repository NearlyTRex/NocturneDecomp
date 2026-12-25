#pragma once

#include <cstdint>

namespace nocturne::core {

// How a door moves as it opens; files save the number.
enum class EDoorType : std::uint8_t {
    kSwing = 0,
    kVertical = 1,
    kSlide = 2,
    kTilt = 3,
};

// Which edge a door hangs from.
enum class EDoorSide : std::uint8_t {
    kLeft = 0,
    kRight = 1,
};

enum class EDoorState : std::uint8_t {
    kClosed = 0,
    kOpening = 1,
    kOpen = 2,
    kClosing = 3,
};

// Which way a swinging door turns as it opens.
enum class EDoorSwing : std::uint8_t {
    kClockwise = 0,
    kCounterClockwise = 1,
};

// How a door asked to open moves for the one opening it: not at all, opened by itself, swung
// toward or away, slid left or right, raised or lowered.
enum class EDoorMove : std::uint8_t {
    kNone = 0,
    kByItself = 1,
    kSwingForward = 2,
    kSwingBack = 3,
    kSlideLeft = 4,
    kSlideRight = 5,
    kRaise = 6,
    kLower = 7,
};

// The sides of a door, along its z axis, it opens from.
enum class EDoorOpenSides : std::uint8_t {
    kNeither = 0,
    kPositiveZ = 1,
    kNegativeZ = 2,
    kBoth = 3,
};

} // namespace nocturne::core
