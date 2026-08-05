#include "../../../../WindowSystem/include/WindowSystem/Events/Event.h"
#include "../../../../WindowSystem/include/WindowSystem/Events/KeyEvent.h"
#include "../../../../WindowSystem/include/WindowSystem/Input/KeypadCodes.h"
#include "InputTranslation/Keypad.h"
#include "../../../../WindowSystem/include/WindowSystem/Events/MouseEvent.h"
#include "../../../../WindowSystem/include/WindowSystem/Input/MouseCodes.h"
#include "InputTranslation/Mouse.h"
#include "../../../../WindowSystem/include/WindowSystem/Events/WindowEvent.h"
#include "../../Utils/Utf.h"
#include "WindowsWindow.h"

static std::wstring Utf8ToUtf16(const std::string& utf8Str)
{
	if (utf8Str.empty()) {
		return std::wstring();
	}
	int size_needed = MultiByteToWideChar(CP_UTF8, 0, &utf8Str[0], (int)utf8Str.size(), NULL, 0);
	std::wstring wstr(size_needed, 0);
	MultiByteToWideChar(CP_UTF8, 0, &utf8Str[0], (int)utf8Str.size(), &wstr[0], size_needed);
	return wstr;
}

// -----------------------------------------------------------------

WindowSystem::WindowsWindow::WindowsWindow(const WindowProps& props)
	: m_hwnd(nullptr), m_eventCallback([](WindowSystem::Event::Event&) {}), m_shouldClose(false)
{
	m_props = props;
	Init(props);
}

WindowSystem::WindowsWindow::~WindowsWindow()
{
	if (m_hwnd) {
		DestroyWindow(m_hwnd);
	}
}

void WindowSystem::WindowsWindow::PollEvents()
{
	MSG msg;
	while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	// WM_MOUSEWHEEL / WM_MOUSEHWHEEL
	if (m_accumulatedScroll != 0.f) {
		WindowSystem::Event::MouseScrolledEvent mse(m_accumulatedScroll.XOffset, m_accumulatedScroll.YOffset);
		m_eventCallback(mse);
		m_accumulatedScroll.ToZero();
	}
}

void WindowSystem::WindowsWindow::GetWindowRect(int& width, int& height) const
{
	width = height = -1;
	RECT rect;
	if (::GetWindowRect(m_hwnd, &rect)) {
		width  = rect.right  - rect.left;
		height = rect.bottom - rect.top;
	}
}

int WindowSystem::WindowsWindow::GetWindowWidth() const
{
	RECT rect;
	if (::GetWindowRect(m_hwnd, &rect)) {
		return rect.right - rect.left;
	}
	return -1;
}

int WindowSystem::WindowsWindow::GetWindowHeight() const
{
	RECT rect;
	if (::GetWindowRect(m_hwnd, &rect)) {
		return rect.bottom - rect.top;
	}
	return -1;
}

void WindowSystem::WindowsWindow::GetClientRect(int& width, int& height) const
{
	width = height = -1;
	RECT rect;
	if (::GetClientRect(m_hwnd, &rect)) {
		width  = rect.right  - rect.left;
		height = rect.bottom - rect.top;
	}
}

int WindowSystem::WindowsWindow::GetClientWidth() const
{
	RECT rect;
	if (::GetClientRect(m_hwnd, &rect)) {
		return rect.right - rect.left;
	}
	return -1;
}

int WindowSystem::WindowsWindow::GetClientHeight() const
{
	RECT rect;
	if (::GetClientRect(m_hwnd, &rect)) {
		return rect.bottom - rect.top;
	}
	return -1;
}

void WindowSystem::WindowsWindow::SetWindowMode(WindowMode windowMode)
{
	if (m_props.Mode == windowMode)
		return;

	switch (windowMode) {
	case WindowMode::Windowed: {
		SetWindowLong(m_hwnd, GWL_STYLE, static_cast<DWORD>(m_saveWindowState.Style));
		//SetWindowLong(m_hwnd, GWL_STYLE, WS_OVERLAPPEDWINDOW | WS_VISIBLE);

		int x		= m_saveWindowState.X;
		int y		= m_saveWindowState.Y;
		int width	= m_saveWindowState.Width;
		int height	= m_saveWindowState.Height;

		SetWindowPos(m_hwnd, nullptr, x, y, width, height, SWP_SHOWWINDOW | SWP_FRAMECHANGED | SWP_NOZORDER | SWP_NOACTIVATE);

		m_props.Mode = WindowMode::Windowed;
		
		break;
	}
	case WindowMode::BorderlessFullscreen: {
		RECT rect;
		::GetWindowRect(m_hwnd, &rect);
		m_saveWindowState.X			= rect.left;
		m_saveWindowState.Y			= rect.top;
		m_saveWindowState.Width		= rect.right - rect.left;
		m_saveWindowState.Height	= rect.bottom - rect.top;
		m_saveWindowState.Style		= m_props.Style;

		HMONITOR hMonitor = MonitorFromWindow(m_hwnd, MONITOR_DEFAULTTONEAREST);
		MONITORINFO monitorInfo = { sizeof(MONITORINFO) };
		GetMonitorInfoW(hMonitor, &monitorInfo);

		SetWindowLong(m_hwnd, GWL_STYLE, WS_POPUP | WS_VISIBLE);

		int x		= monitorInfo.rcMonitor.left;
		int y		= monitorInfo.rcMonitor.top;
		int width	= monitorInfo.rcMonitor.right - monitorInfo.rcMonitor.left;
		int height	= monitorInfo.rcMonitor.bottom - monitorInfo.rcMonitor.top;

		SetWindowPos(m_hwnd, HWND_TOP, x, y, width, height, SWP_FRAMECHANGED | SWP_NOACTIVATE);

		m_props.Mode = WindowMode::BorderlessFullscreen;
		
		break;
	}
	case WindowMode::ExclusiveFullscreen: {

		break;
	}
	}
}

WindowSystem::WindowMode WindowSystem::WindowsWindow::GetWindowMode()
{
	return m_props.Mode;
}

void WindowSystem::WindowsWindow::Minimize()
{
	ShowWindow(m_hwnd, SW_MINIMIZE);
}

void WindowSystem::WindowsWindow::Maximize()
{
	ShowWindow(m_hwnd, SW_MAXIMIZE);
}

void WindowSystem::WindowsWindow::Restore()
{
	ShowWindow(m_hwnd, SW_RESTORE);
}

void WindowSystem::WindowsWindow::Show()
{
	ShowWindow(m_hwnd, SW_SHOW);
}

void WindowSystem::WindowsWindow::Hide()
{
	ShowWindow(m_hwnd, SW_HIDE);
}

void WindowSystem::WindowsWindow::SetTitle(const std::string& title)
{
	m_props.Title = title;
	SetWindowTextW(m_hwnd, Utf8ToUtf16(m_props.Title).c_str());
}

void WindowSystem::WindowsWindow::SetEventCallback(const EventCallbackFn& callback)
{
	m_eventCallback = callback;
}

bool WindowSystem::WindowsWindow::ShouldClose() const
{
	return m_shouldClose;
}

void WindowSystem::WindowsWindow::Close()
{
	m_shouldClose = true;
}

bool WindowSystem::WindowsWindow::Init(const WindowProps& props)
{
	HINSTANCE hInstance = GetModuleHandle(nullptr);

	if (!s_isRegister) {
		s_isRegister = RegisterWND(hInstance);

		if (!s_isRegister) {
			return false;
		}
	}

	WNDCLASSEX wc = {};
	wc.cbSize = sizeof(WNDCLASSEX);
	GetClassInfoExW(GetModuleHandle(nullptr), L"LightWindow", &wc);

	//DWORD style    = static_cast<std::underlying_type_t<Style  >>(m_settings.style);
	//DWORD style = WS_OVERLAPPEDWINDOW;
	DWORD style = static_cast<DWORD>(m_props.Style);
	//DWORD ex_style = static_cast<std::underlying_type_t<ExStyle>>(m_settings.ex_style);
	DWORD ex_style = 0;

	RECT rect = { 0, 0, m_props.Width, m_props.Height };
	AdjustWindowRect(&rect, style, FALSE);

	m_hwnd = CreateWindowExW(
		ex_style,
		wc.lpszClassName,
		Utf8ToUtf16(m_props.Title).c_str(),
		style,
		CW_USEDEFAULT, CW_USEDEFAULT,
		rect.right - rect.left,
		rect.bottom - rect.top,
		nullptr, nullptr, hInstance, this
	);

	if (!m_hwnd) return false;
	s_windowCount++;

	ShowWindow(m_hwnd, SW_SHOW);
	UpdateWindow(m_hwnd);

	return true;
}

bool WindowSystem::WindowsWindow::RegisterWND(HINSTANCE& hInstance) const
{
	WNDCLASSEX wc = {};
	wc.cbSize = sizeof(WNDCLASSEX);
	wc.style = CS_DBLCLKS;
	wc.lpfnWndProc = WindowsWindow::SetupWndProc;
	wc.hInstance = hInstance;
	wc.lpszClassName = L"LightWindow";
	wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wc.hCursor = LoadCursor(nullptr, IDC_ARROW);

	if (!RegisterClassEx(&wc)) {
		return false;
	}

	return true;
}

LRESULT WindowSystem::WindowsWindow::SetupWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	if (msg == WM_NCCREATE) {
		const CREATESTRUCTW* const pCreate = reinterpret_cast<CREATESTRUCTW*>(lParam);
		WindowsWindow* const pWindow = static_cast<WindowsWindow*>(pCreate->lpCreateParams);

		pWindow->m_hwnd = hwnd;
		SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pWindow));
		SetWindowLongPtr(hwnd, GWLP_WNDPROC,  reinterpret_cast<LONG_PTR>(WindowsWindow::RouteWndProc));

		return RouteWndProc(hwnd, msg, wParam, lParam);
	}

	return DefWindowProc(hwnd, msg, wParam, lParam);
}

LRESULT WindowSystem::WindowsWindow::RouteWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	WindowsWindow* const pWindow = reinterpret_cast<WindowsWindow*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));

	return pWindow->MainWndProc(msg, wParam, lParam);
}

LRESULT WindowSystem::WindowsWindow::MainWndProc(UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch (msg) {
	case WM_CLOSE: {
		WindowSystem::Event::WindowCloseEvent event;
		m_eventCallback(event);
		return 0;
	}
	case WM_SIZE: {
		m_props.Width = LOWORD(lParam);
		m_props.Height = HIWORD(lParam);
		WindowSystem::Event::WindowResizeEvent event(m_props.Width, m_props.Height);
		m_eventCallback(event);
		return 0;
	}
	case WM_SETFOCUS: {
		WindowSystem::Event::WindowFocusEvent event;
		m_eventCallback(event);
		return 0;
	}
	case WM_KILLFOCUS: {
		WindowSystem::Event::WindowLostFocusEvent event;
		m_eventCallback(event);
		return 0;
	}
	case WM_MOVE: {
		int xPos = (short)LOWORD(lParam);
		int yPos = (short)HIWORD(lParam);
		WindowSystem::Event::WindowMovedEvent event(xPos, yPos);
		m_eventCallback(event);
		return 0;
	}
	case WM_KEYDOWN: 
	case WM_SYSKEYDOWN: {
		WindowSystem::Input::KeypadCode keypadCode = TranslateWin32KeypadToCustom(wParam, lParam);
		int originalKeypadCode = static_cast<int>(wParam);
		WindowSystem::Event::KeyPressedEvent event(keypadCode, originalKeypadCode);
		m_eventCallback(event);
		return 0;
	}
	case WM_KEYUP: 
	case WM_SYSKEYUP: {
		WindowSystem::Input::KeypadCode keypadCode = TranslateWin32KeypadToCustom(wParam, lParam);
		int originalKeypadCode = static_cast<int>(wParam);
		WindowSystem::Event::KeyReleasedEvent event(keypadCode, originalKeypadCode);
		m_eventCallback(event);
		return 0;
	}
	case WM_MOUSEMOVE: {
		int xPos = (short)LOWORD(lParam);
		int yPos = (short)HIWORD(lParam);
		WindowSystem::Event::MouseMovedEvent event(xPos, yPos);
		m_eventCallback(event);
		return 0;
	}
	case WM_MOUSEWHEEL: {
		int yDelta = (short)HIWORD(wParam);
		m_accumulatedScroll.YOffset += static_cast<float>(yDelta) / static_cast<float>(WHEEL_DELTA);
		return 0;
	}
	case WM_MOUSEHWHEEL: {
		int xDelta = (short)HIWORD(wParam);
		m_accumulatedScroll.XOffset += static_cast<float>(xDelta) / static_cast<float>(WHEEL_DELTA);
		return 0;
	}
	case WM_LBUTTONDOWN:
	case WM_RBUTTONDOWN:
	case WM_MBUTTONDOWN:
	case WM_XBUTTONDOWN: {
		WindowSystem::Input::MouseCode mouseCode = TranslateWin32MouseToCustom(msg, wParam);
		int xPos = (short)LOWORD(lParam);
		int yPos = (short)HIWORD(lParam);
		WindowSystem::Event::MouseButtonPressedEvent event(mouseCode, xPos, yPos);
		m_eventCallback(event);
		return 0;
	}
	case WM_LBUTTONUP:
	case WM_RBUTTONUP:
	case WM_MBUTTONUP:
	case WM_XBUTTONUP: {
		WindowSystem::Input::MouseCode mouseCode = TranslateWin32MouseToCustom(msg, wParam);
		int xPos = (short)LOWORD(lParam);
		int yPos = (short)HIWORD(lParam);
		WindowSystem::Event::MouseButtonReleasedEvent event(mouseCode, xPos, yPos);
		m_eventCallback(event);
		return 0;
	}
	case WM_LBUTTONDBLCLK:
	case WM_RBUTTONDBLCLK:
	case WM_MBUTTONDBLCLK:
	case WM_XBUTTONDBLCLK: {
		WindowSystem::Input::MouseCode mouseCode = TranslateWin32MouseToCustom(msg, wParam);
		int xPos = (short)LOWORD(lParam);
		int yPos = (short)HIWORD(lParam);
		WindowSystem::Event::MouseButtonDoubleClickEvent event(mouseCode, xPos, yPos);
		m_eventCallback(event);
		return 0;
	}
	case WM_CHAR: {
		std::uint16_t wc = static_cast<std::uint16_t>(wParam);

		if (wc < 32 || (wc > 126 && wc < 160)) {
			return 0;
		}

		if (wc >= 0xD800 && wc <= 0xDBFF) {
			m_highSurrogate = wc;
			return 0;
		}

		std::u16string utf16Str;

		if (m_highSurrogate != 0) {
			if (wc >= 0xDC00 && wc <= 0xDFFF) {
				utf16Str += m_highSurrogate;
				utf16Str += wc;
			}
			else {
				utf16Str += 0xFFFD;
			}
			m_highSurrogate = 0;
		}
		else {
			if (wc >= 0xDC00 && wc <= 0xDFFF) {
				utf16Str += 0xFFFD;
			}
			else {
				utf16Str += wc;
			}
		}

		std::string utf8Char = Utf16ToUtf8(utf16Str);

		WindowSystem::Event::KeyTypedEvent event(utf8Char);
		m_eventCallback(event);
		return 0;
	}
	case WM_DESTROY: {
		m_shouldClose = true;
		PostQuitMessage(0);
		return 0;
	}
	}

	return DefWindowProc(m_hwnd, msg, wParam, lParam);
}
