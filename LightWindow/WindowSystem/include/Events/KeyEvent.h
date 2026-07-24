#pragma once
#include "Event.h"

namespace ws {

	// EventType::KeyPressed
	class KeyPressedEvent : public Event {
	public:
		KeyPressedEvent(int keyCode)
			: keyCode(keyCode) {
		}

		static EventType GetStaticType() { return EventType::KeyPressed; }
		EventType GetType() const override { return this->GetStaticType(); }

		int GetKeyCode() const { return this->keyCode; }

	private:
		int keyCode;
	};

	// EventType::KeyReleased
	class KeyReleasedEvent : public Event {
	public:
		KeyReleasedEvent(int keyCode)
			: keyCode(keyCode) {
		}

		static EventType GetStaticType() { return EventType::KeyReleased; }
		EventType GetType() const override { return this->GetStaticType(); }

		int GetKeyCode() const { return this->keyCode; }

	private:
		int keyCode;
	};

	// EventType::KeyTyped
	class KeyTypedEvent : public Event {
	public:
		KeyTypedEvent(wchar_t keyCharacter)
			: keyCharacter(keyCharacter) {
		}

		static EventType GetStaticType() { return EventType::KeyTyped; }
		EventType GetType() const override { return this->GetStaticType(); }

		wchar_t GetKeyCharacter() const { return this->keyCharacter; }

	private:
		wchar_t keyCharacter;
	};

} // namespace ws
