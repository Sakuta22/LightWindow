#define IMPLEMENT_MAIN
#include "../BaseApp/include/BaseApp/BaseApp.h"
#include <iostream>
#include <string>

namespace ws = WindowSystem;
namespace app = BaseApp;

bool KeyPressedFirst(const ws::Event::KeyPressedEvent& event) {
	std::cout << "KEY_PRESED first -> " << event.GetKeyCode() << "\n";
	return true;
}

bool KeyPressedSecond(const ws::Event::KeyPressedEvent& event) {
	std::cout << "KEY_PRESED second -> " << event.GetKeyCode() << "\n";
	return true;
}

bool KeyReleased(const ws::Event::KeyReleasedEvent& event) {
	std::cout << "KEY_RELEASED -> " << event.GetKeyCode() << "\n";
	return true;
}

bool MouseMoved(const ws::Event::MouseMovedEvent& event) {
	std::cout << "MOUSE_MOVED TO -> " << event.GetPositionX() << " " << event.GetPositionY() << "\n";
	return true;
}

class Game : public app::Application {
public:
	Game()
		: Application(
			{ 
				.WinProps = 
				{
					.Title = "WWW",
					.Style = WindowSystem::WindowStyle::Standard 
				} 
			}
		) { }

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

		dispatcher.Dispatch<ws::Event::KeyPressedEvent>(KeyPressedFirst);
		dispatcher.Dispatch<ws::Event::KeyPressedEvent>(KeyPressedSecond);
		dispatcher.Dispatch<ws::Event::KeyReleasedEvent>(KeyReleased);
		dispatcher.Dispatch<ws::Event::MouseMovedEvent>(MouseMoved);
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