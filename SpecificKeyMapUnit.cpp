#include "SpecificKeyMapUnit.h"
#include "KeyMouseInput.h"
#include "MomoSleepTools.h"
#include <sstream>
#include <iostream>
#include <cstring>
#include <cmath>
#include <iomanip>

using namespace DefaultKeyMouseInput;
using namespace MomoSleepTools;

inline static void MouseDownWithSubtype(MouseButtonSubTypeEnum subtype)
{
	switch (subtype)
	{
	case MainButton: 
	case LeftButton: MouseLeftDown(); break;
	case MiddleButton: MouseMiddleDown(); break;
	case RightButton: MouseRightDown(); break;
	default: break;
	}
}
inline static void MouseUpWithSubtype(MouseButtonSubTypeEnum subtype)
{
	switch (subtype)
	{
	case MainButton: 
	case LeftButton: MouseLeftUp(); break;
	case MiddleButton: MouseMiddleUp(); break;
	case RightButton: MouseRightUp(); break;
	default: break;
	}
}
inline static void MouseClickWithSubtype(MouseButtonSubTypeEnum subtype)
{
	switch (subtype)
	{
	case MainButton: 
	case LeftButton: MouseLeftClick(); break;
	case MiddleButton: MouseMiddleClick(); break;
	case RightButton: MouseRightClick(); break;
	default: break;
	}
}

KeyPressMapUnit::KeyPressMapUnit(int hotkey, int presskey)
	: KeyMapUnit(hotkey)
{
	this->PressedKeyCode = presskey;
}

unsigned int KeyPressMapUnit::getSpecificFeatures()
{
	return BasicSpecificFeatures;
}

const char* KeyPressMapUnit::getBasicSpecificName() 
{ 
	return BasicSpecificName; 
}

int KeyPressMapUnit::whenKeyDown(bool statechange)
{
	if (statechange) KeyDown(PressedKeyCode);
	return 0;
}

int KeyPressMapUnit::whenKeyUp(bool statechange)
{
	if (statechange) KeyUp(PressedKeyCode);
	return 0;
}

std::string KeyPressMapUnit::toStringWithoutKeyname()
{
	char keyname[KeyNameBufferSize];
	std::string str{this->getBasicSpecificName()};
	if (queryKeyName(PressedKeyCode, keyname)) str.append(TokenSeparatorOutput).append(keyname);
	return str;
}

KeyDownMapUnit::KeyDownMapUnit(int hotkey, int presskey)
	: KeyPressMapUnit(hotkey, presskey) {}

unsigned int KeyDownMapUnit::getSpecificFeatures()
{
	return BasicSpecificFeatures;
}

const char* KeyDownMapUnit::getBasicSpecificName()
{
	return BasicSpecificName;
}

int KeyDownMapUnit::whenKeyDown(bool statechange)
{
	if (statechange) KeyDown(PressedKeyCode);
	return 0;
}

int KeyDownMapUnit::whenKeyUp(bool)
{
	return 0;
}

KeyUpMapUnit::KeyUpMapUnit(int hotkey, int presskey)
	: KeyPressMapUnit(hotkey, presskey) {
}

unsigned int KeyUpMapUnit::getSpecificFeatures()
{
	return BasicSpecificFeatures;
}

const char* KeyUpMapUnit::getBasicSpecificName()
{
	return BasicSpecificName;
}

int KeyUpMapUnit::whenKeyDown(bool statechange)
{
	if (statechange) KeyUp(PressedKeyCode);
	return 0;
}

int KeyUpMapUnit::whenKeyUp(bool)
{
	return 0;
}

MouseClickMapUnit::MouseClickMapUnit(int hotkey, MouseButtonSubTypeEnum subtype, int presscode)
	: KeyMapUnit(hotkey)
{
	this->SubType = subtype;
	this->PressedKeyCode = presscode;
}

unsigned int MouseClickMapUnit::getSpecificFeatures()
{
	return BasicSpecificFeatures;
}

const char* MouseClickMapUnit::getBasicSpecificName()
{
	return BasicSpecificName;
}

int MouseClickMapUnit::whenKeyDown(bool statechange)
{
	if (statechange)
	{
		if (PressedKeyCode != 0) KeyStrike(PressedKeyCode);
		MouseClickWithSubtype(SubType);
	}
	return 0;
}

std::string MouseClickMapUnit::toStringWithoutKeyname()
{
	std::ostringstream ostrs;
	char keyname[KeyNameBufferSize];
	bool keyclick = PressedKeyCode != 0 && queryKeyName(PressedKeyCode, keyname);
	if (keyclick) ostrs << KeyClickButtonLeadToken[SubType];
	else ostrs << MouseButtonLeadToken[SubType];
	ostrs<< this->getBasicSpecificName();
	if (keyclick) ostrs << TokenSeparatorOutput << keyname;
	return ostrs.str();
}

MousePressMapUnit::MousePressMapUnit(int hotkey, MouseButtonSubTypeEnum subtype, int presskey) 
	: MouseClickMapUnit(hotkey, subtype, presskey){}

unsigned int MousePressMapUnit::getSpecificFeatures()
{
	return BasicSpecificFeatures;
}

const char* MousePressMapUnit::getBasicSpecificName()
{
	return BasicSpecificName;
}

int MousePressMapUnit::whenKeyDown(bool statechange)
{
	if (statechange)
	{
		if (PressedKeyCode != 0) KeyStrike(PressedKeyCode);
		MouseDownWithSubtype(SubType);
	}
	return 0;
}

int MousePressMapUnit::whenKeyUp(bool statechange)
{
	if (statechange) MouseUpWithSubtype(SubType);
	return 0;
}

MouseDownMapUnit::MouseDownMapUnit(int hotkey, MouseButtonSubTypeEnum subtype, int presskey)
	: MouseClickMapUnit(hotkey, subtype, presskey) {}

unsigned int MouseDownMapUnit::getSpecificFeatures()
{
	return BasicSpecificFeatures;
}

const char* MouseDownMapUnit::getBasicSpecificName()
{
	return BasicSpecificName;
}

int MouseDownMapUnit::whenKeyDown(bool statechange)
{
	if (statechange)
	{
		if (PressedKeyCode != 0) KeyStrike(PressedKeyCode);
		MouseDownWithSubtype(SubType);
	}
	return 0;
}

int MouseDownMapUnit::whenKeyUp(bool)
{
	return 0;
}


MouseUpMapUnit::MouseUpMapUnit(int hotkey, MouseButtonSubTypeEnum subtype, int presskey)
	: MouseClickMapUnit(hotkey, subtype, presskey) {}

unsigned int MouseUpMapUnit::getSpecificFeatures()
{
	return BasicSpecificFeatures;
}

const char* MouseUpMapUnit::getBasicSpecificName()
{
	return BasicSpecificName;
}

int MouseUpMapUnit::whenKeyDown(bool statechange)
{
	if (statechange)
	{
		if (PressedKeyCode != 0) KeyStrike(PressedKeyCode);
		MouseUpWithSubtype(SubType);
	}
	return 0;
}

int MouseUpMapUnit::whenKeyUp(bool)
{
	return 0;
}

MouseMoveMapUnit::MouseMoveMapUnit(int hotkey, double x, double y)
	:KeyMapUnit(hotkey)
{
	this->X = x; this->Y = y;
}

unsigned int MouseMoveMapUnit::getSpecificFeatures()
{
	return BasicSpecificFeatures;
}

const char* MouseMoveMapUnit::getBasicSpecificName()
{
	return BasicSpecificName;
}

int MouseMoveMapUnit::whenKeyDown(bool statechange)
{
	if (statechange) MouseMoveTo(this->X, this->Y);
	return 0;
}

std::string MouseMoveMapUnit::toStringWithoutKeyname()
{
	std::ostringstream ostrs;
	ostrs << this->getBasicSpecificName() << TokenSeparatorOutput << this->X << ArraySeparatorOutput << this->Y; //float output
	return ostrs.str();
}

unsigned int MouseClickAtMapUnit::getSpecificFeatures()
{
	unsigned int feature = BasicSpecificFeatures;
	if (PressedKeyCode != 0) feature |= Features_Keyboard;
	if (RestoreInterval >= 0) feature |= Features_Restore | Features_Delay;
	return BasicSpecificFeatures;
}
const char* MouseClickAtMapUnit::getBasicSpecificName()
{
	return BasicSpecificName;
}

const char* MouseClickAtMapUnit::getCombinedRestoreName()
{
	return CombinedRestoreName;
}

MouseClickAtMapUnit::MouseClickAtMapUnit(int hotkey, double x, double y, MouseButtonSubTypeEnum subtype, int restoreitv, int presskey)
	:MouseMoveMapUnit(hotkey, x, y)
{
	this->SubType = subtype;
	this->RestoreInterval = restoreitv;
	this->PressedKeyCode = presskey;
}

int MouseClickAtMapUnit::whenKeyDown(bool statechange)
{
	if (statechange)
	{
		double oldx = 0, oldy = 0;	
		bool restore = RestoreInterval >= 0 && NoTransformGetPos(&oldx, &oldy);
		if(PressedKeyCode != 0) KeyStrike(PressedKeyCode);
		switch (SubType)
		{
		case 0: case 1: MouseLeftClickAt(this->X, this->Y); break;
		case 2: MouseMiddleClickAt(this->X, this->Y); break;
		case 3: MouseRightClickAt(this->X, this->Y); break;
		default: restore = false;  break;
		}
		if (restore)
		{
			SleepSignedMillis(RestoreInterval);
			NoTransformMoveTo(oldx, oldy);
			return RestoreInterval;
		}
	}
	return 0;
}

std::string MouseClickAtMapUnit::toStringWithoutKeyname()
{
	std::ostringstream ostrs;
	char keyname[KeyNameBufferSize];
	bool keyclick = PressedKeyCode != 0 && queryKeyName(PressedKeyCode, keyname);

	if (keyclick) ostrs << KeyClickButtonLeadToken[SubType];
	else ostrs << MouseButtonLeadToken[SubType];
	if (RestoreInterval >= 0) ostrs << getCombinedRestoreName();
	else ostrs << this->getBasicSpecificName();

	if (keyclick) ostrs << TokenSeparatorOutput << keyname;
	ostrs << TokenSeparatorOutput << this->X << ArraySeparatorOutput << this->Y; //pos
	if (RestoreInterval > 0) ostrs << TokenSeparatorOutput << RestoreInterval;
	return ostrs.str();
}

unsigned int MousePressAtMapUnit::getSpecificFeatures()
{
	if (RestoreInterval >= 0) return BasicSpecificFeatures | Features_Restore | Features_Delay;
	else return BasicSpecificFeatures;
}

const char* MousePressAtMapUnit::getBasicSpecificName()
{
	return BasicSpecificName;
}

const char* MousePressAtMapUnit::getCombinedRestoreName()
{
	return CombinedRestoreName;
}

MousePressAtMapUnit::MousePressAtMapUnit(int hotkey, double x, double y, MouseButtonSubTypeEnum subtype, int restoreitv, int presskey)
	: MouseClickAtMapUnit(hotkey, x, y, subtype, restoreitv, presskey)
{
	this->RestoreX = this->RestoreY = 0;
}

int MousePressAtMapUnit::whenKeyDown(bool statechange)
{
	if (statechange)
	{
		if (RestoreInterval >= 0) NoTransformGetPos(&RestoreX, &RestoreY);
		if (PressedKeyCode != 0) KeyStrike(PressedKeyCode);
		MouseMoveTo(this->X, this->Y);
		MouseDownWithSubtype(SubType);
	}
	return 0;
}

int MousePressAtMapUnit::whenKeyUp(bool statechange)
{
	if (statechange)
	{
		MouseUpWithSubtype(SubType);
		if (RestoreInterval >= 0)
		{
			SleepSignedMillis(RestoreInterval);
			NoTransformMoveTo(this->RestoreX, this->RestoreY);
			return RestoreInterval;
		}
	}
	return 0;
}

MouseSwipeToMapUnit::MouseSwipeToMapUnit(int hotkey, double x, double y, MouseButtonSubTypeEnum subtype, 
	int swinterval, int restoreitv)	:MouseClickAtMapUnit(hotkey, x, y, subtype, restoreitv, 0)
{
	this->SwipeInterval = swinterval;
}

unsigned int MouseSwipeToMapUnit::getSpecificFeatures()
{
	if (RestoreInterval >= 0) return BasicSpecificFeatures | Features_Restore | Features_Delay;
	else return BasicSpecificFeatures;
}

const char* MouseSwipeToMapUnit::getBasicSpecificName()
{
	return BasicSpecificName;
}

const char* MouseSwipeToMapUnit::getCombinedRestoreName()
{
	return CombinedRestoreName;
}

int MouseSwipeToMapUnit::whenKeyDown(bool statechange)
{
	if (statechange)
	{
		double oldx = 0, oldy = 0;
		bool restore = RestoreInterval >= 0 && NoTransformGetPos(&oldx, &oldy);
		MouseDownWithSubtype(SubType);
		SleepSignedMillis(SwipeInterval);
		MouseMoveTo(this->X, this->Y);
		SleepSignedMillis(std::abs(SwipeInterval));
		MouseUpWithSubtype(SubType);
		if (restore)
		{
			SleepSignedMillis(RestoreInterval);
			NoTransformMoveTo(oldx, oldy);
			return RestoreInterval + ((SwipeInterval >= 0) ? 2 * SwipeInterval : -SwipeInterval);
		}
		return ((SwipeInterval >= 0) ? 2 * SwipeInterval : -SwipeInterval);
	}
	else return 0;
}

std::string MouseSwipeToMapUnit::toStringWithoutKeyname()
{
	std::ostringstream ostrs;
	if (RestoreInterval >= 0) ostrs << MouseButtonLeadToken[SubType] << this->getCombinedRestoreName();
	else ostrs << MouseButtonLeadToken[SubType] << this->getBasicSpecificName();
	ostrs << TokenSeparatorOutput << this->X << ArraySeparatorOutput << this->Y; //float output
	ostrs << TokenSeparatorOutput << SwipeInterval;
	if (RestoreInterval >= 0 && RestoreInterval != 0) ostrs << TokenSeparatorOutput << RestoreInterval;
	return ostrs.str();
}

MouseSwipeFromMapUnit::MouseSwipeFromMapUnit(int hotkey, double x, double y, MouseButtonSubTypeEnum subtype, int swinterval)
	:MouseSwipeToMapUnit(hotkey, x, y, subtype, swinterval, -1) {}

unsigned int MouseSwipeFromMapUnit::getSpecificFeatures()
{
	return BasicSpecificFeatures;
}

const char* MouseSwipeFromMapUnit::getBasicSpecificName()
{
	return BasicSpecificName;
}

int MouseSwipeFromMapUnit::whenKeyDown(bool statechange)
{
	if (statechange)
	{
		double oldx = 0, oldy = 0;
		bool restore = NoTransformGetPos(&oldx, &oldy);
		MouseMoveTo(this->X, this->Y);
		MouseDownWithSubtype(SubType);
		SleepSignedMillis(SwipeInterval);
		if (restore)
		{
			NoTransformMoveTo(oldx, oldy);
			SleepSignedMillis(std::abs(SwipeInterval));
		}
		MouseUpWithSubtype(SubType);
		return (((SwipeInterval > 0) ? 1 : 0) + (restore ? 1 : 0)) * std::abs(SwipeInterval);
	}
	return 0;
}

unsigned int MouseSwipeBetweenMapUnit::getSpecificFeatures()
{
	if (RestoreInterval >= 0) return BasicSpecificFeatures | Features_Restore | Features_Delay;
	else return BasicSpecificFeatures;
}

const char* MouseSwipeBetweenMapUnit::getBasicSpecificName()
{
	return BasicSpecificName;
}

const char* MouseSwipeBetweenMapUnit::getCombinedRestoreName()
{
	return CombinedRestoreName;
}

MouseSwipeBetweenMapUnit::MouseSwipeBetweenMapUnit(int hotkey, double x1, double y1, double x2, double y2, MouseButtonSubTypeEnum subtype,
	int swinterval, int restoreitv)	: MouseSwipeToMapUnit(hotkey, x2, y2, subtype, swinterval, restoreitv)
{
		this->XFrom = x1; this->YFrom = y1;
}

int MouseSwipeBetweenMapUnit::whenKeyDown(bool statechange)
{
	if (statechange)
	{
		double oldx = 0, oldy = 0;
		bool restore = RestoreInterval >= 0 && NoTransformGetPos(&oldx, &oldy);
		MouseMoveTo(this->XFrom, this->YFrom);
		MouseDownWithSubtype(SubType);
		SleepSignedMillis(SwipeInterval);
		MouseMoveTo(this->X, this->Y);
		SleepSignedMillis(std::abs(SwipeInterval));
		MouseUpWithSubtype(SubType);
		if (restore)
		{
			SleepSignedMillis(RestoreInterval);
			NoTransformMoveTo(oldx, oldy);
			return RestoreInterval + ((SwipeInterval >= 0) ? 2 * SwipeInterval : -SwipeInterval);
		}
		return (SwipeInterval >= 0) ? 2 * SwipeInterval : -SwipeInterval;
	}
	else return 0;
}

std::string MouseSwipeBetweenMapUnit::toStringWithoutKeyname()
{
	std::ostringstream ostrs;
	if (RestoreInterval >= 0) ostrs << MouseButtonLeadToken[SubType] << this->getCombinedRestoreName();
	else ostrs << MouseButtonLeadToken[SubType] << this->getBasicSpecificName();
	ostrs << TokenSeparatorOutput << this->XFrom << ArraySeparatorOutput << this->YFrom << TokenSeparatorOutput
		<< this->X << ArraySeparatorOutput << this->Y << TokenSeparatorOutput << SwipeInterval; //float output
	if (RestoreInterval > 0) ostrs << TokenSeparatorOutput << RestoreInterval;
	return ostrs.str(); 
}

unsigned int WheelScrollMapUnit::getSpecificFeatures()
{
	return BasicSpecificFeatures;
}

const char* WheelScrollMapUnit::getBasicSpecificName()
{
	return BasicSpecificName;
}

WheelScrollMapUnit::WheelScrollMapUnit(int hotkey, int scrolltimes) :KeyMapUnit(hotkey)
{
	this->ScrollTimems = scrolltimes;
}

int WheelScrollMapUnit::whenKeyDown(bool statechange)
{
	if (statechange) MouseWheelScroll(ScrollTimems);
	return 0;
}

std::string WheelScrollMapUnit::toStringWithoutKeyname()
{
	return std::string(this->getBasicSpecificName()).append(TokenSeparatorOutput).append(std::to_string(ScrollTimems));
}

unsigned int LongPressMashMapUnit::getSpecificFeatures()
{
	if (SubMapUnit != nullptr) return BasicSpecificFeatures | SubMapUnit->getSpecificFeatures();
	else return BasicSpecificFeatures;
}
const char* LongPressMashMapUnit::getBasicSpecificName()
{
	return BasicSpecificName;
}
LongPressMashMapUnit::LongPressMashMapUnit(KeyMapUnit* takeover, int mashinterval, int maxtimes)
{
	this->SubMapUnit = nullptr;
	changeSubMapUnit(takeover);
	this->MashInterval = mashinterval;
	this->MaxTimes = maxtimes;
	this->MashCounter = 0;
}
LongPressMashMapUnit::~LongPressMashMapUnit()
{
	if (SubMapUnit != nullptr)
	{
		delete SubMapUnit;
		SubMapUnit = nullptr;
	}
}
int LongPressMashMapUnit::whenKeyDown(bool statechange)
{
	if (statechange) MashCounter = 0;
	if (MaxTimes == -1 || MashCounter < MaxTimes)
	{
		MashCounter++;
		if (SubMapUnit != nullptr)
		{
			int sum = SubMapUnit->whenKeyDown(true);
			sum += SubMapUnit->whenKeyUp(true);
			if (sum < MashInterval) 
			{ 
				SleepSignedMillis(MashInterval - sum, getBreakWatcher());
				return MashInterval; 
			}
			return sum; //else
		}
	}
	return 0;
}
int LongPressMashMapUnit::whenKeyUp(bool)
{
	MashCounter = 0;
	return 0;
}

std::string LongPressMashMapUnit::toStringWithoutKeyname()
{
	std::ostringstream ostrs;
	ostrs << this->getBasicSpecificName() << TokenSeparatorOutput << MashInterval << TokenSeparatorOutput << MaxTimes;
	if (SubMapUnit != nullptr) ostrs << TokenSeparatorOutput << SubMapUnit->toStringWithoutKeyname();
	return ostrs.str();
}

void LongPressMashMapUnit::changeSubMapUnit(KeyMapUnit* takeover)
{
	if (takeover != nullptr && takeover->DetectedKeyCode != 0)
	{
		this->DetectedKeyCode = takeover->DetectedKeyCode;
		takeover->DetectedKeyCode = 0;
	}
	if (this->SubMapUnit != nullptr) delete this->SubMapUnit;
	this->SubMapUnit = takeover;
}

AutoMashMapUnit::AutoMashMapUnit(KeyMapUnit* takeover, int mashinterval, int maxtimes)
	:LongPressMashMapUnit(takeover, mashinterval, maxtimes) {}

unsigned int AutoMashMapUnit::getSpecificFeatures()
{
	if(SubMapUnit != nullptr) return BasicSpecificFeatures | SubMapUnit->getSpecificFeatures();
	else return BasicSpecificFeatures;
}

const char* AutoMashMapUnit::getBasicSpecificName()
{
	return BasicSpecificName;
}

int AutoMashMapUnit::whenKeyDown(bool statechange)
{
	if (statechange)
	{
		MashCounter = 0;
		int sumtime = 0;
		while (MaxTimes == -1 || MashCounter < MaxTimes)
		{
			sumtime += LongPressMashMapUnit::whenKeyDown(false);
			SleepSignedMillis(0);
			auto antiblock = getBreakWatcher();
			if (antiblock != nullptr && (*antiblock)()) break;
		}
		MashCounter = 0;
		return sumtime;
	}
	else return 0;
}

int AutoMashMapUnit::whenKeyUp(bool)
{
	return 0;
}

unsigned int PressHoldMacroMapUnit::getSpecificFeatures() 
{ 
	return BasicSpecificFeatures; 
}

const char* PressHoldMacroMapUnit::getBasicSpecificName()
{
	return BasicSpecificName;
}

PressHoldMacroMapUnit::PressHoldMacroMapUnit(int hotkey) : KeyMapUnit(hotkey)
{
	CurrentMacroLine = 0;
}

PressHoldMacroMapUnit::PressHoldMacroMapUnit(int hotkey, std::vector<KeyMapUnit*>& takeover) : KeyMapUnit(hotkey)
{
	this->SubMapUnits = std::move(takeover);
	for (const auto& unit : this->SubMapUnits) if (unit != nullptr) unit->DetectedKeyCode = 0;
	CurrentMacroLine = 0;
}

PressHoldMacroMapUnit::~PressHoldMacroMapUnit()
{
	for (auto unit : SubMapUnits) if (unit != nullptr) delete unit;
}

void PressHoldMacroMapUnit::addNextMapUnit(KeyMapUnit* takeover)
{
	if (takeover != nullptr) SubMapUnits.push_back(takeover);
}

void PressHoldMacroMapUnit::addMultipleMapUnit(const std::vector<KeyMapUnit *> &takeover)
{
	SubMapUnits.reserve(SubMapUnits.size() + takeover.size());
	SubMapUnits.insert(SubMapUnits.end(), takeover.begin(), takeover.end());
}

int PressHoldMacroMapUnit::whenKeyDown(bool statechange)
{
	if (CurrentMacroLine >= SubMapUnits.size() || SubMapUnits.size() == 0) return 0;
	if (statechange)
	{
		CurrentMacroLine = 0;
		while (!LoopStartLine.empty()) LoopStartLine.pop();
	}
	int timeused = 0;
	auto unit = SubMapUnits[CurrentMacroLine];
	if (unit != nullptr)
	{
		auto features = unit->getSpecificFeatures();
		if((features & (Features_LoopStart | Features_LoopEnd)) == 0)
		{
			timeused += unit->whenKeyDown(true);
			timeused += unit->whenKeyUp(true);
		}
		else if((features & Features_LoopStart) != 0)
		{
			//start loop or skip loop, see MacroLoopStart::whenKeyDown(bool)
			if (unit->whenKeyDown(true) != 0) LoopStartLine.push(CurrentMacroLine); 
			else
			{
				while (CurrentMacroLine + 1 < SubMapUnits.size()) //find next loop end
				{
					CurrentMacroLine++; auto test = SubMapUnits[CurrentMacroLine];
					if (test != nullptr && (test->getSpecificFeatures() & Features_LoopEnd) != 0) break;
				}
			}
		}
		else if((features & Features_LoopEnd) != 0)
		{
			if (!LoopStartLine.empty()) //matched loopend
			{
				//continue loop or exit loop, see MacroLoopStart::whenKeyUp(bool)
				if((features & Features_AutoUntilRelease) != 0 && !this->isKeyPressed()) LoopStartLine.pop(); //exit loop
				else if (SubMapUnits[LoopStartLine.top()]->whenKeyUp(true) != 0) CurrentMacroLine = LoopStartLine.top(); //continue loop
				else LoopStartLine.pop(); //exit loop
			}
			else std::wcerr << "Error - Unmatched Macro Loopend" << std::endl;
			timeused += unit->whenKeyDown(true);
			timeused += unit->whenKeyUp(true);
		}
	}
	CurrentMacroLine++;
	if (CurrentMacroLine >= SubMapUnits.size() && !LoopStartLine.empty())
	{
		while (!LoopStartLine.empty()) LoopStartLine.pop();
		std::wcerr << "Error - Unmatched Macro Loopstart" << std::endl;	
	}
	return timeused;
}

int PressHoldMacroMapUnit::whenKeyUp(bool)
{
	CurrentMacroLine = 0;
	while (!LoopStartLine.empty()) LoopStartLine.pop();
	return 0;
}

std::string PressHoldMacroMapUnit::toStringWithoutKeyname()
{
	std::ostringstream ostrs;
	ostrs << this->getBasicSpecificName() << "\n";
	for (const auto& pkey : SubMapUnits)
	{
		if (pkey != nullptr) ostrs << "\t" << pkey->toStringWithoutKeyname();
		ostrs << "\n";
	}
	ostrs << EndMacroToken;
	return ostrs.str();
}

AutoMacroMapUnit::AutoMacroMapUnit(int hotkey) 
	: PressHoldMacroMapUnit(hotkey) {}

AutoMacroMapUnit::AutoMacroMapUnit(int hotkey, std::vector<KeyMapUnit*>& takeover)
	: PressHoldMacroMapUnit(hotkey, takeover) {}

unsigned int AutoMacroMapUnit::getSpecificFeatures()
{
	return BasicSpecificFeatures;
}

const char* AutoMacroMapUnit::getBasicSpecificName()
{
	return BasicSpecificName;
}

int AutoMacroMapUnit::whenKeyDown(bool statechange)
{
	if (statechange)
	{
		CurrentMacroLine = 0;
		while (!LoopStartLine.empty()) LoopStartLine.pop();
		int sumtime = 0;
		while (CurrentMacroLine < SubMapUnits.size())
		{
			sumtime += PressHoldMacroMapUnit::whenKeyDown(false);
			SleepSignedMillis(0);
			auto antiblock = getBreakWatcher();
			if (antiblock != nullptr && (*antiblock)()) break;
		}
		CurrentMacroLine = 0;
		while (!LoopStartLine.empty()) LoopStartLine.pop();
		return sumtime;
	}
	else return 0;
}

int AutoMacroMapUnit::whenKeyUp(bool)
{
	return 0;
}

unsigned int MacroLoopStart::getSpecificFeatures()
{
	return BasicSpecificFeatures;
}

const char* MacroLoopStart::getBasicSpecificName()
{
	return BasicSpecificName;
}

MacroLoopStart::MacroLoopStart(int looptimes)
{
	this->MaxLoopTimes = looptimes;
	LoopCounter = 0;
}

int MacroLoopStart::whenKeyDown(bool statechange)
{
	if (statechange) LoopCounter = 0;
	if (MaxLoopTimes == -1) return -1;
	else if (MaxLoopTimes > LoopCounter) return MaxLoopTimes - LoopCounter;
	else return 0;
}

int MacroLoopStart::whenKeyUp(bool statechange)
{
	if (statechange) LoopCounter++;
	if (MaxLoopTimes == -1) return -1;
	else if (MaxLoopTimes > LoopCounter) return MaxLoopTimes - LoopCounter;
	else return 0;
}

std::string MacroLoopStart::toStringWithoutKeyname()
{
	if (MaxLoopTimes == -1) return std::string(this->getBasicSpecificName());
	else return std::string(this->getBasicSpecificName()).append(TokenSeparatorOutput).append(std::to_string(MaxLoopTimes));
}

unsigned int MacroLoopEnd::getSpecificFeatures()
{
	return BasicSpecificFeatures;
}

const char* MacroLoopEnd::getBasicSpecificName()
{
	return BasicSpecificName;
}

MacroLoopEnd::MacroLoopEnd() {}

SleepMapUnit::SleepMapUnit(int delayms) : SleepMapUnit(0, delayms){}

SleepMapUnit::SleepMapUnit(int hotkey, int delayms) : KeyMapUnit(hotkey)
{
	this->DelayTimeMill = delayms;
}

unsigned int SleepMapUnit::getSpecificFeatures()
{
	return BasicSpecificFeatures;
}
const char* SleepMapUnit::getBasicSpecificName()
{
	return BasicSpecificName;
}
int SleepMapUnit::whenKeyDown(bool statechange)
{
	if (statechange)
	{
		SleepSignedMillis(DelayTimeMill, getBreakWatcher());
		return DelayTimeMill;
	}
	else return 0;
}

std::string SleepMapUnit::toStringWithoutKeyname()
{
	std::string str =  std::string(this->getBasicSpecificName());
	return str.append(TokenSeparatorOutput).append(std::to_string(DelayTimeMill));
}

double CursorSave::GlobalX = 0.0, CursorSave::GlobalY = 0.0;

CursorSave::CursorSave(CursorSave* redirectto) : CursorSave(0, redirectto) {}

CursorSave::CursorSave(int hotkey, CursorSave* redirectto) : KeyMapUnit(hotkey)
{
	if (redirectto != nullptr) redirectto = redirectto->getActualObject();
	this->Redirection = redirectto;
	this->X = this->Y = 0.0;
	this->GetPosSucceedFlag = false;
}

CursorSave* CursorSave::getActualObject()
{
	auto target = this;
	while (target->Redirection != nullptr && target->Redirection != target) target = target->Redirection;
	return target;
}

unsigned int CursorSave::getSpecificFeatures()
{
	return BasicSpecificFeatures;
}

const char* CursorSave::getBasicSpecificName()
{
	return BasicSpecificName;
}

int CursorSave::whenKeyDown(bool statechange)
{
	if (statechange)
	{
		auto actual = this->getActualObject();
		double posx = 0, posy = 0;
		if (NoTransformGetPos(&posx, &posy))
		{
			GlobalX = actual->X  = posx;
			GlobalY = actual->Y = posy;
			actual->GetPosSucceedFlag = true;
		}
		else actual->GetPosSucceedFlag = false;
	}
	return 0;
}

unsigned int CursorLoad::getSpecificFeatures()
{
	return BasicSpecificFeatures;
}

const char* CursorLoad::getBasicSpecificName()
{
	return BasicSpecificName;
}

CursorLoad::CursorLoad(CursorSave* matched) : CursorLoad(0, matched){}

CursorLoad::CursorLoad(int hotkey, CursorSave* matched) : KeyMapUnit(hotkey)
{
	this->setMatchedObject(matched);
}

void CursorLoad::setMatchedObject(CursorSave* matched)
{
	if (matched != nullptr) matched = matched->getActualObject();
	this->MatchedCursorSave = matched;
}

int CursorLoad::whenKeyDown(bool statechange)
{
	if (statechange)
	{
		CursorSave* actual = MatchedCursorSave;
		if(actual != nullptr) 
		{
			actual = actual->getActualObject();
			if (actual->GetPosSucceedFlag) NoTransformMoveTo(actual->X, actual->Y);
		}
		else NoTransformMoveTo(CursorSave::GlobalX, CursorSave::GlobalY);
	}
	return 0;
}

unsigned int KeyHoldMapUnit::getSpecificFeatures()
{
	return BasicSpecificFeatures;
}

const char* KeyHoldMapUnit::getBasicSpecificName()
{
	return BasicSpecificName;
}

KeyHoldMapUnit::KeyHoldMapUnit(int hotkey, int presskey, int holdtimems)
	: KeyPressMapUnit(hotkey, presskey)
{
	this->HoldTimems = holdtimems;
}

int KeyHoldMapUnit::whenKeyDown(bool statechange)
{
	if (statechange)
	{
		KeyDown(PressedKeyCode);
		SleepSignedMillis(HoldTimems, getBreakWatcher());
		KeyUp(PressedKeyCode);
		return HoldTimems;
	}
	else return 0;
}

int KeyHoldMapUnit::whenKeyUp(bool)
{
	return 0;
}

std::string KeyHoldMapUnit::toStringWithoutKeyname()
{
	std::string str = KeyPressMapUnit::toStringWithoutKeyname();
	return str.append(TokenSeparatorOutput).append(std::to_string(HoldTimems));
}

unsigned int MouseHoldMapUnit::getSpecificFeatures()
{
	return BasicSpecificFeatures;
}

const char* MouseHoldMapUnit::getBasicSpecificName()
{
	return BasicSpecificName;
}

MouseHoldMapUnit::MouseHoldMapUnit(int hotkey, int holdtimems, MouseButtonSubTypeEnum subtype, int presskey)
	: MousePressMapUnit(hotkey, subtype, presskey)
{
	this->HoldTimems = holdtimems;
}

int MouseHoldMapUnit::whenKeyDown(bool statechange)
{
	if (statechange)
	{
		if (PressedKeyCode != 0) KeyStrike(PressedKeyCode);
		MouseDownWithSubtype(SubType);
		SleepSignedMillis(HoldTimems, getBreakWatcher());
		MouseUpWithSubtype(SubType);
		return HoldTimems;
	}
	return 0;
}

int MouseHoldMapUnit::whenKeyUp(bool)
{
	return 0;
}

std::string MouseHoldMapUnit::toStringWithoutKeyname()
{
	std::string str = MousePressMapUnit::toStringWithoutKeyname();
	return str.append(TokenSeparatorOutput).append(std::to_string(HoldTimems));
}

int64_t TimerStart::GlobalTimeStamp = 0;
TimerStart::TimerStart(TimerStart* redirectto) :TimerStart(0, redirectto){}

TimerStart::TimerStart(int hotkey, TimerStart* redirectto) : KeyMapUnit(hotkey)
{
	if (redirectto != nullptr) redirectto = redirectto->getActualObject();
	this->Redirection = redirectto;
	TimeStamp = 0;
}

TimerStart* TimerStart::getActualObject()
{
	auto target = this;
	while (target->Redirection != nullptr && target->Redirection != target) target = target->Redirection;
	return target;
}

unsigned int TimerStart::getSpecificFeatures()
{
	return BasicSpecificFeatures;
}

const char* TimerStart::getBasicSpecificName()
{
	return BasicSpecificName;
}

int TimerStart::whenKeyDown(bool statechange)
{
	if (statechange)
	{
		auto temptime = GetCurrentTimeMicros();
		auto actual = this->getActualObject();
		GlobalTimeStamp = actual->TimeStamp = temptime;
	}
	return 0;
}

unsigned int TimerBlock::getSpecificFeatures()
{
	return BasicSpecificFeatures;
}

const char* TimerBlock::getBasicSpecificName()
{
	return BasicSpecificName;
}

TimerBlock::TimerBlock(int waitms, TimerStart* matched) 
	:TimerBlock(0, waitms, matched ){}

TimerBlock::TimerBlock(int hotkey, int waitms, TimerStart *matched) : KeyMapUnit(hotkey)
{
	this->setMatchedObject(matched);
	this->WaitTimerMicro = (int64_t)waitms * (int64_t)1000;
}

void TimerBlock::setMatchedObject(TimerStart* matched)
{
	if (matched != nullptr) matched = matched->getActualObject();
	this->MatchedTimerStart = matched;
}

int TimerBlock::whenKeyDown(bool statechange)
{
	if (statechange)
	{
		TimerStart* actual = MatchedTimerStart;
		int64_t temptime = 0;
		if(actual != nullptr) temptime = actual->getActualObject()->TimeStamp; 
		else temptime = TimerStart::GlobalTimeStamp;
		temptime = (temptime + WaitTimerMicro) - GetCurrentTimeMicros();
		SleepMicros(temptime, getBreakWatcher());
		if(temptime > 0) return (int)round((double)temptime / 1000.0);
	}
	return 0;
}

std::string TimerBlock::toStringWithoutKeyname()
{
	std::string str =  std::string(this->getBasicSpecificName());
	return str.append(TokenSeparatorOutput).append(std::to_string((int)(WaitTimerMicro / (int64_t)1000))); 
}

unsigned int MacroLoopUntilRelease::getSpecificFeatures()
{
	return BasicSpecificFeatures;
}

const char* MacroLoopUntilRelease::getBasicSpecificName()
{
	return BasicSpecificName;
}

MacroLoopUntilRelease::MacroLoopUntilRelease() {}
