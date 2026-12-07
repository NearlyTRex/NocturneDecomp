#pragma once

#include <compare>
#include <cstdint>

namespace nocturne::common {

// A value as the x87 holds it at its default precision: each result is the exact one rounded to a
// 64-bit mantissa, ties to even. For a step whose constant a double can't hold exactly, where
// working in double rounds differently. Its exponent is unbounded, which no float or double sum
// can tell apart from the x87's. A NaN keeps its sign but not its payload.
class CExtendedFloat {
public:
    // Exact.
    explicit CExtendedFloat(double value);

    [[nodiscard]] CExtendedFloat operator*(const CExtendedFloat &other) const;
    [[nodiscard]] CExtendedFloat operator+(const CExtendedFloat &other) const;
    // A NaN operand comes out as it went in, its sign included.
    [[nodiscard]] CExtendedFloat operator-(const CExtendedFloat &other) const;
    [[nodiscard]] CExtendedFloat operator/(const CExtendedFloat &other) const;
    // As FSQRT gives it: a NaN comes out as it went in, a zero keeps its sign, and anything else
    // below zero gives the indefinite.
    [[nodiscard]] CExtendedFloat sqrt() const;
    // Unordered when either is a NaN; zeros of either sign are equal.
    [[nodiscard]] std::partial_ordering operator<=>(const CExtendedFloat &other) const;
    [[nodiscard]] bool operator==(const CExtendedFloat &other) const;
    // To the nearest float, ties to even, as FST stores it.
    [[nodiscard]] float toFloat() const;
    // To the nearest double, ties to even, as FST stores it.
    [[nodiscard]] double toDouble() const;
    // Chopped toward zero, as the CRT round and FISTP leave it, and the x87's integer indefinite
    // when no int holds it.
    [[nodiscard]] std::int32_t truncateToInt() const;

private:
    enum class EKind : std::uint8_t { Finite, Infinite, NaN };

    CExtendedFloat(EKind kind, bool negative, std::uint64_t mantissa, int scale);
    [[nodiscard]] static CExtendedFloat indefinite();
    // The NaN an operation on one returns: of two, the positive, as the x87 picks between NaNs of
    // equal payload; else whichever is one.
    [[nodiscard]] const CExtendedFloat *findNaN(const CExtendedFloat &other) const;
    // The exact value hi * 2^(scale + 64) + lo * 2^scale, rounded.
    [[nodiscard]] static CExtendedFloat round(bool negative, std::uint64_t hi, std::uint64_t lo,
                                              int scale);
    [[nodiscard]] bool isZero() const;
    [[nodiscard]] std::strong_ordering compareMagnitude(const CExtendedFloat &other) const;
    [[nodiscard]] CExtendedFloat addFinite(const CExtendedFloat &other) const;

    EKind kind_ = EKind::Finite;
    bool negative_ = false;
    // mantissa_ * 2^scale_, the mantissa's top bit set unless the value is zero.
    std::uint64_t mantissa_ = 0;
    int scale_ = 0;
};

} // namespace nocturne::common
