#pragma once

namespace GAME_PLATFORM_WINDOWS_GROUP
{
#ifdef BUILD_CHINESE_VERSION
	constexpr const wchar_t* const GameClientNameList[] =
	{
		L"Blue Archive（Windows PC端）- 国际服",
		L"ブルーアーカイブ（Windows PC端）- 日服",
		L"蔚蓝档案（Windows PC端）- 简体中文服",
		L"Blue Archive（识别窗口名称）- 国际服",
		L"ブルーアーカイブ（识别窗口名称）- 日服",
		L"蔚蓝档案（识别窗口名称）- 简体中文服",
		L"模拟器（Mumu V5.7.0 - Qt5156）", //20260417 latest
		L"模拟器（BlueStacks v5.2.91.6503 - Qt672）", //20260417 latest
		L"使用桌面绝对坐标"
	}; //The Last Must Be Free Desktop.
#else
	constexpr const wchar_t* const GameClientNameList[] = 
	{
		L"Blue Archive (Windows PC) - Global Server",
		L"ブルーアーカイブ (Windows PC) - Japanese Server",
		L"蔚蓝档案 (Windows PC) - Simplified Chinese Server",
		L"Blue Archive (Window Name) - Global Server",
		L"ブルーアーカイブ (Window Name) - Japanese Server",
		L"蔚蓝档案 (Window Name) - Simplified Chinese Server",
		L"Android Emulator (Mumu V5.7.0 - Qt5156)", //20260417 latest
		L"Android Emulator (BlueStacks v5.2.91.6503 - Qt672)", //20260417 latest
		L"Free Desktop"
	}; //The Last Must Be Free Desktop.
#endif

	//[][0]: Class Name, [][0]: Window Name, [][2]:Window Name2
	constexpr const wchar_t* const GameWindowNameList[][3] = 
	{
		{L"UnityWndClass\0\0\0\0\0\0\0\0", L"Blue Archive", nullptr},
		{L"UnityWndClass\0\0\0\0\0\0\0\0", L"ブルーアーカイブ", L"BlueArchive"},
		{L"UnityWndClass\0\0\0\0\0\0\0\0", L"蔚蓝档案", nullptr},
		{nullptr, L"Blue Archive", nullptr},
		{nullptr, L"ブルーアーカイブ", L"BlueArchive"},
		{nullptr, L"蔚蓝档案", nullptr},
		{L"Qt5156QWindowIcon\0\0\0\0\0\0\0\0", nullptr, nullptr},
		{L"Qt672QWindowIcon\0\0\0\0\0\0\0\0", nullptr, nullptr},
		{nullptr, nullptr, nullptr}
	};
	constexpr bool MustForegroundList[] = { true, true, true, true, true, true, true, true, false};
	constexpr bool InChildWindowList[] = {false, false, false, true, true, true, true, true, false};
	constexpr auto GameClientListSize = sizeof(GameClientNameList) / sizeof(GameClientNameList[0]);
	constexpr auto FreeDesktopPlatformNumber = GameClientListSize;
	static_assert(sizeof(GameWindowNameList) / sizeof(GameWindowNameList[0]) == GameClientListSize, "GameWindowNameList is not matched to GameClientNameList.");
	static_assert(sizeof(MustForegroundList) / sizeof(MustForegroundList[0]) == GameClientListSize, "MustForegroundList is not matched to GameClientNameList.");
	static_assert(sizeof(InChildWindowList) / sizeof(InChildWindowList[0]) == GameClientListSize, "InChildWindowList is not matched to GameClientNameList.");
}

namespace GAME_PLATFORM_LINUX_GROUP
{
#ifdef BUILD_CHINESE_VERSION
	constexpr const wchar_t* const GameClientNameList[] =
	{
		L"蔚蓝档案（Linux X11 安卓模拟器）- 简体中文服",
		L"ブルーアーカイブ（Linux X11 安卓模拟器）- 日服",
		L"Blue Archive（Linux X11 安卓模拟器）- 国际服",
		L"使用X11桌面绝对坐标（不支持Wayland桌面）"
	}; //The Last Must Be Free Desktop.
#else
	constexpr const wchar_t* const GameClientNameList[] = 
	{
		L"蔚蓝档案 (Linux X11 Anbox) - Simplified Chinese Server",
		L"ブルーアーカイブ (Linux X11 Anbox) - Japanese Server",
		L"Blue Archive (Linux X11 Anbox) - Global Server",
		L"X11 Free Desktop (Wayland is not supported)"
	}; //The Last Must Be Free Desktop.
#endif
	//[][0]: Window Name, [][1]: Class Name, [][2]:Window Name2
	constexpr const wchar_t* const GameWindowNameList[][3] = 
	{
		{nullptr, L"蔚蓝档案", nullptr},
		{nullptr, L"ブルーアーカイブ", nullptr},
		{nullptr, L"Blue Archive", nullptr},
		{ nullptr, nullptr, nullptr }
	};
	constexpr bool MustForegroundList[] = { true, true, true, false};
	constexpr bool InChildWindowList[] = {true, true, true, false};
	constexpr auto GameClientListSize = sizeof(GameClientNameList) / sizeof(GameClientNameList[0]);
	constexpr auto FreeDesktopPlatformNumber = GameClientListSize;
	static_assert(sizeof(GameWindowNameList) / sizeof(GameWindowNameList[0]) == GameClientListSize, "GameWindowNameList is not matched to GameClientNameList.");
	static_assert(sizeof(MustForegroundList) / sizeof(MustForegroundList[0]) == GameClientListSize, "MustForegroundList is not matched to GameClientNameList.");
	static_assert(sizeof(InChildWindowList) / sizeof(InChildWindowList[0]) == GameClientListSize, "InChildWindowList is not matched to GameClientNameList.");
}