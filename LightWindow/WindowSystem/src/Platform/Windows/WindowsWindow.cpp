#include "../../../../WindowSystem/include/WindowSystem/Events/Event.h"
#include "../../../../WindowSystem/include/WindowSystem/Events/KeyEvent.h"
#include "../../../../WindowSystem/include/WindowSystem/Events/MouseEvent.h"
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

WindowSystem::WindowsWindow::WindowsWindow(const WindowProps& props)
	: m_hwnd(nullptr), m_shouldClose(false) 
{
	m_props = props;
	Init(props);
}

void WindowSystem::WindowsWindow::PollEvents()
{
	MSG msg;
	while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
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
	wc.style = 0;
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
	case WM_DESTROY: {
		m_shouldClose = true;
		PostQuitMessage(0);
		return 0;
	}
	case WM_KEYDOWN: {
		WindowSystem::Event::KeyPressedEvent keyPresedEvent(static_cast<int>(wParam));
		m_eventCallback(keyPresedEvent);
		return 0;
	}
	case WM_KEYUP: {
		WindowSystem::Event::KeyReleasedEvent keyReleasedEvent(static_cast<int>(wParam));
		m_eventCallback(keyReleasedEvent);
		return 0;
	}
	case WM_MOUSEMOVE: {
		WindowSystem::Event::MouseMovedEvent mouseMovedEvent((short)LOWORD(lParam), (short)HIWORD(lParam));
		m_eventCallback(mouseMovedEvent);
		return 0;
	}
	}

	return DefWindowProc(m_hwnd, msg, wParam, lParam);
}
