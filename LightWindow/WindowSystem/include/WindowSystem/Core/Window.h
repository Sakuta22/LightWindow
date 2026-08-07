#pragma once
#include <memory>
#include <functional>
#include "WindowProps/WindowProps.h"

// Forward Declaration
namespace WindowSystem {
namespace Event {
class Event;
} // ::Event
} // ::WindowSystem

namespace WindowSystem {

class Window {
public:
	using EventCallbackFn = std::function<void(Event::Event&)>;

	virtual ~Window() = default;

	static std::unique_ptr<Window> Create(const WindowProps& props = {});

	virtual void PollEvents() = 0;

	virtual WindowProps GetProps() const = 0;
	// seters

	virtual void* GetWindowHandle() const = 0;

	virtual void GetWindowRect(int &width, int &height) const = 0;
	virtual int  GetWindowWidth()  const = 0;
	virtual int  GetWindowHeight() const = 0;

	virtual void GetClientRect(int& width, int& height) const = 0;
	virtual int  GetClientWidth()  const = 0;
	virtual int  GetClientHeight() const = 0;

	//virtual WindowStyle GetStyle() const = 0;
	virtual void		SetStyle(WindowStyle newStyle) = 0;

	virtual void		SetWindowMode(WindowMode windowMode) = 0;
	//virtual WindowMode	GetWindowMode() = 0;
	
	virtual void Minimize() = 0;
	virtual void Maximize() = 0;
	virtual void Restore() = 0;

	virtual void Show() = 0;
	virtual void Hide() = 0;

	virtual void SetTitle(const std::string& title) = 0;

	virtual void SetEventCallback(const EventCallbackFn& callback) = 0;

	//virtual void* GetNativeHandle() const = 0;

	virtual bool ShouldClose() const = 0;

	virtual void Close() = 0;
};

} // ::WindowSystem