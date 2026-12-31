#include "AL1SKei.h"
#include <iostream>
#include <clocale>
#include <fstream>
#include <cstdlib>

typedef void* (*MenuFunction) (void) ; 
extern void* MomoAL1S_StartMenu();
int main()
{
#ifdef _WIN32
	system("chcp 65001");
	try
	{
		if (setlocale(LC_CTYPE, ".UTF-8") != nullptr) std::locale::global(std::locale(std::locale(), ".UTF-8", std::locale::ctype));
		else { setlocale(LC_CTYPE, ""); std::locale::global(std::locale(std::locale(), "", std::locale::ctype)); }
	}
	catch(const std::exception&) 
	{	
	#if defined(__MINGW32__) || defined(__MINGW64__)
		std::wcerr << L"Info - This version is built with MinGW-w64" << std::endl;
	#else
		std::wcerr << L"Warning - Not Recommended System Version" << std::endl;
	#endif
	}
#else
	// -lstdc++fs -lX11 -lXtst
	if (setlocale(LC_CTYPE, "C.UTF-8") != nullptr) std::locale::global(std::locale("C.UTF-8"));
	else { setlocale(LC_CTYPE, ""); std::locale::global(std::locale("")); }
#endif
	std::wcin.imbue(std::locale()); 
	std::wcout.imbue(std::locale());
	std::wcerr.imbue(std::locale());
	std::wclog.imbue(std::locale());

	typedef void* (*MenuFunction) (void);
	MenuFunction menu = MomoAL1S_StartMenu;
	while(menu != nullptr) menu = reinterpret_cast<MenuFunction>((*menu)());
	ExitMomoWindowsOrLinux();
	return 0;
}

