#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <vector>
#include <string>

#include "MomoConsoleUp.h"

#ifdef _WIN32
#include <Windows.h>
#include <conio.h>
#include <commdlg.h>
#define PATH_MAX 0x8000
#else
#include <termios.h>
#include <limits.h>
#endif

#ifdef min
#undef min
#endif
#include "MomoStringTools.h"

#ifdef _WIN32
void console_clear_screen() { system("cls"); }
wchar_t conio_getwch() { return (wchar_t)_getwch(); }

const wchar_t* browse_filepath_temp(bool save,	const wchar_t* win32_filter_ws, const wchar_t* win32_default_ext)
{
	static std::wstring pathws;
	pathws = browse_filepath(save, win32_filter_ws, win32_default_ext);
	return !pathws.empty() ? pathws.data() : nullptr;
}

std::wstring browse_filepath(bool save,	const wchar_t* win32_filter_ws, const wchar_t* win32_default_ext)
{
	std::vector<wchar_t> buffer = std::vector<wchar_t>(PATH_MAX);
	buffer[0] = buffer[PATH_MAX - 1] = 0;
	OPENFILENAMEW ofn;
	memset(&ofn, 0, sizeof(OPENFILENAMEW));
	ofn.lStructSize = sizeof(OPENFILENAMEW);
	ofn.lpstrFilter = win32_filter_ws;
	ofn.lpstrFile = buffer.data();
	ofn.nMaxFile = PATH_MAX;
	ofn.lpstrInitialDir = L".\\";
	ofn.lpstrDefExt = win32_default_ext;
	ofn.Flags = (DWORD)(OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR | (save ? OFN_OVERWRITEPROMPT : OFN_FILEMUSTEXIST));
	bool succeed = (save ? GetSaveFileNameW(&ofn) : GetOpenFileNameW(&ofn)) != 0;
	return succeed ? std::wstring(buffer.data()) : std::wstring();
}
#else

#if __cplusplus >= 201703
#include <filesystem>
namespace stdfs = std::filesystem;
#else 
#include <experimental/filesystem>
namespace stdfs = std::experimental::filesystem;
#endif

#include <queue>
#include <assert.h>

void console_clear_screen() { system("clear"); }

static std::queue<wchar_t> MomoConsoleUP_TranslatorQueue;
static size_t translate_function_key(wint_t* carr)
{
	// TEMP CODE 0: ESC 
	// 1-4: INS DEL PGUP PGDN
	// 5-12 :F5-F12 
	// 13-16: F1-F4
	// 17-22:  HOME END UP DOWN LEFT RIGHT
	static constexpr const char codeid[23] = { 0x1b, 0x32, 0x33, 0x35, 0x36,
		0x35, 0x37, 0x38, 0x39, 0x30, 0x31, 0x33, 0x34, 0x50, 0x51, 0x52, 0x53,
		0x48, 0x46, 0x41, 0x42, 0x44, 0x43 };
	short cblen = 0, idpos = 0, fnpos = 0, gmin = 0, gmax = 0;
	//STEP1 - GET RANGE
	if (carr[0] == 0x4f) { idpos = 1; cblen = 2; gmin = 13; gmax = 16; }
	else if (carr[0] == 0x5b)
	{
		if (carr[1] >= 0x41 || carr[1] <= 48) { idpos = 1; cblen = 2; gmin = 17; gmax = 22; }
		else if (carr[2] == 0x7e) { idpos = 1; cblen = 3; gmin = 1; gmax = 4; }
		else if (carr[1] == 0x31)
		{
			if (carr[3] == 0x7e) { idpos = 2; cblen = 4; gmin = 5; gmax = 8; }
			else if (carr[2] == 0x3b) { fnpos = 3; idpos = 4; cblen = 5; gmin = 13; gmax = 22; }
			else if (carr[3] == 0x3b && carr[5] == 0x7e) { fnpos = 4; idpos = 2; cblen = 6; gmin = 5; gmax = 8; }
		}
		else if (carr[1] == 0x32)
		{
			if (carr[3] == 0x7e) { idpos = 2; cblen = 4; gmin = 9; gmax = 12; }
			else if (carr[2] == 0x3b && carr[4] == 0x7e) { fnpos = 3; idpos = 1; cblen = 5; gmin = 1; gmax = 4; }
			else if (carr[3] == 0x3b && carr[5] == 0x7e) { fnpos = 4; idpos = 2; cblen = 6; gmin = 9; gmax = 12; }
		}
	}
	//STEP2 - GET INPUT KEY
	short code = 0;
	bool alt = false, ctrl = false, shift = false, fault = false;
	for (short i = gmin; i <= gmax; i++) if (carr[idpos] == (wint_t)codeid[i]) code = i;
	if (fnpos != 0)
	{
		if (carr[fnpos] >= 0x31 && carr[fnpos] <= 0x38)
		{
			wint_t delta = carr[fnpos] - (wint_t)0x31;
			alt = (delta & 0x2) != 0;
			ctrl = !alt && (delta & 0x4) != 0;
			shift = !alt && !ctrl && (delta & 0x1) != 0;
		}
		else fault = true;
	}
	std::queue<wchar_t> &mq = MomoConsoleUP_TranslatorQueue;
	if (code == 0 || fault) { mq.push(0x1b); return 0; }
	//STEP3 - TO CONIO GETWCH
	switch (code)
	{
	case 5: case 6: case 7: case 8: case 9: case 10: mq.push(0); mq.push(0x3a + code + (shift ? 0x19 : 0) + (ctrl ? 0x23 : 0) + (alt ? 0x2d : 0)); break;
	case 11: case 12: mq.push(0xe0); mq.push(0x7a + code + (shift ? 2 : 0) + (ctrl ? 4 : 0) + (alt ? 6 : 0)); break;
	case 13: case 14: case 15: case 16: mq.push(0); mq.push(0x2e + code + (shift ? 0x19 : 0) + (ctrl ? 0x23 : 0) + (alt ? 0x2d : 0)); break;
	case 1:   mq.push(alt ? 0 : 0xe0); mq.push((ctrl ? 0x92 : 0x52) + (alt ? 0x50 : 0)); break;
	case 2:   mq.push(alt ? 0 : 0xe0); mq.push((ctrl ? 0x93 : 0x53) + (alt ? 0x50 : 0)); break;
	case 3:   mq.push(alt ? 0 : 0xe0); mq.push((ctrl ? 0x86 : 0x49) + (alt ? 0x50 : 0)); break;
	case 4:   mq.push(alt ? 0 : 0xe0); mq.push((ctrl ? 0x76 : 0x51) + (alt ? 0x50 : 0)); break;
	case 17:  mq.push(alt ? 0 : 0xe0); mq.push((ctrl ? 0x77 : 0x47) + (alt ? 0x50 : 0)); break;
	case 18:  mq.push(alt ? 0 : 0xe0); mq.push((ctrl ? 0x75 : 0x4f) + (alt ? 0x50 : 0)); break;
	case 19:  mq.push(alt ? 0 : 0xe0); mq.push((ctrl ? 0x8d : 0x48) + (alt ? 0x50 : 0)); break;
	case 20:  mq.push(alt ? 0 : 0xe0); mq.push((ctrl ? 0x91 : 0x50) + (alt ? 0x50 : 0)); break;
	case 21:  mq.push(alt ? 0 : 0xe0); mq.push((ctrl ? 0x73 : 0x4b) + (alt ? 0x50 : 0)); break;
	case 22:  mq.push(alt ? 0 : 0xe0); mq.push((ctrl ? 0x74 : 0x4d) + (alt ? 0x50 : 0)); break;
	default: mq.push(0x1b); return 0;
	}
	return cblen;
}
wchar_t conio_getwch()
{
	//Ported getwch() from Windows to Linux
	std::queue<wchar_t> &mq = MomoConsoleUP_TranslatorQueue;
	constexpr size_t MaxTranslatorSize = 6;
	struct termios oldtm; tcgetattr(0, &oldtm);
	struct termios newtm = oldtm; newtm.c_lflag &= ~(ICANON | ECHO); 
	wint_t ch = 0;
	if (mq.empty()) { tcsetattr(0, TCSADRAIN, &newtm); ch = std::wcin.get(); }
	else { ch = (wint_t)mq.front(); mq.pop(); }
	if (ch == 0x1b) //ESC or Functions
	{
		newtm.c_cc[VMIN] = 0; tcsetattr(0, TCSADRAIN, &newtm); //non-block reading
		wint_t combo[MaxTranslatorSize] = { 0 };
		for (wint_t& cwi : combo) //non-block read most 6 wchars
		{
			cwi = mq.empty() ? std::wcin.get() : (wint_t)(mq.front() & 0x0000ffffu);
			if (!mq.empty()) mq.pop();
		} 
		size_t offset = translate_function_key(combo);
		//assert(!mq.empty());
		ch = (wint_t)mq.front(); mq.pop();
		while (offset < MaxTranslatorSize) //put back to the queue
		{
			if (combo[offset] != WEOF) MomoConsoleUP_TranslatorQueue.push((wchar_t)combo[offset]);
			offset++;
		}
	}
	else if(ch == 0x7f) ch = L'\b';
	else if(ch == L'\n') ch = L'\r';
	if (std::wcin.fail()) //sometimes std::wcin.eof() not work
	{ 
		std::wcin.clear(); //THEN MUST PUTBACK A WCHAR, OTHERWISE ALWAYS GET WEOF!
		std::wcin.putback(0).ignore(); //NECESSARY EXTRA STEP, DON'T REMOVE!
	}
	oldtm.c_lflag |= ICANON | ECHO; oldtm.c_cc[VMIN] = 1; //REPAIR, DON'T REMOVE! 
	tcsetattr(0, TCSADRAIN, &oldtm);
	return (wchar_t)ch;
}
const wchar_t* browse_filepath_temp(bool save, const wchar_t* zenity_filter_ws)
{
	static std::wstring pathws;
	pathws = browse_filepath(save, zenity_filter_ws);
	return !pathws.empty() ? pathws.data() : nullptr;
}
std::wstring browse_filepath(bool save, const wchar_t* zenity_filter_ws)
{
	std::string command{"zenity --file-selection --filename=\""};
	command.append((stdfs::current_path() /= "keymaps.kei").string()).append("\" ");
	if (save) command.append(" --save --confirm-overwrite ");
	if (zenity_filter_ws != nullptr)
	{
		size_t lenmax = wcstombs(nullptr, zenity_filter_ws, 0);
		if (lenmax != (size_t)(-1))
		{
			std::vector<char> filtersv = std::vector<char>(lenmax + 1);
			filtersv[0] = filtersv[lenmax] = 0;
			wcstombs(filtersv.data(), zenity_filter_ws, lenmax + 1);
			command.append(" --file-filter=\"").append(filtersv.data()).append("\" ");
		}
	}
	FILE* fpipe = popen(command.c_str(), "r");
	if (fpipe == nullptr)
	{
		std::wcerr << L"Error - zenity is not installed." << std::endl;
		return std::wstring();
	}
	std::vector<char> buffer = std::vector<char>(PATH_MAX);
	buffer[0] = buffer[PATH_MAX - 1] = 0;
	if (fgets(buffer.data(), PATH_MAX, fpipe) == nullptr) pclose(fpipe);
	else if (pclose(fpipe) == 0)
	{
		size_t len = strlen(buffer.data());
		if (len > 0 && buffer[len - 1] == '\n') buffer[len - 1] = 0;
		return stdfs::path(buffer.data()).wstring();
	}
	return std::wstring();
}
#endif


bool conio_is_stop(wchar_t wc) { return wc == 0x03 || wc == 0x1b; }
std::wstring wcin_getline_trim(bool nonspace)
{
	std::wstring inputws;
	do {
		std::getline(std::wcin, inputws);
		auto trstr = MomoStringTools<wchar_t>::trim(inputws);
		inputws = inputws.substr(trstr.first, trstr.second - trstr.first);
	} while (nonspace && inputws.empty());
	return inputws;
}
wchar_t press_to_continue(const wchar_t* info)
{
	if (info != nullptr) std::wcout << info << std::endl;
	return conio_getwch();
}

wchar_t press_specified_to_continue(const wchar_t *wcharset, const wchar_t *info)
{
	if (info != nullptr) std::wcout << info << std::endl;
	size_t len = wcslen(wcharset);
	wchar_t wc = conio_getwch();
	while(wc != 0)
	{
		for(size_t i = 0; i < len; i++) if(wc == wcharset[i]) return wc;
		wc = conio_getwch();
	}
	return 0;
}

std::wstring press_enter_to_continue(const wchar_t* info)
{
	if (info != nullptr) std::wcout << info << std::endl;
	return wcin_getline_trim(false);
}

