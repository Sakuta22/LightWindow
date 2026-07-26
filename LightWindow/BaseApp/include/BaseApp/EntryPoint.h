#pragma once
#include "Core/Application.h"

int main() {
	BaseApp::Application* app = BaseApp::ReleaseApp();
	app->Run();
	delete app;
	return 0;
}