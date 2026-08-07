#pragma once

#define ENABLE_BITMASK_OPERATORS(Enum) \
    inline constexpr Enum operator|(Enum a, Enum b) noexcept { \
        using U = std::underlying_type_t<Enum>; \
        return static_cast<Enum>(static_cast<U>(a) | static_cast<U>(b)); \
    } \
    inline constexpr Enum operator&(Enum a, Enum b) noexcept { \
        using U = std::underlying_type_t<Enum>; \
        return static_cast<Enum>(static_cast<U>(a) & static_cast<U>(b)); \
    } \
    inline constexpr Enum operator~(Enum a) noexcept { \
        using U = std::underlying_type_t<Enum>; \
        return static_cast<Enum>(~static_cast<U>(a)); \
    } \
    inline constexpr Enum& operator|=(Enum& a, Enum b) noexcept { \
        return a = a | b; \
    } \
    inline constexpr Enum& operator&=(Enum& a, Enum b) noexcept { \
        return a = a & b; \
    } \
    inline constexpr bool HasFlag(Enum mask, Enum flag) noexcept { \
        using U = std::underlying_type_t<Enum>; \
        return (static_cast<U>(mask) & static_cast<U>(flag)) != 0; \
    }