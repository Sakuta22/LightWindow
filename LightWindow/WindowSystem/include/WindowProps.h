#pragma once
#include <Windows.h>
#include <string>
#include <cstdint>
#include "WindowPropsEnum.h"

namespace ws {

	struct WindowProps {
		std::string Title  = "App";
		int32_t     Width  = 500;
		int32_t     Height = 500;
		WindowStyle Style  = WindowStyle::Default;

		WindowProps& operator=(const WindowProps& other) {
			if (this == &other) {
				return *this;
			}

			this->Title  = other.Title;
			this->Width  = other.Width;
			this->Height = other.Height;
			this->Style  = other.Style;

			return *this;
		}
	};

} // namespace ws