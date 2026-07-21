#include "../../include/Core/Application.h"

eng::Application::Application(const ApplicationProps& props)
{
	//if (s_instance != nullptr) {}
	s_instance = this;

	m_window = ws::Window::Create(props.WinProps);
}

void eng::Application::Run()
{
	OnInit();
	while (!m_window->ShouldClose()) {
		OnUpdate();
		m_window->PollEvents();
	}
	OnShutdown();
}

ws::Window& eng::Application::GetWindow()
{
	return *m_window;
}

eng::Application& eng::Application::Get()
{
	return *s_instance;
}

void eng::Application::OnInit()
{
	return;
}

void eng::Application::OnUpdate()
{
	return;
}

void eng::Application::OnShutdown()
{
	return;
}
