#pragma once
#include <Windows.h>
#include <string>
#include "../../../include/Window.h"
#include "../../../include/WindowProps.h"

namespace ws {

	class WindowsWindow : public Window {
	public:
		explicit WindowsWindow(const WindowProps& props);
		//~WindowsWindow() override;

		void PollEvents() override;

		//int32_t GetWidth()  const override;
		//int32_t GetHeight() const override;

		//void SetTitle(const std::string& title) override;

		//void* GetNativeHandle() const override;

		//void ShouldClose() const override;

	private:
		bool Init(const WindowProps& props);
		bool RegisterWND(HINSTANCE& hInstance) const;
		//void ShutDown();

		static LRESULT CALLBACK SetupWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
		static LRESULT CALLBACK RouteWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
			   LRESULT CALLBACK MainWndProc (UINT msg, WPARAM wParam, LPARAM lParam);

	private:
		WindowProps m_props;
		HWND		m_hwnd = nullptr;
		bool		m_shouldClose = false;

		inline static int  s_windowCount = 0;
		inline static bool s_isRegister = false;
	};

} // namespace ws