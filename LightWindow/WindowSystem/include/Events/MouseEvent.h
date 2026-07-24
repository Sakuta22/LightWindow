#pragma once
#include "Event.h"

namespace ws {

	// EventType::MouseMoved
	class MouseMovedEvent : public Event {
	public:
		MouseMovedEvent(int x, int y)
			: mousePosition(x, y) {
		}

		static EventType GetStaticType() { return EventType::MouseMoved; }
		EventType GetType() const override { return this->GetStaticType(); }

		int GetPositionX() const { return this->mousePosition.x; }
		int GetPositionY() const { return this->mousePosition.y; }

	private:
		struct Position {
			int x, y;

			Position(int x, int y)
				: x(x), y(y) {
			}
		};

		Position mousePosition;
	};

} // namespace ws
