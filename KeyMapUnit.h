#pragma once
#include <string>

class KeyMapUnit
{
public:	
	typedef bool (*BreakWatcher)(void);
	static constexpr const char* TokenSeparatorOutput = ": ";
	static constexpr const char* ArraySeparatorOutput = ", ";
	static constexpr const char* Token_Set = "Set";

	static constexpr unsigned int KeyNameBufferSize = 0x20;
	static constexpr unsigned int Features_Keyboard = 1 << 4;
	static constexpr unsigned int Features_MouseButton = 1 << 5;
	static constexpr unsigned int Features_Move = 1 << 6;
	static constexpr unsigned int Features_Restore = 1 << 7;
	static constexpr unsigned int Features_Delay = 1 << 8;
	static constexpr unsigned int Features_Automatic = 1 << 10;
	static constexpr unsigned int Features_AutoUntilRelease = 1 << 11;
	static constexpr unsigned int Features_LoopStart = 1 << 12;
	static constexpr unsigned int Features_LoopEnd = 1 << 13;
public:
	int DetectedKeyCode;
protected:
	static BreakWatcher GlobalBreakWatcher;
	bool LastKeyState;
public:
	static bool queryKeyName(int keycode, char* buffer);
	static int queryKeyCode(const char* keyname);
	static BreakWatcher getBreakWatcher();
	static BreakWatcher setBreakWatcher(BreakWatcher watcher);
	
	KeyMapUnit(int hotkey = 0);
	virtual ~KeyMapUnit();
	virtual bool isKeyPressed();
	virtual bool isOtherKeyPressed(int whatkey);
	virtual std::string toString();
	virtual std::string toStringWithoutKeyname();
	virtual int updateResponses();
	virtual int whenKeyDown(bool statechange);
	virtual int whenKeyUp(bool statechange);
	virtual unsigned int getSpecificFeatures();
	virtual const char* getBasicSpecificName();
};
