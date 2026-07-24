#pragma once
#include <memory>
#include <string>
#include "../../../WindowSystem/include/Events/Event.h"
#include "../../../WindowSystem/include/Window.h"
#include "ApplicationProps.h"

namespace eng {

	class Application {
	public:
		explicit Application(const ApplicationProps& props = {});
		virtual ~Application() = default;

		Application(const Application&) = delete;
		Application& operator=(const Application&) = delete;

		void Run();

		ws::Window& GetWindow();

		static Application& Get();
	
	protected:
		virtual void OnInit() { };
		virtual void OnUpdate() { };
		virtual void OnEvent(ws::Event& event) { };
		virtual void OnShutdown() { };

	private:
		std::unique_ptr<ws::Window> m_window;
		//float m_lastFrameTime = 0.f;

		inline static Application* s_instance = nullptr;
	};

	Application* ReleaseApp();

} // namespace eng