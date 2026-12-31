#include "KeyMapUnit.h"
#include "MomoWindowsOrLinux.h"
#include <cstring>

namespace KeyMapUnitNameSpace
{
	constexpr const char* const KeyNameQueryList[/*54*/] =
	{
		"Tab", "CapsLock", "Esc", "Space", "Backspace", "Enter",
		"Shift", "Ctrl",  "Alt", "LeftShift", "LeftCtrl", "LeftAlt", "RightShift", "RightCtrl", "RightAlt",
		"F1", "F2", "F3", "F4", "F5", "F6", "F7", "F8", "F9", "F10", "F11", "F12",
		"PrintScreen", "ScrollLock", "Pause", "Insert", "Delete", "Home", "End", "PageUp", "PageDown",
		"Up", "Left", "Down", "Right", "NumLock", "Num.", "Num/", "Num-",
		"Num0", "Num1", "Num2", "Num3", "Num4",	"Num5", "Num6", "Num7", "Num8", "Num9"
	};
	constexpr const int KeyCodeQueryList[/*54*/] =
	{
		VK_TAB, VK_CAPITAL, VK_ESCAPE, VK_SPACE, VK_BACK, VK_RETURN,
		VK_SHIFT, VK_CONTROL, VK_MENU, VK_LSHIFT, VK_LCONTROL, VK_LMENU, VK_RSHIFT, VK_RCONTROL, VK_RMENU,
		VK_F1, VK_F2, VK_F3, VK_F4, VK_F5, VK_F6, VK_F7, VK_F8, VK_F9, VK_F10, VK_F11, VK_F12,
		VK_SNAPSHOT, VK_SCROLL, VK_PAUSE, VK_INSERT, VK_DELETE, VK_HOME, VK_END, VK_PRIOR, VK_NEXT,
		VK_UP, VK_LEFT, VK_DOWN, VK_RIGHT, VK_NUMLOCK, VK_DECIMAL, VK_DIVIDE, VK_SUBTRACT,
		VK_NUMPAD0, VK_NUMPAD1, VK_NUMPAD2, VK_NUMPAD3, VK_NUMPAD4,	VK_NUMPAD5, VK_NUMPAD6, VK_NUMPAD7, VK_NUMPAD8, VK_NUMPAD9
	};

	static_assert(sizeof(KeyCodeQueryList) / sizeof(KeyCodeQueryList[0]) == sizeof(KeyNameQueryList) / sizeof(KeyNameQueryList[0]),
		"KeyCodeQueryList[A], KeyCodeQueryList[B], A == B : false");
};
using namespace KeyMapUnitNameSpace;

KeyMapUnit::BreakWatcher KeyMapUnit::GlobalBreakWatcher = nullptr;

bool KeyMapUnit::queryKeyName(int keycode, char* buffer)
{
	if (keycode != 0)
	{
		if ((keycode >= 'A' && keycode <= 'Z') || (keycode >= '0' && keycode <= '9'))
		{
			buffer[0] = (char)keycode;
			buffer[1] = 0;
			return true;
		}
		else if ((keycode >= VK_OEM_1 && keycode <= VK_OEM_102 + 2)
			|| (keycode >= VK_MULTIPLY && keycode <= VK_SUBTRACT))
		{
			buffer[0] = (char)MapVirtualKeyA((UINT)keycode, MAPVK_VK_TO_CHAR);
			buffer[1] = 0;
			return true;
		}
		for (size_t i = 0; i < sizeof(KeyCodeQueryList) / sizeof(KeyCodeQueryList[0]); i++)
		{
			if (keycode == KeyCodeQueryList[i])
			{
			#ifdef _WIN32
			#pragma warning(disable:4996)
				strcpy(buffer, KeyNameQueryList[i]);
			#pragma warning(default:4996)
			#else 
				strcpy(buffer, KeyNameQueryList[i]);
			#endif
				return true;
			}
		}
	}
	buffer[0] = 0;
	return false;
}

int KeyMapUnit::queryKeyCode(const char* keyname)
{
	if (keyname != nullptr)
	{
		auto len = strnlen(keyname, 2);
		if (len == 1)
		{
			if (keyname[0] == '*') return VK_MULTIPLY;
			else if (keyname[0] == '+') return VK_ADD;
			else if (keyname[0] == '-') return VK_SUBTRACT;
			else return 0xff & VkKeyScanA(keyname[0]);
		}
		for (size_t i = 0; i < sizeof(KeyNameQueryList) / sizeof(KeyNameQueryList[0]); i++)
		{
			if (_stricmp(KeyNameQueryList[i], keyname) == 0) return KeyCodeQueryList[i];
		}
	}
	return 0;
}

KeyMapUnit::BreakWatcher KeyMapUnit::getBreakWatcher() 
{ 
	return GlobalBreakWatcher; 
}

KeyMapUnit::BreakWatcher KeyMapUnit::setBreakWatcher(BreakWatcher watcher)
{
	BreakWatcher oldwatcher = GlobalBreakWatcher;
	GlobalBreakWatcher = watcher;
	return oldwatcher;
}

KeyMapUnit::KeyMapUnit(int hotkey)
{
	this->DetectedKeyCode = hotkey;
	LastKeyState = this->isKeyPressed();
}

KeyMapUnit::~KeyMapUnit() {}

unsigned int KeyMapUnit::getSpecificFeatures() { return 0; }

const char* KeyMapUnit::getBasicSpecificName() { return ""; }

bool KeyMapUnit::isKeyPressed()
{
	if (DetectedKeyCode != 0) return GetAsyncKeyState(DetectedKeyCode) < 0;
	else return false;
}

bool KeyMapUnit::isOtherKeyPressed(int whatkey)
{
	if (whatkey != 0) return GetAsyncKeyState(whatkey) < 0;
	else return false;
}

std::string KeyMapUnit::toString()
{
	char keyname[KeyNameBufferSize];
	if (queryKeyName(DetectedKeyCode, keyname))
	{
		return std::string(keyname).append(TokenSeparatorOutput).append(this->toStringWithoutKeyname());
	}
	else return this->toStringWithoutKeyname();
}

std::string KeyMapUnit::toStringWithoutKeyname()
{
	return this->getBasicSpecificName();
}

int KeyMapUnit::updateResponses()
{
	int delay = 0;
	bool state = isKeyPressed();
	if (state) delay = whenKeyDown(state != this->LastKeyState);
	else delay = whenKeyUp(state != this->LastKeyState);
	this->LastKeyState = state;
	return delay;
}

int KeyMapUnit::whenKeyDown(bool) 
{
	return 0; 
}

int KeyMapUnit::whenKeyUp(bool) 
{ 
	return 0;
}
