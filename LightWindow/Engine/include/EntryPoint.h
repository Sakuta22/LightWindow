#pragma once
#include "Core/Application.h"

int main() {
	eng::Application* app = eng::ReleaseApp();
	app->Run();
	delete app;
	return 0;
}