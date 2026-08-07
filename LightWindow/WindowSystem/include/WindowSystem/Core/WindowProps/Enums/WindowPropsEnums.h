#pragma once
#include <type_traits>
#include <cstdint>
#include "BitmaskEnum.h"

namespace WindowSystem {

enum class WindowStyle : std::uint32_t {
	None = 0,

	TitleBar		= 1 << 0,
	Resizable		= 1 << 1,
	MinimizeButton	= 1 << 2,
	MaximizeButton	= 1 << 3,
	CloseButton		= 1 << 4,
	Border			= 1 << 5,

	AlwaysOnTop		= 1 << 6,
	Transparent		= 1 << 7,
	TaskbarIcon		= 1 << 8,
	Focused			= 1 << 9,
	Popup			= 1 << 10,

	Borderless		= None,
	Unframed		= Border,
	FixedSize		= TitleBar | CloseButton | MinimizeButton | Border | TaskbarIcon,
	Standard		= TitleBar | Resizable | MinimizeButton | MaximizeButton | CloseButton | Border | TaskbarIcon,
	Default			= Standard
};
ENABLE_BITMASK_OPERATORS(WindowStyle);
	
//enum class WindowStyle : std::uint32_t {
//	Standard = WS_OVERLAPPEDWINDOW,
//	Default = Standard,
//	FixedSize = WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
//	Minimalist = WS_CAPTION | WS_SYSMENU,
//	Unframed = WS_POPUP | WS_BORDER,
//	Borderless = WS_POPUP
//};

enum class WindowMode : std::uint8_t {
	Windowed = 0,
	BorderlessFullscreen = 1,
	ExclusiveFullscreen = 2
};

} // ::WindowSystem