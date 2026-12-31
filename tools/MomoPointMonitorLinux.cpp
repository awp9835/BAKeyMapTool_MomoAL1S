#include <iostream>
#include <clocale>
#include <fstream>
#include <cstdlib>

static int StartWorking();
static void InitX11DisplayLink() ;
static void DistroyX11DisplayLink() ;

int main()
{
	//-lX11
	if (setlocale(LC_CTYPE, "C.UTF-8") != nullptr) std::locale::global(std::locale("C.UTF-8"));
	else { setlocale(LC_CTYPE, ""); std::locale::global(std::locale("")); }
	std::wcin.imbue(std::locale());
	std::wcout.imbue(std::locale());
	std::wcerr.imbue(std::locale());
	std::wclog.imbue(std::locale());
	InitX11DisplayLink() ;
	int retv =  StartWorking();
	DistroyX11DisplayLink();
	return retv;
}

#include <chrono>
#include <thread>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xatom.h>

#ifdef max
#undef max
#endif

// SOME X11-WIN32 TYPEDEF
typedef int32_t LONG, *LPLONG;
typedef struct tagPOINT {LONG x; LONG y;} POINT, *PPOINT, *LPPOINT;

typedef struct stX11GetWindowPropertyResult
{
Atom type;
int format;
unsigned long nitems, bytes;
unsigned char* prop;
} X11GetWindowPropertyResult;

typedef struct stX11QueryPointerResult
{
	Window root, child;
	int x, y, wx, wy;
	unsigned int states; 
} X11QueryPointerResult;

// X11 GLOBAL
Display* LinkedX11Display;
Atom XQueryAtomList [4];

static int GlobalX11ErrorHandler(Display *d, XErrorEvent *e) 
{ 
	if(d != nullptr && e->error_code != BadWindow) 
	{
		std:: wcerr << L"X11 Error - Code: " << e->error_code  <<std::endl;
	}
	return 0;
}

static bool CheckX11DesktopEnvironment(bool printerror)
{
	constexpr char const* cmd = "echo $XDG_SESSION_TYPE"; 
	constexpr char const* nodesktop = "Error - Xorg/X11 desktop not found"; 
	constexpr char const* errorwl = "Error - Xorg/X11 is required, but the current desktop is based on Wayland"; 
	constexpr char const* strx11 = "x11" , * strwl = "wayland";
	constexpr size_t bfsize = 0x20;
	FILE *fp = popen(cmd, "r"); 
	if (fp != nullptr)
	{
		char bf[bfsize]; memset(bf, 0 , bfsize);
		if(fgets(bf, bfsize, fp) != nullptr)
		{
			pclose(fp);
			size_t len = std::strlen(bf);
			if(len >= std::strlen(strx11) && strncmp(strx11, bf, std::strlen(strx11)) == 0) return true;
			else if (len >= std::strlen(strwl) && strncmp(strwl, bf, std::strlen(strwl)) == 0) 
			{
				if(printerror) std::wcerr << errorwl << std::endl; 
				return false;
			}
		}
		else pclose(fp);
	}
	if(printerror) std::wcerr << nodesktop << std::endl;
	return false;
}
static void InternX11Atoms()
{
	memset(XQueryAtomList, 0, sizeof(XQueryAtomList));
	char XAtomName_0 [] = "_NET_CLIENT_LIST", XAtomName_1 [] = "WM_CLASS";
	char XAtomName_2 [] = "_NET_WM_NAME", XAtomName_3 [] = "WM_NAME";
	char* XAtomNameList[0x4] = {XAtomName_0, XAtomName_1, XAtomName_2 , XAtomName_3};
	static_assert(sizeof(XAtomNameList) / sizeof(XAtomNameList[0]) == sizeof(XQueryAtomList) / sizeof(XQueryAtomList[0]),
		"XAtomNameList[A], XQueryAtomList[B], A == B : false");
	XInternAtoms(LinkedX11Display, XAtomNameList, sizeof(XQueryAtomList) / sizeof(XQueryAtomList[0]), False, XQueryAtomList);
}
static void InitX11DisplayLink() 
{
	CheckX11DesktopEnvironment(true);
	LinkedX11Display = XOpenDisplay(nullptr);
	XSetErrorHandler(GlobalX11ErrorHandler);
	if (LinkedX11Display == nullptr) LinkedX11Display = XOpenDisplay(":0");
	if (LinkedX11Display == nullptr) std::wcerr<< "X11 Error - XOpenDisplay(\":0\") failed" <<std::endl;
	InternX11Atoms();
};
static void DistroyX11DisplayLink() 
{
	if (LinkedX11Display != nullptr) 
	{
		XTestDiscard(LinkedX11Display);
		XCloseDisplay(LinkedX11Display);
	}
};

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
#undef _CRT_SECURE_NO_WARNINGS

static void PrintTitleAndClassName(Window win) 
{
	X11GetWindowPropertyResult r; 
	if (XGetWindowProperty(LinkedX11Display, win, XQueryAtomList[2], 0, -1, False, AnyPropertyType,
		&r.type, &r.format, &r.nitems, &r.bytes, &r.prop) == Success && r.prop != nullptr)
	{
		char *name = reinterpret_cast<char *>(r.prop);
		std::wcout << L"Title (_NET_WM_NAME): " << name << std::endl;
		XFree(name); 
	}
	if (XGetWindowProperty(LinkedX11Display, win, XQueryAtomList[3], 0, -1, False, AnyPropertyType,
		&r.type, &r.format, &r.nitems, &r.bytes, &r.prop) == Success && r.prop != nullptr)
	{
		char *name = reinterpret_cast<char *>(r.prop);
		std::wcout << L"Title (_WM_NAME): " << name << std::endl;
		XFree(name); 
	}
	if (XGetWindowProperty(LinkedX11Display, win, XQueryAtomList[1], 0, -1, False, AnyPropertyType,
		&r.type, &r.format, &r.nitems, &r.bytes, &r.prop) == Success && r.prop != nullptr)
	{
		char *name = reinterpret_cast<char *>(r.prop);
		std::wcout << L"Class (WM_CLASS): " << name << std::endl;
		XFree(name);
	}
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

static void PrintMouseCursors(Window win,const X11QueryPointerResult* qprptr)
{
	const X11QueryPointerResult &qpr = *qprptr;
	POINT deskpos{qpr.x, qpr.y}, gamepos{qpr.wx, qpr.wy};
	XWindowAttributes attr;
	if(XGetWindowAttributes(LinkedX11Display, win, &attr) == 0)
	{
		std::wcerr << L"Error - XGetWindowAttributes failed. " << std::endl;
		return;
	} 
	PrintCursorPos(L"The game area size", attr.width, attr.height);
	PrintCursorPos(L"At the whole desktop", deskpos);
	PrintCursorPos(L"At the game area", gamepos);
	double normx = (double)gamepos.x / (double)(attr.width);
	double normy = (double)gamepos.y / (double)(attr.height);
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
		Window forewin = 0; int revert = 0;
		if(XGetInputFocus(LinkedX11Display, &forewin, &revert) == 0) std::wcerr << L"Error - XGetInputFocus Failed. " << std::endl;

		X11QueryPointerResult qpr{0};
		if(XQueryPointer(LinkedX11Display, (forewin != 0) ? forewin : DefaultRootWindow(LinkedX11Display), &qpr.root,
			&qpr.child, &qpr.x, &qpr.y, &qpr.wx, &qpr.wy, &qpr.states) == 0)		
		{
			std::wcerr << L"Error - XQueryPointer Failed. " << std::endl;
			std::this_thread::sleep_for(std::chrono::milliseconds(1000));
			continue;
		}
		bool leftdown = ((qpr.states & Button1Mask) != 0);
		bool rightdown = ((qpr.states & Button3Mask) != 0);
		if (!lastdown && leftdown && rightdown)
		{
			PrintCurrentTime();
			if(forewin != 0) PrintTitleAndClassName(forewin);
			PrintMouseCursors(forewin, &qpr);
			std::wcout << std::endl;
		}
		lastdown = leftdown && rightdown;
		std::this_thread::sleep_for(std::chrono::milliseconds(10));
	}

	return 0;
}

