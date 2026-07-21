#include <iostream>
#include "../WindowSystem/include/Window.h"
#include "../Engine/include/Core/Application.h"
#include "../Engine/include/EntryPoint.h"

class Game : public eng::Application {
public:
	Game()
		: Application(
			{ 
				.WinProps = 
				{
					.Style = ws::WindowStyle::Standard 
				} 
			}
		) { }

protected:
	void OnInit() override {
		std::cout << "INITIALIZATION!!!\n";
	}

	void OnUpdate() override {
		++cnt;
		std::cout << "UPDATE!!!\n";
		int width, height;
		eng::Application::Get().GetWindow().GetWindowRect(width, height);
		std::cout << width << " " << height << "\n";
		eng::Application::Get().GetWindow().GetClientRect(width, height);
		std::cout << width << " " << height << "\n";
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