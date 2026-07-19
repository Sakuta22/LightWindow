#pragma once
#include <Windows.h>
#include <string>
#include <cstdint>

namespace ws {

	enum class WindowStyle : uint32_t {
		Default = 0,
		Unframed = WS_POPUP | WS_BORDER,
		Minimalist = WS_OVERLAPPED | WS_SYSMENU,
		Standart = WS_OVERLAPPEDWINDOW
	};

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
		}
	};

} // namespace ws