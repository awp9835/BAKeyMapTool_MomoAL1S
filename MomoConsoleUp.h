#pragma once
extern void console_clear_screen();
extern wchar_t conio_getwch();
extern bool conio_is_stop(wchar_t wc);

extern wchar_t press_to_continue(const wchar_t* info = L"\nPress any key to continue.");
extern wchar_t press_specified_to_continue(const wchar_t* wcharset, const wchar_t* info);

#ifdef _WIN32
extern const wchar_t* browse_filepath_temp(bool save, const wchar_t* win32_filter_ws = L"All Files\0*.*\0", const wchar_t* win32_default_ext = nullptr);
#else
extern const wchar_t* browse_filepath_temp(bool save, const wchar_t* zenity_filter_ws = nullptr);
#endif

#ifdef __cplusplus
#include <string>
	extern std::wstring wcin_getline_trim(bool nonspace = true);
	extern std::wstring  press_enter_to_continue(const wchar_t* info = L"\nPress Enter to continue.");
	#ifdef _WIN32
		extern std::wstring browse_filepath(bool save, const wchar_t* win32_filter_ws = L"All Files\0*.*\0", const wchar_t* win32_default_ext = nullptr);
	#else
		extern std::wstring browse_filepath(bool save, const wchar_t* zenity_filter_ws = nullptr);
	#endif
#endif


