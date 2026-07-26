#pragma once
#include <Windows.h>
#include <cstdint>

namespace WindowSystem {

enum class WindowStyle : uint32_t {
	Standard = WS_OVERLAPPEDWINDOW,
	Default = Standard,
	FixedSize = WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
	Minimalist = WS_CAPTION | WS_SYSMENU,
	Unframed = WS_POPUP | WS_BORDER,
	Borderless = WS_POPUP
};

} // ::WindowSystem