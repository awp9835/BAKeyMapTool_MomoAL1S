#include "AL1SKei.h"
#include "KeyMapUnit.h"
#include "KeyMapUnitFactory.h"
#include "KeyMouseInput.h"
#include <vector>
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cmath>

#ifdef _WIN32
#pragma warning(disable:4996)
#endif
static inline const wchar_t* new_wcscopy(const wchar_t* wcs)
{
	size_t len = wcslen(wcs);
	wchar_t* wcsret = new wchar_t[len + 1];
	wcsncpy(wcsret, wcs, len);
	wcsret[len] = 0;
	return wcsret;
}
#ifdef _WIN32
#pragma warning(default:4996)
#endif

static inline void delete_wcscopy(const wchar_t* wcs)
{
	delete[] wcs;
}

static inline void assign_wcscopy(const wchar_t** wcsdest, const wchar_t* wcssrc)
{
	if (*wcsdest != nullptr) delete_wcscopy(*wcsdest) ;
	if (wcssrc != nullptr) *wcsdest = new_wcscopy(wcssrc);
	else *wcsdest = nullptr;
}

#if __cplusplus >= 201703L || _MSVC_LANG > 201402L
	#include <filesystem>
	namespace stdfs = std::filesystem; 
#else 
	#ifdef _WIN32
	#define _SILENCE_EXPERIMENTAL_FILESYSTEM_DEPRECATION_WARNING
	#endif
	#include <experimental/filesystem>
	namespace stdfs = std::experimental::filesystem;
#endif

constexpr HWND HWND_0 = static_cast<HWND>(NULL);

signed char AL1SKei::BreakKeysCounter[0x100][2] = {0};


//[][0]: Down, [][1]: Up
bool AL1SKei::keyStatesBreakWatcher()
{
	//KeyCode 0 is empty, and GetAsyncKeyState(0) is UNDEFINED BEHAVIOR
	for(size_t i = 1; i < sizeof(BreakKeysCounter) / sizeof(BreakKeysCounter[0]); i++)
	{
		if(BreakKeysCounter[i][0] != 0 && GetAsyncKeyState((int)i) < 0) return true;
		if(BreakKeysCounter[i][1] != 0 && GetAsyncKeyState((int)i) >= 0) return true;
	}
	return false;
}

AL1SKei::PlatformInfo AL1SKei::innerCopyPlatformInfo(const PlatformInfo &src)
{
	PlatformInfo copy{nullptr, nullptr, nullptr};
	copy.MightInChildWindow = src.MightInChildWindow;
	copy.MustForeground = src.MustForeground;
	assign_wcscopy(&copy.WindowName, src.WindowName);
	assign_wcscopy(&copy.SecondaryWindowName, src.SecondaryWindowName);
	assign_wcscopy(&copy.WindowClassName, src.WindowClassName);
	return copy;
}
void AL1SKei::innerDestoryPlatformInfo(PlatformInfo* target)
{
	assign_wcscopy(&target->WindowName, nullptr);
	assign_wcscopy(&target->SecondaryWindowName, nullptr);
	assign_wcscopy(&target->WindowClassName, nullptr);
}

int AL1SKei::registerBreakKey(int keycode, bool keydown)
{
	if ((keycode & 0xffffff00) == 0) return (int)++BreakKeysCounter[keycode & 0xff][keydown ? 0 : 1];
	else return 0;
}
int AL1SKei::unregisterBreakKey(int keycode, bool keydown)
{
	if ((keycode & 0xffffff00) == 0) return (int)--BreakKeysCounter[keycode & 0xff][keydown ? 0 : 1];
	else return 0;
}

AL1SKei::AL1SKei()
{
	ZoomHeight = DefaultZoomHeight;
	ZoomWidth = DefaultZoomWidth;
	XGameLeft = YGameTop =  0.0;
	XMultiplier = YMultiplier = 1.0;
	GameWindow = HWND_0;
	AutoFindLeftTop = AutoCorrectMultiplier = true;
	UsingHardwareMode = false;
	KeyMapUnitList = new std::vector<KeyMapUnit*>();
	PlatformInfoList = new std::vector<PlatformInfo>();
	KeyMapUnitLoader = new KeyMapUnitFactory();
}

AL1SKei::~AL1SKei() 
{
	this->clearKeyMaps();
	this->clearPlatformInfoList();
	if (KeyMapUnitList != nullptr) delete KeyMapUnitList;
	if (PlatformInfoList != nullptr) delete PlatformInfoList;
	if (KeyMapUnitLoader != nullptr) delete KeyMapUnitLoader;
}

bool AL1SKei::whileLoopBody1st()
{
	if(this->findClosestPlatformWindow())
	{
		this->autoCorrectGamePosition();
		return true;
	}
	else return false;
}

bool AL1SKei::whileLoopBody2nd()
{
	auto oldwatcher = KeyMapUnit::setBreakWatcher(AL1SKei::keyStatesBreakWatcher);
	DefaultKeyMouseInput::SetMasterObjectInstance(this);
	for(auto& obj: *KeyMapUnitList)
	{
		if (obj == nullptr) continue; 
		auto feature = obj->getSpecificFeatures();
		if((feature & KeyMapUnit::Features_AutoUntilRelease) != 0)
		{
			AL1SKei::registerBreakKey(obj->DetectedKeyCode, false);
			obj->updateResponses();
			AL1SKei::unregisterBreakKey(obj->DetectedKeyCode, false);
		}
		else obj->updateResponses();
	}
	DefaultKeyMouseInput::SetMasterObjectInstance(nullptr);
	KeyMapUnit::setBreakWatcher(oldwatcher);
	return true;
}

void AL1SKei::setHardwareModeOnOff(bool hwmode)
{
	this->UsingHardwareMode = hwmode;
}

bool AL1SKei::isUsingHardwareMode() const 
{ 
	return UsingHardwareMode; 
}

void AL1SKei::setCustomZoomSize(double width, double height)
{
	this->ZoomWidth = width;
	this->ZoomHeight = height;
}

void AL1SKei::setAutoCorrectOnOff(bool lefttop, bool multiplier)
{
	this->AutoFindLeftTop = lefttop;
	this->AutoCorrectMultiplier = multiplier;
}

void AL1SKei::setCustomLeftTop(double x, double y)
{
	this->XGameLeft = x;
	this->YGameTop = y;
}

void AL1SKei::setCustomZoomMultiplier(double xmul, double ymul)
{
	this->XMultiplier = xmul;
	this->YMultiplier = ymul;
}

void AL1SKei::addNextPlatformInfo(const PlatformInfo &info)
{
	PlatformInfoList->push_back(innerCopyPlatformInfo(info));
}

void AL1SKei::addNextPlatformInfo(const PlatformInfo *info)
{
	PlatformInfoList->push_back(innerCopyPlatformInfo(*info));
}

void AL1SKei::clearPlatformInfoList()
{
	for (auto& stinfo : *PlatformInfoList)
	{
		innerDestoryPlatformInfo(&stinfo);
	}
	PlatformInfoList->clear();
}

void AL1SKei::transformCoord(double* x, double* y)
{
	*x = *x * XMultiplier + XGameLeft;
	*y = *y * YMultiplier + YGameTop;
}

bool AL1SKei::findClosestPlatformWindow()
{
	HWND hwnd = HWND_0;
#ifdef _WIN32
	HWND foreground = GetForegroundWindow();
#endif
	int platform = -1;
	size_t platsize = PlatformInfoList->size(); 
	for(size_t i = 0; i < platsize; i++)
	{
		auto& info = (*PlatformInfoList)[i];
		if (info.WindowName != nullptr || info.WindowClassName != nullptr)
		{
			hwnd = FindWindowW(info.WindowClassName, info.WindowName);
		#ifdef _WIN32
			if (hwnd != HWND_0 && (hwnd == foreground || !info.MustForeground)) { platform = (int)i ; break; }
		#else
			if (hwnd != HWND_0 && (!info.MustForeground || IsForegroundWindow(hwnd))) { platform = (int)i ; break; }
		#endif
		}
		if (info.SecondaryWindowName != nullptr)
		{
			hwnd = FindWindowW(info.WindowClassName, info.SecondaryWindowName);
		#ifdef _WIN32
			if (hwnd != HWND_0 && (hwnd == foreground || !info.MustForeground)) { platform = (int)i ; break; }
		#else
			if (hwnd != HWND_0 && (!info.MustForeground || IsForegroundWindow(hwnd))) { platform = (int)i ; break; }
		#endif
		}
		if(!info.MustForeground) platform = (int)i;
	}
	GameWindow = hwnd;
	if(platform < 0) return false;
	if((*PlatformInfoList)[(size_t)platform].MightInChildWindow)
	{
		while (hwnd != HWND_0)
		{
			hwnd = FindFirstChildWindow(hwnd); //TO FIND CHILD CLIENT AREA
			if (hwnd != HWND_0) GameWindow = hwnd;
		}
	}
	return true;
}

void AL1SKei::autoCorrectGamePosition()
{
	if (GameWindow == HWND_0 || !IsWindow(GameWindow))
	{
		GameWindow = HWND_0;
		if (AutoFindLeftTop) XGameLeft = YGameTop = 0.0;
		if (AutoCorrectMultiplier) XMultiplier = YMultiplier = 1.0;
		return;
	}
	POINT clientlt{0}; RECT clientrect{0};
	if (ClientToScreen(GameWindow, &clientlt) == 0) clientlt = {0, 0};
	if (GetClientRect(GameWindow, &clientrect) == 0) clientrect = {0, 0, (LONG)ZoomWidth, (LONG)ZoomHeight};
	double cwidth = (double)(clientrect.right - clientrect.left); 
	double cheight = (double)(clientrect.bottom - clientrect.top);
	if (AutoCorrectMultiplier)
	{
		XMultiplier = std::isfinite(ZoomWidth) ? cwidth / ZoomWidth : 1.0;
		YMultiplier = std::isfinite(ZoomHeight) ? cheight / ZoomHeight : 1.0;
	}
	if (AutoFindLeftTop)
	{
		XGameLeft = (double)clientlt.x;
		YGameTop = (double)clientlt.y;
	}
}

bool AL1SKei::whileLoopBody()
{
	return this->whileLoopBody1st() && this->whileLoopBody2nd();
}

void AL1SKei::clearKeyMaps()
{
	this->setCustomZoomSize();
	this->setHardwareModeOnOff(false);
	for(auto& obj: *KeyMapUnitList) delete obj;
	KeyMapUnitList->clear();
}

void AL1SKei::takeOverKeyUnit(KeyMapUnit* keyunit)
{
	if(keyunit != nullptr) 
	{
		KeyMapUnitList->push_back(keyunit);
	}
}

bool AL1SKei::loadKeyMaps(const wchar_t* wcspath, bool clearold)
{
	if (clearold)
	{
		this->clearKeyMaps();
		KeyMapUnitLoader->reset();
	}
	auto keyunits = KeyMapUnitLoader->parseFile(wcspath, this);
	if(keyunits.size() == 0) return false;
	for(KeyMapUnit* obj: keyunits) this->takeOverKeyUnit(obj);
	return true;
}

bool AL1SKei::saveKeyMaps(const wchar_t* wcspath)
{
	std::wofstream fost{stdfs::path(wcspath)};
	if (fost.is_open()) 
	{	
		fost << Token_Set << TokenSeparatorOutput << (isUsingHardwareMode() ? Token_HardwareMode : Token_SoftwareMode) << "\n";
		fost << Token_Set << TokenSeparatorOutput << Token_ZoomSize << TokenSeparatorOutput
			<< this->ZoomWidth << ArraySeparatorOutput << this->ZoomHeight << "\n";  //float output
		for (auto& obj : *KeyMapUnitList)
		{
			if (obj != nullptr)
			{
				auto str = obj->toString();
				fost << str.c_str() << "\n";
			}
		}
		fost << std::flush;
		fost.close();
		return true;
	} 
	else return false;
}

void AL1SKei::printKeyMaps()
{
	std::wcout << Token_Set << TokenSeparatorOutput << (isUsingHardwareMode() ? Token_HardwareMode : Token_SoftwareMode) << "\n";
	std::wcout << Token_Set << TokenSeparatorOutput << Token_ZoomSize << TokenSeparatorOutput  
	<< this->ZoomWidth << ArraySeparatorOutput << this->ZoomHeight << std::defaultfloat << std::endl;  //float output
	for(auto& obj: *KeyMapUnitList)
	{
		if(obj != nullptr) 
		{
			auto str = obj->toString();
			std::wcout << str.c_str() << std::endl;
		}
	}
}

void AL1SKei::printHotkeys(const wchar_t *separator)
{
	if(separator == nullptr) separator = L"";
	char buffer[KeyMapUnit::KeyNameBufferSize];
	for(auto& obj: *KeyMapUnitList)
	{
		if(obj != nullptr && KeyMapUnit::queryKeyName(obj->DetectedKeyCode, buffer)) std::wcout << buffer << separator;
	}
	std::wcout << std::endl;
}
