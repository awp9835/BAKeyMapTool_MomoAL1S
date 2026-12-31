#pragma once
#include "MomoWindowsOrLinux.h"
#include <vector>

class KeyMapUnit;
class KeyMapUnitFactory;

class AL1SKei
{
public:
	static constexpr double DefaultZoomWidth = 1920.0;
	static constexpr double DefaultZoomHeight = 1080.0;
	static constexpr const char* const TokenSeparatorOutput = ": ";
	static constexpr const char* const ArraySeparatorOutput = ", ";
	static constexpr const char* Token_Set = "Set";
	static constexpr const char* Token_HardwareMode = "HardwareMode";
	static constexpr const char* Token_SoftwareMode = "SoftwareMode";
	static constexpr const char* Token_ZoomSize = "ZoomSize";
	typedef struct _PlatformInfo 
	{
		const wchar_t* WindowName;
		const wchar_t* SecondaryWindowName;
		const wchar_t* WindowClassName;
		bool MustForeground, MightInChildWindow; 
	}PlatformInfo;
protected:
	std::vector<PlatformInfo>* PlatformInfoList;
	std::vector<KeyMapUnit*>* KeyMapUnitList;
	KeyMapUnitFactory* KeyMapUnitLoader;
	double ZoomWidth, ZoomHeight;
	double XGameLeft, YGameTop, XMultiplier, YMultiplier;
	HWND GameWindow;
	bool AutoFindLeftTop, AutoCorrectMultiplier, UsingHardwareMode;
	static signed char BreakKeysCounter[0x100][2]; //0: Down; 1: Up
	static bool keyStatesBreakWatcher();
	static PlatformInfo innerCopyPlatformInfo(const PlatformInfo& src);
	static void innerDestoryPlatformInfo(PlatformInfo* target);
public:
	static int registerBreakKey(int keycode, bool keydown = true);
	static int unregisterBreakKey(int keycode, bool keydown = true);
	
	AL1SKei();
	virtual ~AL1SKei();
	
	void setHardwareModeOnOff(bool hwmode = true);
	bool isUsingHardwareMode() const;

	void setCustomZoomSize(double width = DefaultZoomWidth, double height = DefaultZoomHeight);
	void setAutoCorrectOnOff(bool lefttop = true, bool multiplier = true);
	void setCustomLeftTop(double x = 0.0, double y = 0.0);
	void setCustomZoomMultiplier(double xmul = 1.0, double ymul = 1.0);

	void addNextPlatformInfo(const PlatformInfo& info);
	void addNextPlatformInfo(const PlatformInfo* info);
	void clearPlatformInfoList();

	virtual void transformCoord(double* x, double* y);
	virtual bool findClosestPlatformWindow();
	virtual void autoCorrectGamePosition();
protected:
	virtual bool whileLoopBody1st();
	virtual bool whileLoopBody2nd();
public:
	virtual bool whileLoopBody();
	virtual void clearKeyMaps();
	
	virtual void takeOverKeyUnit(KeyMapUnit* keyunit);
	virtual bool loadKeyMaps(const wchar_t* wcspath, bool clearold);
	virtual bool saveKeyMaps(const wchar_t* wcspath);
	virtual void printKeyMaps();
	virtual void printHotkeys(const wchar_t* separator);
};