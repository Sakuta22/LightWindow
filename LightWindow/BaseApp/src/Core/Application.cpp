#include "../../../WindowSystem/include/WindowSystem/Core/Window.h"
#include "../../../WindowSystem/include/WindowSystem/Events/Event.h"
#include "../../../WindowSystem/include/WindowSystem/Events/WindowEvent.h"
#include "../../include/BaseApp/Core/Application.h"

#ifdef _WIN32
#include <windows.h>
#endif

BaseApp::Application::Application(const ApplicationProps& props)
{
#ifdef _WIN32
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
#endif

	//if (s_instance != nullptr) {}
	s_instance = this;

	m_window = WindowSystem::Window::Create(props.WinProps);
	m_window->SetEventCallback([this](WindowSystem::Event::Event& e) { OnAppEvent(e); });
}

BaseApp::Application::~Application()
{
	s_instance = nullptr;
}

void BaseApp::Application::Run()
{
	OnInit();
	while (!m_window->ShouldClose()) {
		OnUpdate();
		m_window->PollEvents();
	}
	OnShutdown();
}

WindowSystem::Window& BaseApp::Application::GetWindow()
{
	return *m_window;
}

BaseApp::Application& BaseApp::Application::Get()
{
	return *s_instance;
}

void BaseApp::Application::Close()
{
	m_window->Close();
}

void BaseApp::Application::OnAppEvent(WindowSystem::Event::Event& event)
{
	OnEvent(event);

	if (!event.IsHandled()) {
		WindowSystem::Event::EventDispatcher dispatcher(event);

		// WindowCloseEvent
		dispatcher.Dispatch<WindowSystem::Event::WindowCloseEvent>(
			[this](const WindowSystem::Event::WindowCloseEvent& e) {
				return OnWindowClose(e);
			}
		);
	}

}

bool BaseApp::Application::OnWindowClose(const WindowSystem::Event::WindowCloseEvent& event)
{
	Close();
	return true;
}
