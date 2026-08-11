#define IMPLEMENT_MAIN
#include "../BaseApp/include/BaseApp/BaseApp.h"
#include <iostream>
#include <string>

namespace ws = WindowSystem;
namespace app = BaseApp;


bool KeyPressed(const ws::Event::KeyPressedEvent& e) {
	std::cout << "[" << +e.GetKeyCode() << "|" << e.GetOriginalCode() << "] -> " 
			  << ws::Input::KeypadCodeToString(e.GetKeyCode()) << "\n";

	auto& window = app::Application::Get().GetWindow();
	if (e.GetKeyCode() == ws::Input::Keypad::Space) {
		window.Hide();
		//Sleep(5000);
		window.Show();
	}
	
	if (e.GetKeyCode() == ws::Input::Keypad::F11) {
		if (window.GetProps().Mode == ws::WindowMode::Windowed) {
			window.SetWindowMode(ws::WindowMode::BorderlessFullscreen);
		}
		else {
			window.SetWindowMode(ws::WindowMode::Windowed);
		}
	}

	ws::WindowProps wProps = window.GetProps();
	if (e.GetKeyCode() == ws::Input::Keypad::Z) {
		window.SetRect(wProps.Width + 10, wProps.Height + 10);
	}
	else if (e.GetKeyCode() == ws::Input::Keypad::X) {
		window.SetRect(wProps.Width - 10, wProps.Height - 10);
	}

	if (e.GetKeyCode() == ws::Input::Keypad::W) {
		window.SetPosition(wProps.PosX, wProps.PosY - 10);
	}
	else if (e.GetKeyCode() == ws::Input::Keypad::A) {
		window.SetPosition(wProps.PosX - 10, wProps.PosY);
	}
	else if (e.GetKeyCode() == ws::Input::Keypad::S) {
		window.SetPosition(wProps.PosX, wProps.PosY + 10);
	}
	else if (e.GetKeyCode() == ws::Input::Keypad::D) {
		window.SetPosition(wProps.PosX + 10, wProps.PosY);
	}

	if (e.GetKeyCode() == ws::Input::Keypad::I) {
		window.SetStyle(ws::Toggle(wProps.Style, ws::WindowStyle::CloseButton));
	}
	else if (e.GetKeyCode() == ws::Input::Keypad::O) {
		window.SetStyle(ws::Toggle(wProps.Style, ws::WindowStyle::MinimizeButton));
	}
	else if (e.GetKeyCode() == ws::Input::Keypad::P) {
		window.SetStyle(ws::Toggle(wProps.Style, ws::WindowStyle::MaximizeButton));
	}

	if (e.GetKeyCode() == ws::Input::Keypad::E) {
		window.SetAlpha(wProps.Alpha - 5);
	}
	else if (e.GetKeyCode() == ws::Input::Keypad::R) {
		window.SetAlpha(wProps.Alpha + 5);
	}
	else if (e.GetKeyCode() == ws::Input::Keypad::T) {
		window.SetStyle(ws::Toggle(wProps.Style, ws::WindowStyle::Transparent));
	}
	else if (e.GetKeyCode() == ws::Input::Keypad::Y) {
		window.SetStyle(ws::Toggle(wProps.Style, ws::WindowStyle::ThroughClick));
	}

	return true;
}

bool KeyTyped(const ws::Event::KeyTypedEvent& e) {
	std::cout << "[KeyTyped] -> " << e.GetKeyCharacter() << "\n";
	return true;
}

bool MouseButtonPressed(const ws::Event::MouseButtonPressedEvent& e) {
	std::cout << "[C |" << +e.GetMouseCode() << "|{" << e.GetX() << ", " << e.GetY() << "}] -> "
			  << ws::Input::MouseCodeToString(e.GetMouseCode()) << "\n";

	//app::Application::Get().GetWindow().Show();

	return true;
}

bool MouseButtonDC(const ws::Event::MouseButtonDoubleClickEvent& e) {
	std::cout << "[DC|" << +e.GetMouseCode() << "|{" << e.GetX() << ", " << e.GetY() << "}] -> "
			  << ws::Input::MouseCodeToString(e.GetMouseCode()) << "\n";
	return true;
}

bool MouseScrolled(const ws::Event::MouseScrolledEvent& e) {
	std::cout << "[" << e.GetXOffset() << "|" << e.GetYOffset() << "]\n";
	return true;
}

bool WindowClose(const ws::Event::WindowCloseEvent& e) {
	std::cout << "[CLOSED]\n";
	app::Application::Get().Close();
	return true;
}

bool WindowResize(const ws::Event::WindowResizeEvent& e) {
	std::cout << "[RESIZE] " << e.GetWidth() << " " << e.GetHeight() << "\n";
	return true;
}

bool WindowFocus(const ws::Event::WindowFocusEvent& e) {
	std::cout << "[FOCUS]\n";
	return true;
}

bool WindowLostFocus(const ws::Event::WindowLostFocusEvent& e) {
	std::cout << "[LOSTFOCUS]\n";
	return true;
}

bool WindowMoved(const ws::Event::WindowMovedEvent& e) {
	std::cout << "[MOVED] " << e.GetX() << " " << e.GetY() << "\n";
	return true;
}

bool MM(const ws::Event::MouseMovedEvent& e) {
	std::cout << "[MouseMOVED] " << e.GetX() << " " << e.GetY() << "\n";
	return true;
}

const app::ApplicationProps SetProperties() {
	app::ApplicationProps appProps;
	appProps.WinProps.Mode = ws::WindowMode::BorderlessFullscreen;
	//appProps.WinProps.PosX = -100;
	//appProps.WinProps.PosY = -100;
	//appProps.WinProps.Style = ws::Disable(appProps.WinProps.Style, ws::WindowStyle::CloseButton);
	appProps.WinProps.Style &= ~ws::WindowStyle::CloseButton;
	return appProps;
}

class Game : public app::Application {
public:
	Game()
		: Application(SetProperties()) { }

protected:
	void OnInit() override {
		std::cout << "INITIALIZATION!!!\n";
	}

	//void OnUpdate() override {
	//	++cnt;
	//	std::cout << "UPDATE!!!\n";
	//	int width, height;
	//	GetWindow().GetWindowRect(width, height);
	//	std::cout << width << " " << height << "\n";
	//	GetWindow().GetClientRect(width, height);
	//	std::cout << width << " " << height << "\n";
	//	std::cout << cnt << "\n";

	//	if (cnt % 100 == 0) {
	//		GetWindow().SetTitle("Posos->" + std::to_string(cnt / 100));
	//	}
	//}

	void OnEvent(ws::Event::Event& event) override {
		ws::Event::EventDispatcher dispatcher(event);

		dispatcher.Dispatch<ws::Event::KeyPressedEvent>(KeyPressed);
		dispatcher.Dispatch<ws::Event::KeyTypedEvent>(KeyTyped);

		dispatcher.Dispatch<ws::Event::MouseButtonPressedEvent>(MouseButtonPressed);
		dispatcher.Dispatch<ws::Event::MouseButtonDoubleClickEvent>(MouseButtonDC);
		dispatcher.Dispatch<ws::Event::MouseScrolledEvent>(MouseScrolled);
		dispatcher.Dispatch<ws::Event::MouseMovedEvent>(MM);

		//dispatcher.Dispatch<ws::Event::WindowCloseEvent>(WindowClose);
		dispatcher.Dispatch<ws::Event::WindowResizeEvent>(WindowResize);
		dispatcher.Dispatch<ws::Event::WindowFocusEvent>(WindowFocus);
		dispatcher.Dispatch<ws::Event::WindowLostFocusEvent>(WindowLostFocus);
		dispatcher.Dispatch<ws::Event::WindowMovedEvent>(WindowMoved);
	}

	void OnShutdown() override {
		std::cout << "SHUTDOWN!!!\n";
	}

private:
	inline static int cnt = 0;
};

app::Application* app::ReleaseApp() {
	return new Game;
}