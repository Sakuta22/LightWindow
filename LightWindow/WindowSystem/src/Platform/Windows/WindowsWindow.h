#pragma once
#include <Windows.h>
#include <cstdint>
#include <string>
#include "../../../include/WindowSystem/Core/Window.h"
#include "../../../include/WindowSystem/Core/WindowProps/WindowProps.h"

namespace WindowSystem {

class WindowsWindow : public Window {
public:
	explicit WindowsWindow(const WindowProps& props = {});
	~WindowsWindow() override;

	void PollEvents() override;

	WindowProps GetProps() const override;

	void* GetWindowHandle() const override;

	void GetWindowRect(int& width, int& height) const override;
	int  GetWindowWidth() const override;
	int  GetWindowHeight() const override;

	void GetClientRect(int& width, int& height) const override;
	int  GetClientWidth() const override;
	int  GetClientHeight() const override;

	//WindowMode GetWindowMode() override;
	void SetWindowMode(WindowMode windowMode) override;

	//WindowStyle GetStyle()const override;
	void SetStyle(WindowStyle newStyle) override;

	void Minimize() override;
	void Maximize() override;
	void Restore() override;

	void Show() override;
	void Hide() override;

	void SetTitle(const std::string& title) override;

	void SetEventCallback(const EventCallbackFn& callback) override;

	//void* GetNativeHandle() const override;

	bool ShouldClose() const override;

	void Close() override;

private:
	bool Init();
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

	// RegisterWND
	inline static bool s_isRegister = false;

	EventCallbackFn m_eventCallback;

	// WM_CHAR
	std::uint16_t m_highSurrogate = 0;

	// WM_MOUSEWHEEL / WM_MOUSEHWHEEL
	struct AccumulatedScroll {
		float XOffset = 0.f, YOffset = 0.f;
		void ToZero() { XOffset = YOffset = 0.f; }
		bool operator==(float offset) const { return XOffset == offset && YOffset == offset; }
		bool operator!=(float offset) const { return !((*this) == offset); }
	};
	AccumulatedScroll m_accumulatedScroll;

	// SaveWindowState For WindowMode
	struct SaveWindowState {
		RECT				Rect		= {};
		WindowStyle			Style		= WindowStyle::Default;
		WindowsSpecStyle	SpecStyle	= WindowsSpecStyle::Default;
	};
	SaveWindowState m_saveWindowState;
};

} // ::WindowSystem