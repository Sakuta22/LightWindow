#define IMPLEMENT_MAIN
#include "../BaseApp/include/BaseApp/BaseApp.h"
#include <iostream>
#include <string>

namespace ws = WindowSystem;
namespace app = BaseApp;

bool KeyPressed(const ws::Event::KeyPressedEvent& e) {
	std::cout << "[" << e.GetKeyCode() << "|" << e.GetOriginalCode() << "] -> " 
			  << ws::Input::KeypadCodeToString(e.GetKeyCode()) << "\n";
	return true;
}

bool KeyTyped(const ws::Event::KeyTypedEvent& e) {
	std::cout << e.GetKeyCharacter() << "\n";
	return true;
}

bool MouseButtonPressed(const ws::Event::MouseButtonPressedEvent& e) {
	std::cout << "[" << e.GetMouseCode() << "] -> "
			  << ws::Input::MouseCodeToString(e.GetMouseCode()) << "\n";
	return true;
}

class Game : public app::Application {
public:
	Game()
		: Application(
			{ 
				.WinProps = 
				{
					.Title = "kakashki",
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

		dispatcher.Dispatch<ws::Event::KeyPressedEvent>(KeyPressed);
		dispatcher.Dispatch<ws::Event::MouseButtonPressedEvent>(MouseButtonPressed);
		//dispatcher.Dispatch<ws::Event::KeyTypedEvent>(KT);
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