#pragma once
#include "Event.h"

namespace WindowSystem {

namespace Event {

// EventType::MouseMoved
class MouseMovedEvent : public Event {
public:
	MouseMovedEvent(int x, int y)
		: m_x(x), m_y(y) {
	}

	static Type GetStaticType() { return Type::MouseMoved; }
	Type GetType() const override { return GetStaticType(); }

	int GetPositionX() const { return m_x; }
	int GetPositionY() const { return m_y; }

private:
	int m_x, m_y;
};

} // ::Event

} // ::WindowSystem
