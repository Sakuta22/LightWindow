#pragma once
#include <Windows.h>
#include <cstdint>

namespace WindowSystem {

enum class _WindowStyle : std::uint32_t {
	Default,
	Standard,
	FixedSize,
	Minimalist,
	Unframed,
	Borderless
};

enum class WindowStyle : std::uint32_t {
	Standard = WS_OVERLAPPEDWINDOW,
	Default = Standard,
	FixedSize = WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
	Minimalist = WS_CAPTION | WS_SYSMENU,
	Unframed = WS_POPUP | WS_BORDER,
	Borderless = WS_POPUP
};

enum class WindowMode : std::uint8_t {
	Windowed = 0,
	BorderlessFullscreen = 1,
	ExclusiveFullscreen = 2
};

} // ::WindowSystem