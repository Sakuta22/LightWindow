#pragma once
#include <Windows.h>
#include "../../../../include/WindowSystem/Core/WindowProps/Enums/WindowPropsEnums.h"

inline DWORD TranslateCustmoStyleToWin32(WindowSystem::WindowStyle style) {
	using namespace WindowSystem;

	if (style == WindowStyle::None) {
		return WS_POPUP;
	}

	DWORD windowsStyle = 0;

	if (HasFlag(style, WindowStyle::Popup)) {
		windowsStyle |= WS_POPUP;
	}

	if (HasFlag(style, WindowStyle::Border)) {
		windowsStyle |= WS_BORDER;
	}

	if (HasFlag(style, WindowStyle::TitleBar)) {
		windowsStyle |= WS_CAPTION;
	}

	if (HasFlag(style, WindowStyle::Resizable)) {
		windowsStyle |= WS_THICKFRAME;
	}

	if (HasFlag(style, WindowStyle::CloseButton) ||
		HasFlag(style, WindowStyle::MinimizeButton) ||
		HasFlag(style, WindowStyle::MaximizeButton)) {
		windowsStyle |= WS_SYSMENU;
	}

	if (HasFlag(style, WindowStyle::MinimizeButton)) {
		windowsStyle |= WS_MINIMIZEBOX;
	}

	if (HasFlag(style, WindowStyle::MaximizeButton)) {
		windowsStyle |= WS_MAXIMIZEBOX;
	}

	if (windowsStyle == 0) {
		return WS_POPUP;
	}

	return windowsStyle;
}

inline DWORD TranslateCustmoExStyleToWin32(WindowSystem::WindowStyle style) {
	using namespace WindowSystem;
	
	DWORD windowsExStyle = 0;

	if (HasFlag(style, WindowStyle::AlwaysOnTop)) {
		windowsExStyle |= WS_EX_TOPMOST;
	}

	if (HasFlag(style, WindowStyle::Transparent)) {
		windowsExStyle |= WS_EX_LAYERED;
	}

	if (HasFlag(style, WindowStyle::TaskbarIcon)) {
		windowsExStyle |= WS_EX_APPWINDOW;
	}

	return windowsExStyle;
}