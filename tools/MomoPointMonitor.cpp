#include <Windows.h>
#include <locale>
#include <iostream>

static int StartWorking();
int main()
{
	system("chcp 65001");
	try
	{
		if (setlocale(LC_CTYPE, ".UTF-8") != nullptr) std::locale::global(std::locale(std::locale(), ".UTF-8", std::locale::ctype));
		else { setlocale(LC_CTYPE, ""); std::locale::global(std::locale(std::locale(), "", std::locale::ctype)); }
	}
	catch (const std::exception&)
	{
	#if defined(__MINGW32__) || defined(__MINGW64__)
		std::wcerr << L"Info - This version is built with MinGW-w64" << std::endl;
	#else
		std::wcerr << L"Warning - Not Recommended System Version" << std::endl;
	#endif
	}

	std::wcin.imbue(std::locale());
	std::wcout.imbue(std::locale());
	std::wcerr.imbue(std::locale());
	std::wclog.imbue(std::locale());

	return StartWorking();
}

#include <chrono>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <cstdint>
#ifdef max
#undef max
#endif


static void PrintCurrentTime() 
{
	auto now = std::chrono::system_clock::now();
	time_t nowtimet = std::chrono::system_clock::to_time_t(now);

	//tm nowtm = *std::localtime(&nowtimet); is abandond 
	tm nowtm{0};
#ifdef _WIN32
	if (localtime_s(&nowtm, &nowtimet)) return;  //if(error) return;
#else
	if (localtime_r(&nowtimet, &nowtm) == nullptr) return; //if(!ptr) return;
#endif // _WIN32
	std::wcout << L"Time: " << std::put_time(&nowtm, L"%X") << std::endl;
}

static void PrintTitleAndClassName(HWND hwnd) 
{
	if (!IsWindow(hwnd)) return;
	std::wcout << L"Handle of the window (HWND): " << (uint64_t)hwnd << std::endl;
	auto bfsize = std::max(GetWindowTextLengthW(hwnd) + 1 , 0x100);
	std::vector<wchar_t> buffer((size_t)bfsize);
	if (GetWindowTextW(hwnd, buffer.data(), bfsize) != 0 ) std::wcout << L"Title: " << buffer.data() << std::endl;
	if (GetClassNameW(hwnd, buffer.data(), bfsize) != 0) std::wcout << L"Class: " << buffer.data() << std::endl;
}

static HWND GetFinalChildWindow(HWND root)
{
	HWND child = root;
	while (child != (HWND)0)
	{
		root = child;
		child = FindWindowExW(root, (HWND)0, nullptr, nullptr);
	}
	return root;
}

inline static void PrintCursorPos(const wchar_t* title, int x, int y)
{
	std::wcout << title << L":\t" << x  << L", "	<< y  << std::endl;
}
inline static void PrintCursorPos(const wchar_t* title, double x, double y)
{
	std::wcout << title << L":\t" 
		<< round(x * 100000.0) / 100000.0 << L", "
		<< round(y * 100000.0) / 100000.0 << std::endl;
}
inline static void PrintCursorPos(const wchar_t* title, POINT p)
{
	PrintCursorPos(title, (int)(p.x), (int)(p.y));
}

static void PrintMouseCursors(HWND root)
{
	POINT deskpos{0};
	if (!GetCursorPos(&deskpos))
	{
		std::wcerr << L"Error - GetCursorPos failed. " << std::endl;
		return;
	}

	POINT clientpos = deskpos;
	if (!ScreenToClient(root, &clientpos)) return;
	
	RECT arearect{0};
	if (GetClientRect(root, &arearect))
	{
		PrintCursorPos(L"The client area size",
			(int)(arearect.right - arearect.left), (int)(arearect.bottom - arearect.top));
	}

	HWND gamearea = GetFinalChildWindow(root);
	if (gamearea == (HWND)0) return;
	if (!GetClientRect(gamearea, &arearect))
	{
		std::wcerr << L"Error - GetClientRect failed. " << std::endl;
		return;
	}
	int gamewidth = arearect.right - arearect.left, gameheight = arearect.bottom - arearect.top;
	PrintCursorPos(L"The game area size", gamewidth, gameheight);

	POINT gamepos = deskpos;
	if (!ScreenToClient(gamearea, &gamepos)) gamepos = clientpos;
	PrintCursorPos(L"At the whole desktop", deskpos);
	PrintCursorPos(L"At the client area", clientpos);
	PrintCursorPos(L"At the game area", gamepos);

	double normx = (double)gamepos.x / (double)(gamewidth);
	double normy = (double)gamepos.y / (double)(gameheight);
	PrintCursorPos(L"At the normalized zoom", normx, normy);
	PrintCursorPos(L"At the 1600,900 zoom", normx * 1600.0, normy * 900.0);
	PrintCursorPos(L"At the 2560,1440 zoom", normx * 2560.0, normy * 1440.0);
	PrintCursorPos(L"At the 3840,2160 zoom", normx * 3840.0, normy * 2160.0);
	PrintCursorPos(L"At the 1920,1080 zoom", normx * 1920.0, normy * 1080.0);
	PrintCursorPos(L"At the default zoom", normx * 1920.0, normy * 1080.0);
}

static int StartWorking() 
{
	std::wcout << L"MomoAL1S Point Monitor of MomoAL1S V0.4\n";
	std::wcout << L"提示：同时按下鼠标左键和右键以获取点位坐标。\n";
	std::wcout << L"Hint: Press left and right mouse buttons together to pick up coordinates.\n" << std::endl;
	bool lastdown = false;
	while (true) 
	{
		bool leftdown = GetAsyncKeyState(VK_LBUTTON) < 0;
		bool rightdown = GetAsyncKeyState(VK_RBUTTON) < 0;
		if (!lastdown && leftdown && rightdown)
		{
			PrintCurrentTime();
			HWND forewin = GetForegroundWindow();
			PrintTitleAndClassName(forewin);
			PrintMouseCursors(forewin);
			std::wcout << std::endl;
		}
		lastdown = leftdown && rightdown;
		Sleep(10);
	}

	return 0;
}

