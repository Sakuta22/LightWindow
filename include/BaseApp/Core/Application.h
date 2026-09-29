#pragma once
#include <memory>
#include <string>
#include "ApplicationProps.h"

// Forward Declaration
//namespace BaseApp {
//struct ApplicationProps;
//} // ::BaseApp
namespace WindowSystem {
class Window;
namespace Event {
class Event;
class WindowCloseEvent;
} // ::Event
} // ::WindowSystem

namespace BaseApp {

class Application {
public:
	explicit Application(const ApplicationProps& props = {});
	virtual ~Application();

	Application(const Application&) = delete;
	Application& operator=(const Application&) = delete;

	void Run();

	WindowSystem::Window& GetWindow();

	static Application& Get();
	
	void Close();

protected:
	virtual void OnInit() { };
	virtual void OnUpdate() { };
	virtual void OnEvent(WindowSystem::Event::Event& event) { };
	virtual void OnShutdown() { };

private:
	void OnAppEvent(WindowSystem::Event::Event& event);
	bool OnWindowClose(const WindowSystem::Event::WindowCloseEvent& event);

private:
	std::unique_ptr<WindowSystem::Window> m_window;
	//float m_lastFrameTime = 0.f;

	inline static Application* s_instance = nullptr;
};

Application* ReleaseApp();

} // ::BaseApp