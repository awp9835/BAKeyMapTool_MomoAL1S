#pragma once
#include "KeyMapUnit.h"
#include <vector>
#include <stack>
#include <cstdint>

constexpr const char* const MouseButtonLeadToken[4] = { "", "Left", "Middle", "Right"};
constexpr const char* const KeyClickButtonLeadToken[4] = { "Key", "KeyLeft", "KeyMiddle", "KeyRight"};

enum MouseButtonSubTypeEnum { MainButton = 0, LeftButton = 1, MiddleButton = 2, RightButton = 3};

class KeyPressMapUnit : public KeyMapUnit
{
public:
	static constexpr auto BasicSpecificName = "KeyPress";
	static constexpr auto BasicSpecificFeatures = Features_Keyboard;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
public:
	int PressedKeyCode;
	KeyPressMapUnit(int hotkey, int presskey);
	virtual int whenKeyDown(bool statechange) override;
	virtual int whenKeyUp(bool statechange) override;
	virtual std::string toStringWithoutKeyname() override;
};

class KeyDownMapUnit : public KeyPressMapUnit
{
public:
	static constexpr auto BasicSpecificName = "KeyDown";
	static constexpr auto BasicSpecificFeatures = Features_Keyboard;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
public:
	KeyDownMapUnit(int hotkey, int presskey);
	virtual int whenKeyDown(bool statechange) override;
	virtual int whenKeyUp(bool statechange) override;
};

class KeyUpMapUnit : public KeyPressMapUnit
{
public:
	static constexpr auto BasicSpecificName = "KeyUp";
	static constexpr auto BasicSpecificFeatures = Features_Keyboard;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
public:
	KeyUpMapUnit(int hotkey, int presskey);
	virtual int whenKeyDown(bool statechange) override;
	virtual int whenKeyUp(bool statechange) override;
};

class MouseClickMapUnit : public KeyMapUnit
{
public:
	static constexpr auto BasicSpecificName = "Click";
	static constexpr auto BasicSpecificFeatures = Features_MouseButton;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
public:
	MouseButtonSubTypeEnum SubType;
	int PressedKeyCode; //0: no key pressed before
	//combined KeyClick
	MouseClickMapUnit(int hotkey, MouseButtonSubTypeEnum subtype, int presskey);
	virtual int whenKeyDown(bool statechange) override;
	virtual std::string toStringWithoutKeyname() override;
};

class MousePressMapUnit : public MouseClickMapUnit
{
public:
	static constexpr auto BasicSpecificName = "Press";
	static constexpr auto BasicSpecificFeatures = Features_MouseButton;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
public:
	MousePressMapUnit(int hotkey, MouseButtonSubTypeEnum subtype, int presskey);
	virtual int whenKeyDown(bool statechange) override;
	virtual int whenKeyUp(bool statechange) override;
};

class MouseDownMapUnit : public MouseClickMapUnit
{
public:
	static constexpr auto BasicSpecificName = "Down";
	static constexpr auto BasicSpecificFeatures = Features_MouseButton;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
public:
	MouseDownMapUnit(int hotkey, MouseButtonSubTypeEnum subtype, int presskey);
	virtual int whenKeyDown(bool statechange) override;
	virtual int whenKeyUp(bool statechange) override;
};

class MouseUpMapUnit : public MouseClickMapUnit
{
public:
	static constexpr auto BasicSpecificName = "Up";
	static constexpr auto BasicSpecificFeatures = Features_MouseButton;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
public:
	MouseUpMapUnit(int hotkey, MouseButtonSubTypeEnum subtype, int presskey);
	virtual int whenKeyDown(bool statechange) override;
	virtual int whenKeyUp(bool statechange) override;
};

class MouseMoveMapUnit : public KeyMapUnit
{
public:
	static constexpr auto BasicSpecificName = "MoveTo";
	static constexpr auto BasicSpecificFeatures = Features_Move;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
public:
	double X, Y;
	MouseMoveMapUnit(int hotkey, double x, double y);
	virtual int whenKeyDown(bool statechange) override;
	virtual std::string toStringWithoutKeyname() override;
};

class MouseClickAtMapUnit : public MouseMoveMapUnit
{
public:
	static constexpr auto BasicSpecificName = "ClickAt";
	static constexpr auto CombinedRestoreName = "ClickAtRestore";
	static constexpr auto BasicSpecificFeatures = Features_Move | Features_MouseButton;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
	virtual const char* getCombinedRestoreName();
public:
	MouseButtonSubTypeEnum SubType;
	int PressedKeyCode; // 0: nokey press before 
	int RestoreInterval; // >= 0: restore after some minute; < 0: not restore
	//combined ClickAtRestore, KeyClickAt, KeyClickAtRestore
	MouseClickAtMapUnit(int hotkey, double x, double y, MouseButtonSubTypeEnum subtype, int restoreitv, int presskey);
	virtual int whenKeyDown(bool statechange) override;
	virtual std::string toStringWithoutKeyname() override;
};

class MousePressAtMapUnit : public MouseClickAtMapUnit
{
public:
	static constexpr auto BasicSpecificName = "PressAt";
	static constexpr auto CombinedRestoreName = "PressAtRestore";
	static constexpr auto BasicSpecificFeatures = Features_Move | Features_MouseButton;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
	virtual const char* getCombinedRestoreName() override;
protected:
	double RestoreX, RestoreY;
public:
	//combined PressAtRestore
	MousePressAtMapUnit(int hotkey, double x, double y, MouseButtonSubTypeEnum subtype, int restoreitv, int presskey);
	virtual int whenKeyDown(bool statechange) override;
	virtual int whenKeyUp(bool statechange) override;
};

class MouseSwipeToMapUnit : public MouseClickAtMapUnit
{
public:
	static constexpr auto BasicSpecificName = "SwipeTo";
	static constexpr auto CombinedRestoreName = "SwipeToRestore";
	static constexpr auto BasicSpecificFeatures = Features_MouseButton | Features_Move | Features_Delay;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
	virtual const char* getCombinedRestoreName() override;
public:
	int SwipeInterval;
	//combined SwipeToRestore
	MouseSwipeToMapUnit(int hotkey, double x, double y, MouseButtonSubTypeEnum subtype, int swinterval, int restoreitv);
	virtual int whenKeyDown(bool statechange) override;
	virtual std::string toStringWithoutKeyname() override;
};

class MouseSwipeFromMapUnit : public MouseSwipeToMapUnit
{
public:
	static constexpr auto BasicSpecificName = "SwipeFrom";
	static constexpr auto BasicSpecificFeatures = Features_Move | Features_MouseButton | Features_Delay | Features_Restore;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
public:
	MouseSwipeFromMapUnit(int hotkey, double x, double y, MouseButtonSubTypeEnum subtype, int swinterval);
	virtual int whenKeyDown(bool statechange) override;
};

class MouseSwipeBetweenMapUnit : public MouseSwipeToMapUnit
{
public:
	static constexpr auto BasicSpecificName = "SwipeBetween";
	static constexpr auto CombinedRestoreName = "SwipeBetweenRestore";
	static constexpr auto BasicSpecificFeatures = Features_MouseButton | Features_Move | Features_Delay;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
	virtual const char* getCombinedRestoreName() override;
public:
	double XFrom, YFrom;
	//combined SwipeBetweenRestore
	MouseSwipeBetweenMapUnit(int hotkey, double x1, double y1, double x2, double y2, 
		/*param*/ MouseButtonSubTypeEnum subtime, int swinterval, int restoreitv);
	virtual int whenKeyDown(bool statechange) override;
	virtual std::string toStringWithoutKeyname() override;
};

class WheelScrollMapUnit : public KeyMapUnit
{
public:
	static constexpr auto BasicSpecificName = "WheelScroll";
	static constexpr auto BasicSpecificFeatures = Features_Move;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
public:
	int ScrollTimems;
	WheelScrollMapUnit(int hotkey, int scrolltimes);
	virtual int whenKeyDown(bool statechange) override;
	virtual std::string toStringWithoutKeyname() override;
};

class LongPressMashMapUnit : public KeyMapUnit
{
protected:
	KeyMapUnit* SubMapUnit;
public:
	static constexpr auto BasicSpecificName = "LongPressMash";
	static constexpr auto BasicSpecificFeatures = Features_AutoUntilRelease;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
public:
	int MashInterval, MaxTimes, MashCounter;
	LongPressMashMapUnit(KeyMapUnit* takeover, int mashinterval, int maxtimes = -1);
	virtual ~LongPressMashMapUnit();
	virtual int whenKeyDown(bool statechange) override;
	virtual int whenKeyUp(bool statechange) override;
	virtual std::string toStringWithoutKeyname() override;
	void changeSubMapUnit(KeyMapUnit* takeover);
};

class AutoMashMapUnit : public LongPressMashMapUnit
{
public:
	static constexpr auto BasicSpecificName = "Mash";
	static constexpr auto BasicSpecificFeatures = Features_Automatic | (LongPressMashMapUnit::BasicSpecificFeatures - Features_AutoUntilRelease);
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
public:
	AutoMashMapUnit(KeyMapUnit* takeover, int msinterval, int maxtimes = 1);
	virtual int whenKeyDown(bool statechange) override;
	virtual int whenKeyUp(bool statechange) override;;
};

class PressHoldMacroMapUnit : public KeyMapUnit
{
protected:
	std::stack<size_t> LoopStartLine;
	size_t CurrentMacroLine;
	std::vector<KeyMapUnit*> SubMapUnits;
public:
	static constexpr auto BasicSpecificName = "LongPressMacro";
	static constexpr auto EndMacroToken = "EndMacro";
	static constexpr auto BasicSpecificFeatures = Features_Keyboard | Features_Move 
		| Features_MouseButton | Features_Delay | Features_AutoUntilRelease;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
public:
	PressHoldMacroMapUnit(int hotkey);
	PressHoldMacroMapUnit(int hotkey, std::vector<KeyMapUnit*>& takeover);
	void addNextMapUnit(KeyMapUnit* takeover);
	void addMultipleMapUnit(const std::vector<KeyMapUnit*>& takeover);
	virtual ~PressHoldMacroMapUnit();
	virtual int whenKeyDown(bool statechange) override;
	virtual int whenKeyUp(bool statechange) override;
	virtual std::string toStringWithoutKeyname() override;
};

class AutoMacroMapUnit : public PressHoldMacroMapUnit
{
public:
	static constexpr auto BasicSpecificName = "Macro";
	static constexpr auto BasicSpecificFeatures = Features_Automatic | (PressHoldMacroMapUnit::BasicSpecificFeatures - Features_AutoUntilRelease);
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
public:
	AutoMacroMapUnit(int hotkey);
	AutoMacroMapUnit(int hotkey, std::vector<KeyMapUnit*>& takeover);
	virtual int whenKeyDown(bool statechange) override;
	virtual int whenKeyUp(bool statechange) override;
};

class SleepMapUnit : public KeyMapUnit
{
public:
	static constexpr auto BasicSpecificName = "Sleep";
	static constexpr auto BasicSpecificFeatures = Features_Delay;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
public:
	int DelayTimeMill;
	SleepMapUnit(int delayms);
	SleepMapUnit(int hotkey, int delayms);
	virtual int whenKeyDown(bool statechange) override;
	virtual std::string toStringWithoutKeyname() override;
};

class CursorSave : public KeyMapUnit
{
protected:
	CursorSave* Redirection;
	double X, Y;
	bool GetPosSucceedFlag;
	static double GlobalX, GlobalY;
	friend class CursorLoad;
public:
	static constexpr auto BasicSpecificName = "CursorSave";
	static constexpr auto BasicSpecificFeatures = 0;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
public:
	CursorSave(CursorSave* redirectto = nullptr);
	CursorSave(int hotkey, CursorSave* redirectto);
	CursorSave* getActualObject();
	virtual int whenKeyDown(bool statechange) override;
};

class CursorLoad : public KeyMapUnit
{
protected:
	CursorSave* MatchedCursorSave;
public:
	static constexpr auto BasicSpecificName = "CursorLoad";
	static constexpr auto BasicSpecificFeatures = Features_Move;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
public:
	CursorLoad(CursorSave* matched = nullptr);
	CursorLoad(int hotkey, CursorSave* matched);
	void setMatchedObject(CursorSave* matched = nullptr);
	virtual int whenKeyDown(bool statechange) override;
};

class MacroLoopStart : public KeyMapUnit
{
protected:
	int MaxLoopTimes, LoopCounter;
public:
	static constexpr auto BasicSpecificName = "LoopStart";
	static constexpr auto BasicSpecificFeatures = Features_LoopStart;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
public:
	MacroLoopStart(int looptimes = -1); //-1 is unlimited
	virtual int whenKeyDown(bool statechange) override; //set LoopCounter = 0 if statechange, then return lefttimes;
	virtual int whenKeyUp(bool statechange) override; //LoopCounter++ if statechange, then return lefttimes.
	virtual std::string toStringWithoutKeyname() override;
};

class MacroLoopEnd : public KeyMapUnit
{
public:
	static constexpr auto BasicSpecificName = "LoopEnd";
	static constexpr auto BasicSpecificFeatures = Features_LoopEnd;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
public:
	MacroLoopEnd();
};

class KeyHoldMapUnit : public KeyPressMapUnit
{
public:
	static constexpr auto BasicSpecificName = "KeyHold";
	static constexpr auto BasicSpecificFeatures = Features_Keyboard | Features_Delay;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
public:
	int HoldTimems;
	KeyHoldMapUnit(int hotkey, int presskey, int holdtimems);
	virtual int whenKeyDown(bool statechange) override;
	virtual int whenKeyUp(bool statechange) override;
	virtual std::string toStringWithoutKeyname() override;
};

class MouseHoldMapUnit : public MousePressMapUnit
{
public:
	static constexpr auto BasicSpecificName = "Hold";
	static constexpr auto BasicSpecificFeatures = Features_MouseButton | Features_Delay;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
public:
	int HoldTimems;
	MouseHoldMapUnit(int hotkey, int holdtimems, MouseButtonSubTypeEnum subtype, int presskey);
	virtual int whenKeyDown(bool statechange) override;
	virtual int whenKeyUp(bool statechange) override;
	virtual std::string toStringWithoutKeyname() override;
};

class TimerStart : public KeyMapUnit
{
protected:
	TimerStart* Redirection;
	int64_t TimeStamp;
	static int64_t GlobalTimeStamp;
	friend class TimerBlock;
public:
	static constexpr auto BasicSpecificName = "TimerStart";
	static constexpr auto BasicSpecificFeatures = 0;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
public:
	TimerStart(TimerStart* redirectto = nullptr);
	TimerStart(int hotkey, TimerStart* redirectto);
	TimerStart* getActualObject();
	virtual int whenKeyDown(bool statechange) override;
};

class TimerBlock : public KeyMapUnit
{
protected:
	TimerStart* MatchedTimerStart;
	int64_t WaitTimerMicro;
public:
	static constexpr auto BasicSpecificName = "TimerBlock";
	static constexpr auto BasicSpecificFeatures = Features_Delay;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
public:
	TimerBlock(int waitms, TimerStart* matched = nullptr);
	TimerBlock(int hotkey, int waitms, TimerStart* matched);
	void setMatchedObject(TimerStart* matched = nullptr);
	virtual int whenKeyDown(bool statechange) override;
	virtual std::string toStringWithoutKeyname() override;
};

class MacroLoopUntilRelease : public MacroLoopEnd
{
public:
	static constexpr auto BasicSpecificName = "LoopUntilRelease";
	static constexpr auto BasicSpecificFeatures = MacroLoopEnd::BasicSpecificFeatures | Features_AutoUntilRelease;
	virtual unsigned int getSpecificFeatures() override;
	virtual const char* getBasicSpecificName() override;
public:
	MacroLoopUntilRelease();
};