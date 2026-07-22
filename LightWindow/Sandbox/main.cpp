#include <iostream>
#include <string>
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
					.Title = "WWW",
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
		GetWindow().GetWindowRect(width, height);
		std::cout << width << " " << height << "\n";
		GetWindow().GetClientRect(width, height);
		std::cout << width << " " << height << "\n";
		std::cout << cnt << "\n";

		if (cnt % 100 == 0) {
			GetWindow().SetTitle("Posos->" + std::to_string(cnt / 100));
		}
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