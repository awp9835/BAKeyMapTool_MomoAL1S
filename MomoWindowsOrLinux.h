#pragma once

#define MOMO_WINDOWS_OR_LINUX_VERSION 202603L

#ifdef	_WIN32
	// Win32 Header
	#include <Windows.h>

	//CALL BEFORE EXIT!
	inline void ExitMomoWindowsOrLinux() {};

	inline bool ReinitMomoWindowsOrLinux() { return true; };
	inline HWND FindFirstChildWindow(HWND hwnd) 
	{
		return FindWindowExW(hwnd, (HWND)NULL, nullptr, nullptr);
	}
	inline bool IsForegroundWindow(HWND hwnd)
	{
		return GetForegroundWindow() == hwnd;
	}
#else
	//Link -lX11 -lXtst
	
	//CALL BEFORE EXIT!
	extern void ExitMomoWindowsOrLinux();

	//TRY IF NOT WORK!
	extern bool ReinitMomoWindowsOrLinux();

	#include <cstdint>
	
	#define VK_LBUTTON 0x01
	#define VK_RBUTTON 0x02
	#define VK_MBUTTON 0x04
	#define VK_XBUTTON1 0x05
	#define VK_XBUTTON2 0x06
	#define VK_BACK 0x08
	#define VK_TAB 0x09
	#define VK_RETURN 0x0D
	#define VK_SHIFT 0x10
	#define VK_CONTROL 0x11
	#define VK_MENU 0x12
	#define VK_PAUSE 0x13
	#define VK_CAPITAL 0x14
	#define VK_ESCAPE 0x1B
	#define VK_SPACE 0x20
	#define VK_PRIOR 0x21
	#define VK_NEXT 0x22
	#define VK_END 0x23
	#define VK_HOME 0x24
	#define VK_LEFT 0x25
	#define VK_UP 0x26
	#define VK_RIGHT 0x27
	#define VK_DOWN 0x28
	#define VK_EXECUTE 0x2B
	#define VK_SNAPSHOT 0x2C
	#define VK_INSERT 0x2D
	#define VK_DELETE 0x2E

	#define VK_NUMPAD0 0x60
	#define VK_NUMPAD1 0x61
	#define VK_NUMPAD2 0x62
	#define VK_NUMPAD3 0x63
	#define VK_NUMPAD4 0x64
	#define VK_NUMPAD5 0x65
	#define VK_NUMPAD6 0x66
	#define VK_NUMPAD7 0x67
	#define VK_NUMPAD8 0x68
	#define VK_NUMPAD9 0x69
	#define VK_MULTIPLY 0x6A
	#define VK_ADD 0x6B
	#define VK_SEPARATOR 0x6C
	#define VK_SUBTRACT 0x6D
	#define VK_DECIMAL 0x6E
	#define VK_DIVIDE 0x6F
	#define VK_F1 0x70
	#define VK_F2 0x71
	#define VK_F3 0x72
	#define VK_F4 0x73
	#define VK_F5 0x74
	#define VK_F6 0x75
	#define VK_F7 0x76
	#define VK_F8 0x77
	#define VK_F9 0x78
	#define VK_F10 0x79
	#define VK_F11 0x7A
	#define VK_F12 0x7B
	
	#define VK_NUMLOCK 0x90
	#define VK_SCROLL 0x91

	#define VK_LSHIFT 0xA0
	#define VK_RSHIFT 0xA1
	#define VK_LCONTROL 0xA2
	#define VK_RCONTROL 0xA3
	#define VK_LMENU 0xA4
	#define VK_RMENU 0xA5

	#define VK_OEM_1 0xBA
	#define VK_OEM_PLUS 0xBB
	#define VK_OEM_COMMA 0xBC
	#define VK_OEM_MINUS 0xBD
	#define VK_OEM_PERIOD 0xBE
	#define VK_OEM_2 0xBF
	#define VK_OEM_3 0xC0
	#define VK_OEM_4 0xDB
	#define VK_OEM_5 0xDC
	#define VK_OEM_6 0xDD
	#define VK_OEM_7 0xDE
	#define VK_OEM_8 0xDF
	#define VK_OEM_AX 0xE1
	#define VK_OEM_102 0xE2

	#define MAPVK_VK_TO_VSC 0x0
	#define MAPVK_VSC_TO_VK 0x1
	#define MAPVK_VK_TO_CHAR 0x2
	#define MAPVK_VSC_TO_VK_EX 0x3
	#define MAPVK_VK_TO_VSC_EX 0x4

	#define KEYEVENTF_EXTENDEDKEY 0x0001
	#define KEYEVENTF_KEYUP 0x0002
	#define KEYEVENTF_UNICODE 0x0004
	#define KEYEVENTF_SCANCODE 0x0008

	#define MOUSEEVENTF_ABSOLUTE 0x8000
	#define MOUSEEVENTF_MOVE 0x0001
	#define MOUSEEVENTF_LEFTDOWN 0x0002
	#define MOUSEEVENTF_LEFTUP 0x0004
	#define MOUSEEVENTF_RIGHTDOWN 0x0008
	#define MOUSEEVENTF_RIGHTUP 0x0010
	#define MOUSEEVENTF_MIDDLEDOWN 0x0020
	#define MOUSEEVENTF_MIDDLEUP 0x0040
	#define MOUSEEVENTF_XDOWN 0x0080
	#define MOUSEEVENTF_XUP 0x0100
	#define MOUSEEVENTF_WHEEL 0x0800
	#define MOUSEEVENTF_HWHEEL 0x1000
	#define WHEEL_DELTA 0x78
	#define XBUTTON1 0x0001
	#define XBUTTON2 0x0002

	#define _wcsicmp wcscasecmp
	#define _wcsnicmp wcsncasecmp
	#define _stricmp strcasecmp
	#define _strnicmp strncasecmp
	

#ifdef NAMESPACE_MOMO_WINDOWS_OR_LINUX
namespace MomoWindowsOrLinux
{
#endif  //NAMESPACE_MOMO_WINDOWS_OR_LINUX
	
	//	WIN32 TYPEDEF
	typedef void VOID, *LPVOID;
	typedef char CHAR, *PCHAR, *PCH, *LPCH, *PSTR, *LPSTR;
	typedef const CHAR  *PCCH, *LPCCH, *PCSTR, *LPCSTR;
	typedef wchar_t WCHAR, *PWCHAR, *PWCH, *LPWCH, *PWSTR, *LPWSTR;
	typedef const WCHAR *PCWCH, *LPCWCH, *PCWSTR, *LPCWSTR;
	typedef int BOOL;
	typedef int INT, *PINT, *LPINT;
	typedef unsigned int UINT, *PUINT, *LPUINT;
	typedef int16_t SHORT;
	typedef int32_t LONG, *LPLONG;
	typedef unsigned char BYTE;
	typedef uint16_t WORD, *PWORD, *LPWORD;
	typedef uint32_t DWORD, *PDWORD, *LPDWORD;
	typedef float FLOAT, *PFLOAT;
	typedef BYTE *PBYTE, *LPBYTE;
	typedef uint64_t ULONG_PTR;

	//	X11 TYPEDEF
	typedef unsigned long X11ID; 
	typedef X11ID X11Window, X11KeySym;
	typedef unsigned char X11KeyCode;
	typedef X11Window HWND;

	//	WIN32 TYPEDEF
	typedef struct tagRECT {LONG left; LONG top; LONG right; LONG bottom;} RECT, *PRECT, *LPRECT;
	typedef struct tagPOINT {LONG x; LONG y;} POINT, *PPOINT, *LPPOINT;

	//	WIN32 USER FUNCTION
	extern VOID Sleep(DWORD dwMilliseconds);
	extern HWND FindWindowW(LPCWSTR lpClassName, LPCWSTR lpWindowName);
	extern HWND FindWindowA(LPCSTR lpClassName, LPCSTR lpWindowName);
	
	extern BOOL IsWindow(HWND hWnd);
	extern BOOL GetClientRect(HWND hWnd,LPRECT lpRect);
	extern BOOL ClientToScreen(HWND hWnd,LPPOINT lpPoint);

	extern UINT MapVirtualKeyA(UINT uCode,UINT uMapType);
	extern SHORT GetAsyncKeyState(int vKey);
	extern SHORT VkKeyScanA(CHAR ch);
	extern VOID keybd_event(BYTE bVk, BYTE bScan, DWORD dwFlags, ULONG_PTR dwExtraInfo);
	extern VOID mouse_event(DWORD dwFlags, DWORD dx, DWORD dy, DWORD dwData, ULONG_PTR dwExtraInfo);
	extern BOOL SetCursorPos(int X, int Y);
	extern BOOL GetCursorPos(LPPOINT lpPoint);
	extern HWND FindFirstChildWindow(HWND hwnd);
	extern bool IsForegroundWindow(HWND hwnd);
#ifdef NAMESPACE_MOMO_WINDOWS_OR_LINUX
	inline HWND FindWindow(LPCWSTR lpClassName, LPCWSTR lpWindowName) {return FindWindowW(lpClassName, lpWindowName);}
	inline HWND FindWindow(LPCSTR lpClassName, LPCSTR lpWindowName) {return FindWindowA(lpClassName, lpWindowName);}
};
#endif  //NAMESPACE_MOMO_WINDOWS_OR_LINUX

#endif  // _WIN32 #else



