#pragma once

#ifdef BUILD_CHINESE_VERSION
#define MENU_STR_LEAD L""
typedef wchar_t menu_char_type;
#else 
#define MENU_STR_LEAD
typedef char menu_char_type;
#endif

namespace MomoAL1S_Menu
{
	constexpr auto FILENAME_SAVE_KEYMAPS = L"autosaved_momoal1s.kei";
#ifdef _WIN32
	constexpr auto FILENAME_SAVE_CONFIG = L"win_momoal1s.cfg";
#else
	constexpr auto FILENAME_SAVE_CONFIG = L"linux_momoal1s.cfg";
#endif
	constexpr auto AVAILABLE_KEY_LIST_OUTPUT = "\nA-Z 0-9 F1-F12 Num0-Num9 Num. Num/ Num- `-=[]\\;',./*+\n"
		"Tab CapsLock Esc Space Backspace Enter Up Left Down Right NumLock\n"
		"Shift Ctrl Alt LeftShift LeftCtrl LeftAlt RightShift RightCtrl RightAlt\n"
		"PrintScreen ScrollLock Pause Insert Delete Home End PageUp PageDown\n";

#ifdef BUILD_CHINESE_VERSION
	constexpr const menu_char_type* MomoAL1SVersion = MENU_STR_LEAD "MomoAL1S V0.4 简体中文版";
#else 
	constexpr const menu_char_type* MomoAL1SVersion = MENU_STR_LEAD "MomoAL1S V0.4 Original";
#endif
}

#ifdef BUILD_CHINESE_VERSION
namespace MomoAL1S_Menu
{
	#define MomoAL1SCoreName "MomoAL1S核心程序" //don't use constexpr
	#define MomoAL1SCoreNameFileTypeName "MomoAL1S按键映射文件"

	constexpr auto MenuStr_Complete = MENU_STR_LEAD "操作完成。";
	constexpr auto MenuStr_Appending = MENU_STR_LEAD "正在附加 ";
	constexpr auto MenuStr_Loading = MENU_STR_LEAD "正在载入 ";
	constexpr auto MenuStr_InvalidPath = MENU_STR_LEAD "无效的文件路径，操作取消。";
	constexpr auto MenuStr_NoFileSelected = MENU_STR_LEAD "未选择文件，操作取消。";
	constexpr auto MenuStr_InputTitle = MENU_STR_LEAD "输入窗口标题（区分大小写）：";
	constexpr auto MenuStr_InputSpareTitle = MENU_STR_LEAD "输入备用窗口标题（可选，区分大小写）：";
	constexpr auto MenuStr_ClearConfirm = MENU_STR_LEAD "是否清空当前按键映射？（Y：是 / N：否）";
	constexpr auto MenuStr_Cleared = MENU_STR_LEAD "已清空当前按键映射。";
	constexpr auto MenuStr_Cancel = MENU_STR_LEAD "操作取消。";
	constexpr auto MenuStr_SavingFile = MENU_STR_LEAD "正在保存到文件：";
	constexpr auto MenuStr_HighestPriority = MENU_STR_LEAD "优先识别游戏平台：";
	constexpr auto MenuStr_UserPriority = MENU_STR_LEAD "优先识别窗口标题：";
	constexpr auto MenuStr_OtherPlatformsAre = MENU_STR_LEAD "否则识别备用游戏平台：";
	constexpr auto MenuStr_AvailablePlatformsAre = MENU_STR_LEAD "选择游戏平台：";
	constexpr auto MenuStr_PlatformByInput = MENU_STR_LEAD "根据用户输入自动识别窗口";
	constexpr auto MenuStr_NoPlatformSelected = MENU_STR_LEAD "未选择平台，操作取消。";
	constexpr auto MenuStr_RetryKeyname = MENU_STR_LEAD "无效按键名称，请重试：";
	constexpr auto MenuStr_StopKeyIs = MENU_STR_LEAD "全局停止热键：";
	constexpr auto MenuStr_InputStopKey = MENU_STR_LEAD "输入全局停止热键名称：";
	constexpr auto MenuStr_AvailableKeys = MENU_STR_LEAD "可输入的按键名称：";
	constexpr auto MenuStr_CurrentMaps = MENU_STR_LEAD "当前按键映射：";
	constexpr auto MenuStr_CurrentHotkeys = MENU_STR_LEAD  "已映射的按键：";
	constexpr auto MenuStr_CoreWorking = MENU_STR_LEAD "MomoAL1S已启动，可在外部使用按键映射，按全局停止热键可立即中断，长按可停止。";
	constexpr auto MenuStr_ExitWorking = MENU_STR_LEAD MomoAL1SCoreName "已停止。";

	constexpr auto LStr_WaitWorking = L"\n按空格或Enter键可运行" MomoAL1SCoreName "，按其他键返回。";
	constexpr auto LStr_WaitPress = L"\n按任意键继续。";
	constexpr auto LStr_LongBreak = L"" MomoAL1SCoreName "已停止。按空格或Enter键可返回主菜单，按退格键可恢复。";
	

	static constexpr const menu_char_type* const StartMenuList[] =
	{
		MENU_STR_LEAD "MomoAL1S 主菜单\n",
		MENU_STR_LEAD "1 - 加载（重新加载）按键映射（utf-8编码文件）\n",
		MENU_STR_LEAD "2 - 选择优先识别的游戏平台\n",
		MENU_STR_LEAD "3 - 显示当前按键映射及设置\n",
		MENU_STR_LEAD "4 - 启动" MomoAL1SCoreName "\n",
		MENU_STR_LEAD "5 - 设置全局控制热键\n",
		MENU_STR_LEAD "6 - 保存当前按键映射（utf-8编码文件）\n",
		MENU_STR_LEAD "7 - 附加更多按键映射（utf-8编码文件）\n",
		MENU_STR_LEAD "8 - 清空当前按键映射\n",
		MENU_STR_LEAD "0 - 退出程序\n"
	};
}
#else
namespace MomoAL1S_Menu
{
	#define MomoAL1SCoreName "MomoAL1S core program" 
	#define MomoAL1SCoreNameFileTypeName "MomoAL1S Key Maps File"

	constexpr auto MenuStr_Complete = MENU_STR_LEAD "Operation complete.";
	constexpr auto MenuStr_Appending = MENU_STR_LEAD "Appending ";
	constexpr auto MenuStr_Loading = MENU_STR_LEAD "Loading ";
	constexpr auto MenuStr_InvalidPath = MENU_STR_LEAD "Invalid file path, Cancel.";
	constexpr auto MenuStr_NoFileSelected = MENU_STR_LEAD "No file selected, Cancel.";
	constexpr auto MenuStr_InputTitle = MENU_STR_LEAD "Input the window title (case sensitive): ";
	constexpr auto MenuStr_InputSpareTitle = MENU_STR_LEAD "Input another window title (optional, case sensitive): ";
	constexpr auto MenuStr_ClearConfirm = MENU_STR_LEAD "Do you want to clear current key-maps? (Y/N)";
	constexpr auto MenuStr_Cleared = MENU_STR_LEAD "All current key-maps have been cleared.";
	constexpr auto MenuStr_Cancel = MENU_STR_LEAD "Cancel.";
	constexpr auto MenuStr_SavingFile = MENU_STR_LEAD "Saving as file: ";
	constexpr auto MenuStr_HighestPriority = MENU_STR_LEAD "The highest priority game platform: ";
	constexpr auto MenuStr_UserPriority = MENU_STR_LEAD "The highest priority game platform: User Defined ";
	constexpr auto MenuStr_OtherPlatformsAre = MENU_STR_LEAD "Other spare game platforms: ";
	constexpr auto MenuStr_AvailablePlatformsAre = MENU_STR_LEAD "Available Game Platforms: ";
	constexpr auto MenuStr_PlatformByInput = MENU_STR_LEAD "Based on Game Window Names by User Input";
	constexpr auto MenuStr_NoPlatformSelected = MENU_STR_LEAD "No platform selected, Cancel.";
	constexpr auto MenuStr_RetryKeyname = MENU_STR_LEAD "Invalid key name, retry: ";
	constexpr auto MenuStr_StopKeyIs = MENU_STR_LEAD "The current global stop hotkey: ";
	constexpr auto MenuStr_InputStopKey = MENU_STR_LEAD "Input the global stop hotkey's name: ";
	constexpr auto MenuStr_AvailableKeys = MENU_STR_LEAD "Available key names: ";
	constexpr auto MenuStr_CurrentMaps = MENU_STR_LEAD "Current key-maps: ";
	constexpr auto MenuStr_CurrentHotkeys = MENU_STR_LEAD  "Current mapped hotkeys: ";
	constexpr auto MenuStr_CoreWorking = MENU_STR_LEAD "MomoAL1S is running, press hotkeys (outside the console) to do something, "
		"or press the stop hotkey to break immediately (long press to stop).";
	constexpr auto MenuStr_ExitWorking = MENU_STR_LEAD MomoAL1SCoreName " has stopped.";

	constexpr auto LStr_WaitWorking = L"\nPress Space or Enter to running the " MomoAL1SCoreName ", or other key to return.";
	constexpr auto LStr_WaitPress = L"\nPress any key to continue.";
	constexpr auto LStr_LongBreak = L"" MomoAL1SCoreName " has stopped. \nPress Space or Enter to return to the main menu, or press BackSpace to resume.";

	static constexpr const menu_char_type* const StartMenuList[] =
	{
		MENU_STR_LEAD "MomoAL1S Main Menu\n",
		MENU_STR_LEAD "1 - Load (Reload) key-maps from a utf-8 file.\n",
		MENU_STR_LEAD "2 - Select the highest priority game platform.\n",
		MENU_STR_LEAD "3 - Print current key-maps and states.\n",
		MENU_STR_LEAD "4 - Start running the " MomoAL1SCoreName ".\n",
		MENU_STR_LEAD "5 - Set global control hotkeys.\n",
		MENU_STR_LEAD "6 - Save key-maps to a utf-8 file.\n",
		MENU_STR_LEAD "7 - Append more key-maps from a utf-8 file.\n",
		MENU_STR_LEAD "8 - Clear current key-maps.\n",
		MENU_STR_LEAD "0 - Exit.\n"
	};
}

#endif