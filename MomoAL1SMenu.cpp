#include "AL1SKei.h"
#include "KeyMapUnit.h"
#include "MomoConsoleUp.h"
#include "PlatformInfo.h"
#include "MomoFilePathTools.h"
#include <iostream>
#include <string>
#include <cstring>
#include <fstream>

#ifdef min
#undef min
#endif
#ifdef max
#undef max
#endif
#include "MomoStringTools.h"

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

#include "MomoAL1SMenuString.h" 

extern void* MomoAL1S_StartMenu();
typedef void* (*MenuFunction) (void) ; 
namespace MomoAL1S_Menu
{
	AL1SKei* UniqueAL1SKei = nullptr;
	std::wstring UserWindowName[2];
	unsigned int CurrentPlatformNumber = 0;

	int GlobalHotkey[/*1*/] = {0}; 
	constexpr auto HOTKEY_INDEX_STOP = 0u;
	const int DEFAULT_HOTKEY_STOP = VK_END; //external used

	bool FlagsForSaving[/*2*/] = {false, false}; //0: keymaps 1: states
	constexpr auto SAVE_STATES = 0u;
	constexpr auto SAVE_KEYMAPS = 1u;

	static void print_menu(const menu_char_type* const *menulist, size_t menulines)
	{
		for(size_t i = 0; i < menulines; i++) std::wcout << menulist[i];
		std::wcout << std::flush;
	}

	constexpr const char* const CharaImageElements = " _-`|/\\'+.:*[]\n";
	constexpr const uint32_t CharaImageCode[] =
	{
		0x200000c1, 0x01180000, 0x0203008c, 0x8046008c, 0x60a43d01, 0x0a410000, 0x46519465, 0x5a148009, 
		0xb0290ac0, 0x0a409a1c, 0x1485602d, 0x0f4d0e58, 0xbc00a429, 0x90a41782, 0x8ca38a42, 0x69200298, 
		0x96092582, 0x34904d00, 0x4b0492c1, 0x1487a680, 0x20600052, 0x01003485, 0x09668490, 0x48049049, 
		0x4b342482, 0x40248248, 0x290a43d2, 0x90b14800, 0x4c402a42, 0xb6824801, 0x02682482, 0xb412412c, 
		0x13412415, 0x8521e960, 0x81240014, 0x92005214, 0x24012400, 0x04b06681, 0x40920092, 0x487a5833, 
		0x49000521, 0x80148520, 0x521487a4, 0x52049000, 0x7a480148, 0x06052148, 0x85208c90, 0x00248014, 
		0x08600230, 0x60020c00, 0xd21487a0, 0xc5196290, 0x234c4628, 0x24801485, 0x05b35800, 0x96000920, 
		0xa0e58024, 0x240d21e9, 0x520c9003, 0xb0009200, 0x24802684, 0xa0092000, 0x2401e819, 0x000c2401, 
		0x06580092, 0x0024804d, 0x81c00920, 0x049007a6, 0x00524af0, 0x1cb002f0, 0x00920268, 0x11802480, 
		0x4803d240, 0x00092006, 0x68012c00, 0x1482c902, 0x40521690, 0x00f4b033, 0xfaf0015e
	};

	static void PrintCharaImage()
	{
		size_t total = sizeof(CharaImageCode) * 8u, pos = 0;
		char lastc = 0, fill = 0, fcnt = 0;
		while(pos < total)
		{
			bool zero = (CharaImageCode[pos / (sizeof(uint32_t) * 8u)] & (1 << (pos % (sizeof(uint32_t) * 8u)))) == 0;
			if(zero && fcnt == 0) 
			{ 
				if (lastc != 0) std::wcout << lastc ;
				fill = fcnt = 0; 
			}
			else if(fcnt > 0) { fill |= (zero ? 0 : 1) << (fcnt - 1) ; fcnt++;}
			else fcnt = 1;
			if(fcnt == 5) 
			{ 	
				lastc = CharaImageElements[(size_t)fill];
				if(lastc != 0) std::wcout << lastc;
				fill = fcnt = 0; 
			}
			pos++;
		}
		std::wcout << std::endl;
	}

#ifdef _WIN32
	using namespace GAME_PLATFORM_WINDOWS_GROUP; 
#else
	using namespace GAME_PLATFORM_LINUX_GROUP; 
#endif
	
	static inline void InfoOperationComplete()
	{
		std::wcout << MenuStr_Complete << std::endl;
	} 

	static void SelectGamePlatform_x(unsigned int number, bool loadcfg  = false);
	static void MomoAL1S_Start_SaveConfigKeymaps();
	static void MomoAL1S_Start_LoadConfigKeymaps()
	{
		bool succeed = false;
		stdfs::path fpath{FILENAME_SAVE_CONFIG}; 
		if(stdfs::exists(fpath) && stdfs::is_regular_file(fpath)) 
		{
			std::wifstream fist{fpath}; 
			if (fist.is_open())
			{
				unsigned int platform = 1; fist >> platform;
				if (!fist.fail())
				{
					if (platform == 0)
					{
						UserWindowName[0] = std::wstring(); UserWindowName[1] = std::wstring();
						std::wstring inputws; std::getline(fist, inputws); std::getline(fist, inputws);
						if (!fist.fail())
						{
							auto trstr = MomoStringTools<wchar_t>::trim(inputws);
							UserWindowName[0] = inputws.substr(trstr.first, trstr.second - trstr.first);
							std::getline(fist, inputws);
							if (!fist.fail())
							{
								trstr = MomoStringTools<wchar_t>::trim(inputws);
								UserWindowName[1] = inputws.substr(trstr.first, trstr.second - trstr.first);
							}
						}
					}
					succeed = platform != 0 || !UserWindowName[0].empty() || !UserWindowName[1].empty();
					if (succeed)
					{
						std::wstring keyname; fist >> keyname;	
						if (fist.fail()) GlobalHotkey[HOTKEY_INDEX_STOP] = 0;
						else
						{
							std::string skn;  skn.reserve(keyname.size() + 1);
							for (wchar_t wc : keyname) skn += (char)wc;
							GlobalHotkey[HOTKEY_INDEX_STOP] = KeyMapUnit::queryKeyCode(skn.data());
						}
						if (GlobalHotkey[HOTKEY_INDEX_STOP] == 0)
						{
							GlobalHotkey[HOTKEY_INDEX_STOP] = DEFAULT_HOTKEY_STOP;
							FlagsForSaving[SAVE_STATES] = true;
						}
						SelectGamePlatform_x(platform, true);
					}
				}
				fist.close();
			}
		}
		if(!succeed)
		{
			SelectGamePlatform_x(1, true);
			GlobalHotkey[HOTKEY_INDEX_STOP] = DEFAULT_HOTKEY_STOP;
			FlagsForSaving[SAVE_STATES] = true;
		}
		fpath = stdfs::path{FILENAME_SAVE_KEYMAPS};
		if(stdfs::exists(fpath) && stdfs::is_regular_file(fpath)) 
		{
			UniqueAL1SKei->loadKeyMaps(FILENAME_SAVE_KEYMAPS, false);
		}
	}
	static void MomoAL1S_Start_SaveConfigKeymaps()
	{
		if(FlagsForSaving[SAVE_STATES])
		{
			std::wstring pathws{FILENAME_SAVE_CONFIG};
			std::wofstream fist{stdfs::path(pathws)};
			if (fist.is_open())
			{
				fist << CurrentPlatformNumber << L" \n";
				fist << UserWindowName[0] << "\n" << UserWindowName[1] << "\n";
				char buffer[KeyMapUnit::KeyNameBufferSize];
				if(KeyMapUnit::queryKeyName(GlobalHotkey[HOTKEY_INDEX_STOP], buffer)) fist << buffer;
				fist.close();
				FlagsForSaving[SAVE_STATES] = false;
			}
		}	
		if(FlagsForSaving[SAVE_KEYMAPS])
		{
			if(UniqueAL1SKei->saveKeyMaps(FILENAME_SAVE_KEYMAPS)) FlagsForSaving[SAVE_KEYMAPS] = false; 
		}
	}
	
	static bool LoadKeyMaps_x(bool append)
	{
	#ifdef _WIN32
		std::wstring pathws = browse_filepath(false, L"*.kei | MomoAL1S Key Maps File\0 *.kei\0", L"kei");
	#else
		std::wstring pathws = browse_filepath(false, L"*.kei : MomoAL1S Key Maps File|*.kei");
	#endif 
		console_clear_screen();
		if(!pathws.empty())
		{	
			if (MomoFilePathTools::fix_relative_file_path(pathws))
			{
				std::wcout << (append ? MenuStr_Appending : MenuStr_Loading) << pathws << std::endl;
				UniqueAL1SKei->loadKeyMaps(pathws.data(), !append);
				FlagsForSaving[SAVE_KEYMAPS] = true;
				InfoOperationComplete();
				return true;
			}
			else std::wcout << MenuStr_InvalidPath  << std::endl;
		}
		else std::wcout << MenuStr_NoFileSelected << std::endl;
		return false;
	}

	static void SelectGamePlatform_x(unsigned int number, bool loadcfg)
	{
		if(number != CurrentPlatformNumber || number == 0) FlagsForSaving[SAVE_STATES] = true;
		UniqueAL1SKei->clearPlatformInfoList();
		//Set primary platform
		if(number > 0 && number <= GameClientListSize) 
		{
			CurrentPlatformNumber = number--;
			if (CurrentPlatformNumber == FreeDesktopPlatformNumber)
			{
				UniqueAL1SKei->setCustomLeftTop();
				UniqueAL1SKei->setCustomZoomMultiplier();
				UniqueAL1SKei->setAutoCorrectOnOff(false, false);
			}
			else UniqueAL1SKei->setAutoCorrectOnOff(true, true);
			AL1SKei::PlatformInfo info;
			info.WindowClassName = GameWindowNameList[number][0];
			info.WindowName = GameWindowNameList[number][1];
			info.SecondaryWindowName = GameWindowNameList[number][2];
			info.MustForeground = MustForegroundList[number];
			info.MightInChildWindow = InChildWindowList[number];
			UniqueAL1SKei->addNextPlatformInfo(info);
		}
		else 
		{
			CurrentPlatformNumber = 0;
			if(!loadcfg)
			{
				std::wcout << MenuStr_InputTitle << std::flush;
				UserWindowName[0] = wcin_getline_trim(true);
				std::wcout << MenuStr_InputSpareTitle << std::flush;
				UserWindowName[1] = wcin_getline_trim(false);
			}
			AL1SKei::PlatformInfo info;
			info.WindowClassName = info.WindowName = info.SecondaryWindowName = nullptr;
			info.MightInChildWindow = info.MustForeground = true;
			if(!UserWindowName[0].empty()) info.WindowName = UserWindowName[0].c_str();
			if(!UserWindowName[1].empty()) info.SecondaryWindowName = UserWindowName[1].c_str(); 
			if(info.WindowName == nullptr) {info.WindowName = info.SecondaryWindowName; info.SecondaryWindowName = nullptr;}
			UniqueAL1SKei->addNextPlatformInfo(info);
		}
		//Set spare platform
		if(number != FreeDesktopPlatformNumber)
		{
			for (size_t i = 0; i < GameClientListSize; i++)
			{
				if (i + 1 != number && i + 1 != FreeDesktopPlatformNumber)
				{
					AL1SKei::PlatformInfo info;
					info.WindowClassName = GameWindowNameList[i][0];
					info.WindowName = GameWindowNameList[i][1];
					info.SecondaryWindowName = GameWindowNameList[i][2];
					info.MustForeground = MustForegroundList[i];
					info.MightInChildWindow = InChildWindowList[i];
					UniqueAL1SKei->addNextPlatformInfo(info);
				} 
			}
		}
	}
	static void PrintKeyMaps_x();
	static void* Menu_StartWorking();
	static void* Menu_LoadKeyMaps()
	{
		if(LoadKeyMaps_x(false))
		{
			PrintKeyMaps_x();
			wchar_t wc = press_to_continue(LStr_WaitWorking);
			if(wc == L'\n' || wc == L'\r' || wc == L' ') 
			{
				MomoAL1S_Start_SaveConfigKeymaps();
				return reinterpret_cast<void*>(Menu_StartWorking);
			}else console_clear_screen();
		}
		return reinterpret_cast<void*>(MomoAL1S_StartMenu);
	}
	static void* Menu_AppendKeyMaps()
	{
		if(LoadKeyMaps_x(true))
		{
			PrintKeyMaps_x();
			std::wcout << std::endl;
		}
		return reinterpret_cast<void*>(MomoAL1S_StartMenu);
	}
	static void* Menu_ClearKeyMaps()
	{
		console_clear_screen();
		std::wcout << MenuStr_ClearConfirm << std::endl;
		wchar_t wc = conio_getwch();
		if(towlower(wc) == L'y' || towlower(wc) == L'\n' || towlower(wc) == L'\r' || towlower(wc) == L'1')
		{
			UniqueAL1SKei->clearKeyMaps(); FlagsForSaving[SAVE_KEYMAPS] = true;
			std::wcout << MenuStr_Cleared << std::endl;
		}
		else std::wcout << MenuStr_Cancel << std::endl;
		return reinterpret_cast<void*>(MomoAL1S_StartMenu);
	}	
	static void* Menu_SaveKeyMaps()
	{
	#ifdef _WIN32
		std::wstring pathws = browse_filepath(true, L"*.kei | " MomoAL1SCoreNameFileTypeName "\0 *.kei\0", L"kei");
	#else
		std::wstring pathws = browse_filepath(true, L"*.kei : " MomoAL1SCoreNameFileTypeName "|*.kei");
	#endif 
		console_clear_screen();	
		if(!pathws.empty())
		{	
			std::wstring forcheck = pathws;
			if (MomoFilePathTools::fix_relative_file_path(forcheck))
			{
				PrintCharaImage();
				if(pathws.size() < 4u || (pathws.substr(pathws.size() - 4u, 4u)) != L".kei") pathws.append(L".kei");
				std::wcout << MenuStr_SavingFile << pathws << std::endl;
				if(UniqueAL1SKei->saveKeyMaps(pathws.c_str())) InfoOperationComplete();
				press_to_continue(LStr_WaitPress);
				console_clear_screen();
				return reinterpret_cast<void*>(MomoAL1S_StartMenu);
			}
			else std::wcout << MenuStr_InvalidPath << std::endl;
		}
		else std::wcout << MenuStr_NoFileSelected << std::endl;
		return reinterpret_cast<void*>(MomoAL1S_StartMenu);
	}	
	static inline void PrintGamePlatform_x()
	{
		if(CurrentPlatformNumber > 0) std::wcout << MenuStr_HighestPriority << GameClientNameList[CurrentPlatformNumber - 1] << std::endl;
		else if (CurrentPlatformNumber == 0)
		{
			std::wcout << MenuStr_UserPriority;
			if (!UserWindowName[0].empty()) std::wcout << L"\"" << UserWindowName[0] << L"\"" << " ";
			if (!UserWindowName[1].empty()) std::wcout << L"\"" << UserWindowName[1] << L"\"" << " ";
			std::wcout << std::endl;
		}
		if (CurrentPlatformNumber != FreeDesktopPlatformNumber)
		{
			std::wcout << "\n" << MenuStr_OtherPlatformsAre << "\n";
			for (size_t i = 0; i < GameClientListSize; i++)
			{
				if (i + 1 != CurrentPlatformNumber && i + 1 != FreeDesktopPlatformNumber) 
					std::wcout << L" - " << GameClientNameList[i] << "\n";
			}
			std::wcout << std::flush;
		}
	}
	static void* Menu_SelectGamePlatform()
	{
		console_clear_screen();
		std::wcout << MenuStr_AvailablePlatformsAre << "\n";
		static_assert(GameClientListSize <= 9, "Cannot select all platforms by conio_getwch");
		for(size_t i = 0; i < GameClientListSize; i++) 
		{
			std::wcout << i + 1 << L" - " << GameClientNameList[i] << "\n";
		}
		std::wcout << "0 - " << MenuStr_PlatformByInput << std::endl;
		wchar_t wc = conio_getwch();
		console_clear_screen();
		if(wc >= L'0' && wc <=  L'0' + (int) GameClientListSize) 
		{
			SelectGamePlatform_x((unsigned)(wc - '0'), false); 
			std::wcout << "\n";
			PrintGamePlatform_x();
			std::wcout << std::endl;
		}
		else std::wcout << MenuStr_NoPlatformSelected  << std::endl;
		return reinterpret_cast<void*>(MomoAL1S_StartMenu);
	}	

	static int GetInputHotkeyByName(bool autoretry = false)
	{
		if (autoretry) while (true)
		{
			int r = GetInputHotkeyByName(false);
			if(r != 0) return r;
			else std::wcout << MenuStr_RetryKeyname << std::flush;
		}
		std::wstring ws = wcin_getline_trim(); 
		std::string s; s.reserve(ws.size() + 1);
		for (wchar_t wc :ws) s += (char) wc;
		return KeyMapUnit::queryKeyCode(s.data());
	}
	static inline void PrintControlHotkeys_x()
	{
		char buffer[KeyMapUnit::KeyNameBufferSize];
		if(KeyMapUnit::queryKeyName(GlobalHotkey[HOTKEY_INDEX_STOP], buffer)) std::wcout
			 << MenuStr_StopKeyIs << buffer << std::endl;
	}
	static void* Menu_SetControlHotkeys()
	{
		console_clear_screen();
		std::wcout << MenuStr_AvailableKeys << AVAILABLE_KEY_LIST_OUTPUT << std::endl;

		std::wcout << MenuStr_InputStopKey << std::flush;
		GlobalHotkey[0] = GetInputHotkeyByName(true);

		FlagsForSaving[SAVE_STATES] = true;
		console_clear_screen();
		PrintControlHotkeys_x();
		return reinterpret_cast<void*>(MomoAL1S_StartMenu);
	}
	static void PrintKeyMaps_x()
	{
		std::wcout << MenuStr_CurrentMaps << "\n\n";
		UniqueAL1SKei->printKeyMaps();
	}
	static void* Menu_PrintKeyMapsStates()
	{
		console_clear_screen();
		PrintKeyMaps_x();
		std::wcout << "\n";
		PrintGamePlatform_x();
		std::wcout << "\n";
		PrintControlHotkeys_x();
		wchar_t wc = press_to_continue(LStr_WaitWorking);
		if(wc == L'\n' || wc == L'\r' || wc == L' ') return reinterpret_cast<void*>(Menu_StartWorking);
		else console_clear_screen();
		return reinterpret_cast<void*>(MomoAL1S_StartMenu);
	}	
	extern void MomoAL1SKeyMapsWorking(int stopkey);
	static void* Menu_StartWorking()
	{
		console_clear_screen();
		std::wcout << MomoAL1SVersion << std::endl;
		PrintKeyMaps_x();
		std::wcout << "\n";
		PrintGamePlatform_x();
		std::wcout << "\n" << MenuStr_CurrentHotkeys;
		UniqueAL1SKei->printHotkeys(L" ");
		PrintControlHotkeys_x();
		std::wcout << MenuStr_CoreWorking << std::endl;
		int stopkey = (GlobalHotkey[HOTKEY_INDEX_STOP] != 0) ? GlobalHotkey[HOTKEY_INDEX_STOP] : DEFAULT_HOTKEY_STOP; 
	#ifndef _WIN32
		system("stty -echo");
	#endif
		AL1SKei::registerBreakKey(stopkey);
		MomoAL1SKeyMapsWorking(stopkey);
		AL1SKei::unregisterBreakKey(stopkey);
		console_clear_screen(); 
		std::wcout << MomoAL1SVersion << std::endl;
		PrintCharaImage();
		wchar_t wc = press_specified_to_continue(L" \r\n\b\x1b", LStr_LongBreak);
	#ifndef _WIN32
		system("stty echo");
	#endif
		console_clear_screen(); 
		std::wcout << MenuStr_ExitWorking << std::endl;
		return reinterpret_cast<void*>((wc != L'\b')? MomoAL1S_StartMenu : Menu_StartWorking);
	}		
	static void StartMenuStart_x()
	{
		if (UniqueAL1SKei == nullptr)
		{
			UniqueAL1SKei = new AL1SKei();
			MomoAL1S_Start_LoadConfigKeymaps();
			std::wcout << MomoAL1SVersion << std::endl;
			PrintCharaImage();
		}
		MomoAL1S_Start_SaveConfigKeymaps();
	}
	static void StartMenuExit_x()
	{
		UserWindowName[0] = std::wstring();
		UserWindowName[1] = std::wstring();
		if (UniqueAL1SKei != nullptr) { delete UniqueAL1SKei; UniqueAL1SKei = nullptr; }
		console_clear_screen();
		std::wcout << MomoAL1SVersion << std::endl;
		PrintCharaImage();
	}

	constexpr MenuFunction MenuFunctionPointers[] = 
	{
		Menu_LoadKeyMaps, Menu_SelectGamePlatform, Menu_PrintKeyMapsStates, Menu_StartWorking,
		Menu_SetControlHotkeys, Menu_SaveKeyMaps, Menu_AppendKeyMaps, Menu_ClearKeyMaps
	};
}

using namespace MomoAL1S_Menu;

void* MomoAL1S_StartMenu()
{
	StartMenuStart_x();
	print_menu(StartMenuList, sizeof(StartMenuList) / sizeof(StartMenuList[0]));
	while(true)
	{
		wchar_t wc = conio_getwch();
		static_assert(sizeof(MenuFunctionPointers) / sizeof(MenuFunctionPointers[0]) == 8, "MenuFunction List Changed.");
		if(wc >= L'1' && wc <= L'8') return reinterpret_cast<void*>(MenuFunctionPointers[wc - L'1']);
		else if (wc == L'0' || conio_is_stop(wc)) { StartMenuExit_x(); return nullptr; }
	}
	return reinterpret_cast<void*>(MomoAL1S_StartMenu);
}
