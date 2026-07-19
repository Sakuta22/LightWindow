#include "../include/Window.h"
#include "Platform/Windows/WindowsWindow.h"

std::unique_ptr<ws::Window> ws::Window::Create(const ws::WindowProps& props)
{
	return std::make_unique<WindowsWindow>(props);
}