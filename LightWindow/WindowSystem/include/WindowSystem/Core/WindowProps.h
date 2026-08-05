#pragma once
#include <Windows.h>
#include <string>
#include "WindowPropsEnums.h"

namespace WindowSystem {

struct WindowProps {
	std::string  Title	= "App";
	std::int32_t Width	= 500;
	std::int32_t Height	= 500;

	WindowStyle  Style	= WindowStyle::Default;

	WindowMode   Mode	= WindowMode::Windowed;
};

} // ::WindowSystem