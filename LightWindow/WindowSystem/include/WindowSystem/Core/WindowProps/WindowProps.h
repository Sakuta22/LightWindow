#pragma once
#include <string>
#include "Enums/WindowPropsEnums.h"
#include "PlatformSpecProps.h"

#undef ENABLE_BITMASK_OPERATORS

namespace WindowSystem {

struct WindowProps {
	std::string  Title	= "App";
	std::int32_t Width	= 500;
	std::int32_t Height	= 500;

	WindowStyle  Style	= WindowStyle::Default;
	WindowMode   Mode	= WindowMode::Windowed;

	PlatformSpecProps* PlatformSpecProps = nullptr;
};

} // ::WindowSystem