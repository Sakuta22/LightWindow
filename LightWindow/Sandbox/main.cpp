#include <iostream>
#include "../WindowSystem/include/WindowProps.h"
#include "../WindowSystem/include/Window.h"
#include "../WindowSystem/src/Platform/Windows/WindowsWindow.h"

int main() {
	std::unique_ptr<ws::Window> window = ws::Window::Create({.Style = ws::WindowStyle::Default});
	while (true)
		window->PollEvents();
}