#include <iostream>
#include <string>

#include "../WindowSystem/include/Window.h"
#include "../Engine/include/Core/Application.h"
#include "../Engine/include/EntryPoint.h"

#include "../WindowSystem/include/Events/Event.h"
#include "../WindowSystem/include/Events/KeyEvent.h"
#include "../WindowSystem/include/Events/MouseEvent.h"

bool KeyPressedFirst(const ws::KeyPressedEvent& event) {
	std::cout << "KEY_PRESED first -> " << event.GetKeyCode() << "\n";
	return true;
}

bool KeyPressedSecond(const ws::KeyPressedEvent& event) {
	std::cout << "KEY_PRESED second -> " << event.GetKeyCode() << "\n";
	return true;
}

bool KeyReleased(const ws::KeyReleasedEvent& event) {
	std::cout << "KEY_RELEASED -> " << event.GetKeyCode() << "\n";
	return true;
}

bool MouseMoved(const ws::MouseMovedEvent& event) {
	std::cout << "MOUSE_MOVED TO -> " << event.GetPositionX() << " " << event.GetPositionY() << "\n";
	return true;
}

class Game : public eng::Application {
public:
	Game()
		: Application(
			{ 
				.WinProps = 
				{
					.Title = "WWW",
					.Style = ws::WindowStyle::Standard 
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

	void OnEvent(ws::Event& event) override {
		ws::EventDispatcher dispatcher(event);

		dispatcher.Dispatch<ws::KeyPressedEvent>(KeyPressedFirst);
		dispatcher.Dispatch<ws::KeyPressedEvent>(KeyPressedSecond);
		dispatcher.Dispatch<ws::KeyReleasedEvent>(KeyReleased);
		dispatcher.Dispatch<ws::MouseMovedEvent>(MouseMoved);
	}

	void OnShutdown() override {
		std::cout << "SHUTDOWN!!!\n";
	}

private:
	inline static int cnt = 0;
};

eng::Application* eng::ReleaseApp() {
	return new Game;
}