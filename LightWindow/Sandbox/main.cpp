#include <iostream>
#include "../WindowSystem/include/Window.h"
#include "../Engine/include/Core/Application.h"
#include "../Engine/include/EntryPoint.h"

class Game : public eng::Application {
public:
	Game()
		: Application({ {.Style = ws::WindowStyle::Standard } }) { }

protected:
	void OnInit() override {
		std::cout << "INITIALIZATION!!!\n";
	}

	void OnUpdate() override {
		std::cout << "UPDATE!!!" << ++cnt << "\n";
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