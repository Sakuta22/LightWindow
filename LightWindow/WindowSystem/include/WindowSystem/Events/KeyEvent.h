#pragma once
#include "Event.h"

namespace WindowSystem {

namespace Event {

// EventType::KeyPressed
class KeyPressedEvent : public Event {
public:
	KeyPressedEvent(int keyCode)
		: m_keyCode(keyCode) {
	}

	static Type GetStaticType() { return Type::KeyPressed; }
	Type GetType() const override { return GetStaticType(); }

	int GetKeyCode() const { return m_keyCode; }

private:
	int m_keyCode;
};

// EventType::KeyReleased
class KeyReleasedEvent : public Event {
public:
	KeyReleasedEvent(int keyCode)
		: m_keyCode(keyCode) {
	}

	static Type GetStaticType() { return Type::KeyReleased; }
	Type GetType() const override { return GetStaticType(); }

	int GetKeyCode() const { return m_keyCode; }

private:
	int m_keyCode;
};

// EventType::KeyTyped
class KeyTypedEvent : public Event {
public:
	KeyTypedEvent(wchar_t keyCharacter)
		: m_keyCharacter(keyCharacter) {
	}

	static Type GetStaticType() { return Type::KeyTyped; }
	Type GetType() const override { return GetStaticType(); }

	wchar_t GetKeyCharacter() const { return m_keyCharacter; }

private:
	wchar_t m_keyCharacter;
};

} // ::Event

} // ::WindowSystem
