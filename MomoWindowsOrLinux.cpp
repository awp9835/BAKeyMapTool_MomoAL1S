#ifndef	_WIN32

#include "MomoWindowsOrLinux.h"
#include <thread>
#include <chrono>

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xatom.h>
#include <X11/extensions/XTest.h>
#include <cstdlib>
#include <iostream>
#include <cstring>
#include <chrono>
#include <vector>

#include <type_traits>
static_assert(std::is_same<X11ID, XID>::value, "MomoWindowsOrLinux.h: X11ID typedef Must Update");
static_assert(std::is_same<X11Window, Window>::value, "MomoWindowsOrLinux.h: X11Window typedef Must Update");
static_assert(std::is_same<X11KeySym, KeySym>::value, "MomoWindowsOrLinux.h: X11KeySym typedef Must Update");
static_assert(std::is_same<X11KeyCode, KeyCode>::value, "MomoWindowsOrLinux.h: X11KeyCode typedef Must Update");


#ifdef NAMESPACE_MOMO_WINDOWS_OR_LINUX
namespace MomoWindowsOrLinux
{
#endif  //NAMESPACE_MOMO_WINDOWS_OR_LINUX

constexpr const unsigned short KeySymQueryList[/*0x100*/] =
{
  /*     0       1       2       3       4       5       6       7       8       9       a       b       c       d       e       f  */
	0x0000, 0xfee9, 0xfeea, 0xff69, 0xfeeb, 0xfe00, 0xfe00, 0x0000,	0xff08, 0xff09, 0x0000, 0x0000, 0xff0b, 0xff0d, 0x0000, 0x0000,	//0_
	0xffe1, 0xffe3, 0xffe9, 0xff13, 0xffe5, 0xff27, 0x0000, 0x0000,	0x0000, 0x0000, 0x0000, 0xff1b, 0xff23, 0xff22, 0x0000, 0x0000,	//1_
	0x0020, 0xff55, 0xff56, 0xff57, 0xff50, 0xff51, 0xff52, 0xff53,	0xff54, 0xff60, 0x0000, 0xff62, 0xff61, 0xff63, 0xffff, 0xff6a,	//2_
	0x0030, 0x0031, 0x0032, 0x0033, 0x0034, 0x0035, 0x0036, 0x0037,	0x0038, 0x0039, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,	//3_

	0x0000, 0x0041, 0x0042, 0x0043, 0x0044, 0x0045, 0x0046, 0x0047,	0x0048, 0x0049, 0x004a, 0x004b, 0x004c, 0x004d, 0x004e, 0x004f,	//4_
	0x0050, 0x0051, 0x0052, 0x0053, 0x0054, 0x0055, 0x0056, 0x0057,	0x0058, 0x0059, 0x005a, 0xffeb, 0xffec, 0xff67, 0x0000, 0x0000,	//5_
	0xffb0, 0xffb1, 0xffb2, 0xffb3, 0xffb4, 0xffb5, 0xffb6, 0xffb7,	0xffb8, 0xffb9, 0xffaa, 0xffab, 0xffac, 0xffad, 0xffae, 0xffaf,	//6_
	0xffbe, 0xffbf, 0xffc0, 0xffc1, 0xffc2, 0xffc3, 0xffc4, 0xffc5,	0xffc6, 0xffc7, 0xffc8, 0xffc9, 0xffca, 0xffcb, 0xffcc, 0xffcd,	//7_

	0xffce, 0xffcf, 0xffd0, 0xffd1, 0xffd2, 0xffd3, 0xffd4, 0xffd5,	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,	//8_
	0xff7f, 0xff14, 0x0000, 0xff2c, 0xff2b, 0x0000, 0x0000, 0x0000,	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,	//9_
	0xffe1, 0xffe2, 0xffe3, 0xffe4, 0xffe9, 0xffea, 0x0000, 0x0000,	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,	//a_
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,	0x0000, 0x0000, 0x003b, 0x003d, 0x002c, 0x002d, 0x002e, 0x002f,	//b_

	0x0060, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,	//c_
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,	0x0000, 0x0000, 0x0000, 0x005b, 0x005c, 0x005d, 0x0027, 0xffe4,	//d_
	0x0000, 0x0000, 0x005c, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,	//e_
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0xfd0e, 0xfd1c,	0xfd1b, 0xfd06, 0xfd16, 0x0000, 0x0000, 0xfd0a, 0xfd1a, 0x0000 	//f_
	
	//NOTES: VK_DECIMAL 0x6e might be maped to XK_KP_Decimal 0xffae or XK_KP_Delete 0xff9f 
	//VK_CONTROL 0x11, VK_SHIFT 0x10,  VK_MENU 0x12, VK_RETURN 0x0d have secondary KeySyms
};

#ifndef Button6
	constexpr unsigned int Button6 = 6, Button7 = 7;
#endif
#ifndef Button8
	constexpr unsigned int Button8 = 8, Button9 = 9;
#endif

static_assert(sizeof(KeySymQueryList) / sizeof(KeySymQueryList[0]) == 0x100, "KeySymQueryList[size], the size must be 0x100");

constexpr const char SpecialVirtualKeys[] = {VK_CONTROL, VK_SHIFT, VK_MENU, VK_RETURN, VK_DECIMAL};
constexpr const unsigned short SpecialVirtualKeysym[] = {XK_Control_R, XK_Shift_R, XK_Alt_R, XK_KP_Enter, XK_KP_Delete};

static_assert(sizeof(SpecialVirtualKeys) / sizeof(SpecialVirtualKeys[0]) == sizeof(SpecialVirtualKeysym) / sizeof(SpecialVirtualKeysym[0]),
		"SpecialVirtualKeys[A], SpecialVirtualKeysym[B], A == B : false");

constexpr size_t SpecialVirtualKeysNum = sizeof(SpecialVirtualKeys) / sizeof(SpecialVirtualKeys[0]);

typedef struct stX11QueryPointerResult
{
	Window root, child;
	int x, y, wx, wy;
	unsigned int states; 
} X11QueryPointerResult;

typedef struct stX11GetWindowPropertyResult
{
	Atom type;
	int format;
	unsigned long nitems, bytes;
	unsigned char* prop;
} X11GetWindowPropertyResult;

typedef struct stX11QueryTreeResult
{
	Window root,  parent;
	Window* children;
	unsigned int count;
} X11QueryTreeResult;

class X11DisplayCacheClass
{
private:
	static X11DisplayCacheClass* UniqueInstance;
	Display* LinkedX11Display;

	/*  0: "_NET_CLIENT_LIST"; 1: "WM_CLASS"; 2: "_NET_WM_NAME"; 3 "WM_NAME";	*/
	Atom XQueryAtomList [4];
	
	/* Micro Seconds, See CacheUpdateTime */
	static constexpr int64_t CacheUpdateInterval[5] = {1000000, 100, 100, 1000, 1000};
	/* 0: KeyCodeMap 1: KeyStates 2: QueryPointer 3: WinAttributes 4: WinLeftTop */
	int64_t	CacheUpdateTime[5];
	
	
	/* cache */
	KeyCode SpecialKeyCode[SpecialVirtualKeysNum]; //Right another key: Ctrl, Shift, Alt, Enter, Decimal
	KeyCode KeyCodeMapCache[0x100];
	char KeyStatesCache[0x20];
	Window WindowsCacheList[4]; // 0: Attributes 1: IsWindowBad ; 2: LeftTop  3: GetLeftTopBad
	int64_t	BadStatusTime[2];  // 0: IsWindowBad 1: GetLeftTopBad
	POINT WindowLeftTopCache;
	X11QueryPointerResult QueryPointerCache;
	XWindowAttributes WindowAttributesCache;

	XErrorHandler ExtraX11ErrorHandler;
	static int InnerX11ErrorHandler(Display *d, XErrorEvent *e) 
	{ 
		if(e->error_code == BadWindow || UniqueInstance->ExtraX11ErrorHandler == nullptr) return 0;
		else return UniqueInstance->ExtraX11ErrorHandler(d,e);
	}

	X11DisplayCacheClass() 
	{
		memset(SpecialKeyCode, 0, sizeof(SpecialKeyCode));
		memset(CacheUpdateTime, 0, sizeof(CacheUpdateTime));
		memset(KeyCodeMapCache, 0, sizeof(KeyCodeMapCache));
		memset(KeyStatesCache, 0, sizeof(KeyStatesCache));
		memset(WindowsCacheList, 0, sizeof(WindowsCacheList));
		memset(BadStatusTime, 0, sizeof(BadStatusTime));
		memset(&WindowLeftTopCache, 0, sizeof(WindowLeftTopCache));
		memset(&QueryPointerCache, 0, sizeof(QueryPointerCache));
		memset(&WindowAttributesCache, 0, sizeof(WindowAttributesCache));
		
		this_checkX11DesktopEnvironment(true);
		LinkedX11Display = XOpenDisplay(nullptr);
		ExtraX11ErrorHandler = XSetErrorHandler(InnerX11ErrorHandler);
		if (LinkedX11Display == nullptr) LinkedX11Display = XOpenDisplay(":0");
		if (LinkedX11Display == nullptr) std::wcerr<< "X11 Error - XOpenDisplay(\":0\") failed" <<std::endl;
		internX11Atoms();
	};
	~X11DisplayCacheClass() 
	{
		XSetErrorHandler(ExtraX11ErrorHandler);
		if (LinkedX11Display != nullptr) 
		{
			XTestDiscard(LinkedX11Display);
			XCloseDisplay(LinkedX11Display);
		}
	};
	inline void internX11Atoms()
	{
		memset(XQueryAtomList, 0, sizeof(XQueryAtomList));
		char XAtomName_0 [] = "_NET_CLIENT_LIST", XAtomName_1 [] = "WM_CLASS";
		char XAtomName_2 [] = "_NET_WM_NAME", XAtomName_3 [] = "WM_NAME";
		char* XAtomNameList[0x4] = {XAtomName_0, XAtomName_1, XAtomName_2 , XAtomName_3};
		static_assert(sizeof(XAtomNameList) / sizeof(XAtomNameList[0]) == sizeof(XQueryAtomList) / sizeof(XQueryAtomList[0]),
			"XAtomNameList[A], XQueryAtomList[B], A == B : false");
		XInternAtoms(LinkedX11Display, XAtomNameList, sizeof(XQueryAtomList) / sizeof(XQueryAtomList[0]), False, XQueryAtomList);
	}
	inline static bool this_checkX11DesktopEnvironment(bool printerror)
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

	inline Display* getLinkedDisplay() { return LinkedX11Display; }

	static inline int64_t getCurrentMicroTime()
	{ 	
		return  std::chrono::duration_cast<std::chrono::microseconds> 
			(std::chrono::steady_clock::now().time_since_epoch()).count(); 
	}
	static inline bool needUpdate(int64_t current, int64_t oldtime, int64_t interval)
	{	
		return current - oldtime > interval || current < oldtime; 
	}
	inline bool cache_isKeyPressed(KeyCode kc) { return (KeyStatesCache[kc / 8] & (1 << (kc % 8))) != 0; }
	inline bool cache_isMouseButtonPressed(unsigned int btmask) { return (QueryPointerCache.states & btmask) != 0; }
	inline KeyCode cache_win32VKtoX11KeyCode(int vk) { return KeyCodeMapCache[vk];}
	inline void updateKeyCodeMapCache() 
	{
		for(int vk = 0; vk < 0x100; vk++) 	
		{	
			if(KeySymQueryList[vk] != 0) KeyCodeMapCache[vk] = XKeysymToKeycode(LinkedX11Display, KeySymQueryList[vk]);
		}
		for(size_t i = 0; i < SpecialVirtualKeysNum; i++) 
		{
			SpecialKeyCode[i] =  XKeysymToKeycode(LinkedX11Display, SpecialVirtualKeysym[i]);
		}
	}
	inline bool updateQueryPointerCache()
	{
		X11QueryPointerResult qpr;
		auto result = XQueryPointer(LinkedX11Display, DefaultRootWindow(LinkedX11Display), &qpr.root,
			&qpr.child, &qpr.x, &qpr.y, &qpr.wx, &qpr.wy, &qpr.states);
		if(result != 0) { QueryPointerCache = qpr; return true; }
		else return false;
	}
	inline bool updateKeyStatesCache() { return XQueryKeymap(LinkedX11Display, KeyStatesCache) != 0; }

	inline bool this_getWindowAttributes(Window win, bool forceupdate)
	{
		int64_t &cachetime = CacheUpdateTime[3], &badtime = BadStatusTime[0];
		Window &wcache = WindowsCacheList[0], &wbad = WindowsCacheList[1];
		constexpr int64_t itval = CacheUpdateInterval[3];

		int64_t cmt = getCurrentMicroTime();
		if(wbad == win && !needUpdate(cmt, badtime, itval)) return false;
		else if(wcache != win || forceupdate || needUpdate(cmt, cachetime, itval))
		{
			XWindowAttributes attr; 
			if(XGetWindowAttributes(LinkedX11Display, win, &attr) != 0) 
			{ 
				wcache = win; wbad = 0; cachetime = cmt;
				WindowAttributesCache = attr; 
				return true; 
			}
			else 
			{ 
				wbad = win; badtime = cmt;
				return false; 
			}
		}
		else return true;
	}
	inline bool this_getWindowAbsoluteXY(Window win, bool forceupdate)
	{
		int64_t &cachetime = CacheUpdateTime[4], &badtime = BadStatusTime[1];
		Window &wcache = WindowsCacheList[2], &wbad = WindowsCacheList[3];
		constexpr int64_t itval = CacheUpdateInterval[4];

		int64_t cmt = getCurrentMicroTime();
		if(wbad == win && !needUpdate(cmt, badtime, itval)) return false;
		if(wcache != win || forceupdate || needUpdate(cmt, cachetime, itval))
		{
			int x = 0, y = 0; Window useless;
			if(XTranslateCoordinates(LinkedX11Display, win, DefaultRootWindow(LinkedX11Display), 0, 0, &x, &y, &useless) != 0)
			{
				wcache = win; wbad = 0; cachetime = cmt;
				WindowLeftTopCache.x = x; WindowLeftTopCache.y = y; 
				return true; 
			}
			else 
			{ 		
				wbad = win; badtime = cmt;
				return false; 
			}
		}
		else return true;
	}

	inline bool this_isKeyPressed(KeyCode kc)
	{
		int64_t cmt = getCurrentMicroTime(), &cachetime = CacheUpdateTime[1];
		constexpr int64_t itval = CacheUpdateInterval[1];
		if(needUpdate(cmt, cachetime, itval))
		{ 
			if(updateKeyStatesCache()) cachetime = cmt;
			else return false;
		}
		return cache_isKeyPressed(kc);
	}

	inline bool this_isMouseButtonPressed(unsigned int btmask)
	{
		int64_t cmt = getCurrentMicroTime(), &cachetime = CacheUpdateTime[2];
		constexpr int64_t itval = CacheUpdateInterval[2];
		if(needUpdate(cmt, cachetime, itval))
		{
			if(updateQueryPointerCache()) cachetime = cmt;
			else return false;
		} 
		return cache_isMouseButtonPressed(btmask);
	}
	inline bool this_getCursorPos(POINT* point)
	{
		int64_t cmt = getCurrentMicroTime(), &cachetime = CacheUpdateTime[2];
		constexpr int64_t itval = CacheUpdateInterval[2];
		if(needUpdate(cmt, cachetime, itval))
		{
			if(updateQueryPointerCache()) cachetime = cmt;
			else return false;
		} 
		point->x = QueryPointerCache.x;
		point->y = QueryPointerCache.y;
		return true;
	}
	inline bool this_isVirtualKeyPressed(int vkey)
	{
		if((KeySymQueryList[vkey] & 0xff00) != 0xfe00) //non mouse
		{
			int64_t cmt = getCurrentMicroTime();
			int64_t &mapcachetime = CacheUpdateTime[0], &statescachetime = CacheUpdateTime[1];
			constexpr int64_t mapitval = CacheUpdateInterval[0], statesitval = CacheUpdateInterval[1];
			if(needUpdate(cmt, mapcachetime, mapitval)) { updateKeyCodeMapCache(); mapcachetime = cmt;}

			KeyCode kc = cache_win32VKtoX11KeyCode(vkey);
			if(kc != 0) 
			{
				if(needUpdate(cmt, statescachetime, statesitval)) 
				{ 
					if(updateKeyStatesCache()) statescachetime = cmt;
					else return false;
				}
				bool pressed = cache_isKeyPressed(kc);
				if(!pressed) for(size_t i = 0; i < SpecialVirtualKeysNum; i++) 
				{
					if(vkey == SpecialVirtualKeys[i])  pressed = cache_isKeyPressed(SpecialKeyCode[i]);
				}
				return pressed;
			}
			else return false;
		}
		else //mouse
		{
			switch (vkey)
			{
			case VK_LBUTTON: return this_isMouseButtonPressed(Button1Mask);
			case VK_MBUTTON: return this_isMouseButtonPressed(Button2Mask);
			case VK_RBUTTON: return this_isMouseButtonPressed(Button3Mask);	
			default: return false;
			}
		}
	}
	inline bool checkWindowNames(Window win, const char* clsname, const char* winname)
	{
		X11GetWindowPropertyResult r; 
		if(clsname != nullptr) //nequals : continue
		{
			if (XGetWindowProperty(LinkedX11Display, win, XQueryAtomList[1], 0, -1, False, AnyPropertyType,
				&r.type, &r.format, &r.nitems, &r.bytes, &r.prop) == Success && r.prop != nullptr)
			{
				char *name = reinterpret_cast<char *>(r.prop);
				bool nequals = strcmp(clsname, name) != 0 && strcmp(clsname, name + strlen(name) + 1) != 0;
				XFree(name); if(nequals) return false;
			}
			else return false;
		}
		if(winname != nullptr) //nequals : continue
		{
			if (XGetWindowProperty(LinkedX11Display, win, XQueryAtomList[2], 0, -1, False, AnyPropertyType,
				&r.type, &r.format, &r.nitems, &r.bytes, &r.prop) == Success && r.prop != nullptr)
			{
				char *name = reinterpret_cast<char *>(r.prop);
				bool nequals = strcmp(winname, name) != 0;
				XFree(name); if(nequals) return false;
			}
			else if (XGetWindowProperty(LinkedX11Display, win, XQueryAtomList[3], 0, -1, False, AnyPropertyType,
				&r.type, &r.format, &r.nitems, &r.bytes, &r.prop) == Success && r.prop != nullptr)
			{
				char *name = reinterpret_cast<char *>(r.prop);
				bool nequals = strcmp(winname, name) != 0;
				XFree(name); if(nequals) return false;
			}
			else return false;
		}
		return true;
	}
	inline Window this_findChildWindowC(Window current, const char* clsname, const char* winname, bool recursive)
	{
		X11QueryTreeResult r;
		if (XQueryTree(LinkedX11Display, current, &r.root, &r.parent, &r.children, &r.count) !=0 && r.children != nullptr)
		{
			Window* winlist = reinterpret_cast<Window*>(r.children);
			for (unsigned int i = 0; i < r.count; i++) 
			{
				Window win = winlist[i];
				if(checkWindowNames(win, clsname, winname)) { XFree(winlist); return win; }
				if(recursive && (win = this_findChildWindowC(win, clsname, winname, recursive)) != 0) { XFree(winlist); return win; }
			}
			XFree(winlist); return 0;
		}
		return 0;
	}
	inline Window this_findWindowC(const char* clsname, const char* winname, bool recursive)
	{
		Window win = this_findVisibleWindowC(clsname, winname, recursive);
		return (win != 0) ? win : this_findChildWindowC(DefaultRootWindow(LinkedX11Display), clsname, winname, recursive);
	}
	inline Window this_findVisibleWindowC(const char* clsname, const char* winname, bool recursive)
	{
		Window rootw = DefaultRootWindow(LinkedX11Display);
		X11GetWindowPropertyResult r; 
		if (XGetWindowProperty(LinkedX11Display, rootw, XQueryAtomList[0], 0, -1, False, AnyPropertyType,
			&r.type, &r.format, &r.nitems, &r.bytes, &r.prop) == Success && r.prop != nullptr)
		{
			Window* winlist = reinterpret_cast<Window*>(r.prop);
			for (unsigned long i = 0; i < r.nitems; i++) 
			{
				Window win = winlist[i];
				if(checkWindowNames(win, clsname, winname)) { XFree(winlist); return win; }
				if(recursive && (win = this_findChildWindowC(win, clsname, winname, recursive)) != 0) 
					{ XFree(winlist); return win; }
			}
			XFree(winlist); return 0;
		}
		return 0;
	}
	inline Window this_findFirstChildWindow(Window win)
	{
		X11QueryTreeResult r;
		if (XQueryTree(LinkedX11Display, win, &r.root, &r.parent, &r.children, &r.count) !=0 && r.children != nullptr)
		{
			Window* winlist = reinterpret_cast<Window*>(r.children);
			if(r.count > 0) win = winlist[0]; else win = 0;
			XFree(winlist); return win;
		}
		return 0;
	}	
	inline Window this_isForegroundWindow(HWND win)
	{
		X11QueryTreeResult r;
		Window foreground = 0; int revert = 0;
		if(XGetInputFocus(LinkedX11Display, &foreground, &revert))
		{
			if(win == foreground) return true;
			while (XQueryTree(LinkedX11Display, foreground, &r.root, &r.parent, &r.children, &r.count) != 0)
			{
				if(r.children != nullptr) XFree(r.children);
				if(win == foreground) return true;
				else if(r.parent == r.root || r.parent == 0) return false;
				foreground = r.parent;
			}
		}
		return false;
	}	
	inline bool this_getClientRect(Window win, RECT *rect)
	{
		if(this_getWindowAttributes(win, false))
		{
			rect->left = rect->top = 0;
			rect->right = WindowAttributesCache.width;
			rect->bottom = WindowAttributesCache.height;
			return true;
		}
		else return false;
	}
	inline bool this_clientToScreen(Window win, POINT* point) 
	{ 		
		if(this_getWindowAbsoluteXY(win, false))
		{
			point->x += WindowLeftTopCache.x;
			point->y += WindowLeftTopCache.y;
			return true;
		}
		else return false;
	}
	inline XErrorHandler this_setExtraX11ErrorHandler(XErrorHandler handler)
	{
		XErrorHandler last = ExtraX11ErrorHandler;
		ExtraX11ErrorHandler = handler;
		return last;
	}
	inline bool this_keybdEvent(int vkey, bool press)
	{
		if((KeySymQueryList[vkey] & 0xff00) != 0xfe00) //non mouse
		{
			int64_t cmt = getCurrentMicroTime(), &mapcachetime = CacheUpdateTime[0];
			constexpr int64_t mapitval = CacheUpdateInterval[0];
			if(needUpdate(cmt, mapcachetime, mapitval)) { updateKeyCodeMapCache(); mapcachetime = cmt;}
			KeyCode kc = cache_win32VKtoX11KeyCode(vkey);
			if(kc != 0) 
			{
				auto rint = XTestFakeKeyEvent(LinkedX11Display, kc, press ? 1 : 0 , 0);
				XFlush(LinkedX11Display);
				return rint != 0;
			}
			else return false;
		}
		else //mouse
		{
			switch (vkey)
			{
			case VK_LBUTTON: return this_mouseBtEvent(Button1, press, true);
			case VK_MBUTTON: return this_mouseBtEvent(Button2, press, true);
			case VK_RBUTTON: return this_mouseBtEvent(Button3, press, true);
			case VK_XBUTTON1: return this_mouseBtEvent(Button8, press, true);
			case VK_XBUTTON2: return this_mouseBtEvent(Button9, press, true);
			default: return false;
			}
		}
	}
	inline void this_mouseEventUptade()
	{
		XFlush(LinkedX11Display);
		int64_t cmt = getCurrentMicroTime(), &cachetime = CacheUpdateTime[2];
		constexpr int64_t itval = CacheUpdateInterval[2];
		cachetime = cmt - itval;
	}
	inline bool this_mouseBtEvent(unsigned int btnumber, bool press, bool update)
	{
		auto rint = XTestFakeButtonEvent(LinkedX11Display, btnumber, press ? 1 : 0, 0);
		if(update) this_mouseEventUptade(); 
		return rint != 0;
	}
	inline bool this_mouseAmvEvent(int x, int y, bool update)
	{
		auto rint = XTestFakeMotionEvent(LinkedX11Display, DefaultScreen(LinkedX11Display), x, y, 0);
		if(update) this_mouseEventUptade(); 
		return rint != 0;
	}
	inline bool this_mouseUmvEvent(int ux, int uy, bool update)
	{
		const auto screen =  DefaultScreenOfDisplay(LinkedX11Display);
		int64_t x = ((int64_t)WidthOfScreen(screen) * (int64_t)ux) >> 16;
		int64_t y = ((int64_t)HeightOfScreen(screen) * (int64_t)uy) >> 16;
		return this_mouseAmvEvent((int)x, (int) y, update);
	}
	inline bool this_mouseRmvEvent(int dx, int dy, bool update)
	{
		auto rint = XTestFakeRelativeMotionEvent(LinkedX11Display, dx, dy, 0);
		if(update) this_mouseEventUptade(); 
		return rint != 0;
	}

public:
	inline static bool checkX11DesktopEnvironment() {return this_checkX11DesktopEnvironment(false); }
	inline static Display* getDisplay()	{ return UniqueInstance -> getLinkedDisplay(); }
	inline static void uninit() { if(UniqueInstance != nullptr) delete UniqueInstance; UniqueInstance = nullptr; }
	inline static bool init() { return reinit();} 
	inline static bool reinit() { uninit(); return (UniqueInstance = new X11DisplayCacheClass())->LinkedX11Display != nullptr;} 

	inline static bool isKeyPressed(KeyCode kc) { return UniqueInstance->this_isKeyPressed(kc); }
	inline static bool isMouseButtonPressed(unsigned int btmask) { return UniqueInstance-> this_isMouseButtonPressed(btmask); } 
	inline static bool isVirtualKeyPressed_unsafe(int vkey) { return UniqueInstance->this_isVirtualKeyPressed(vkey); }
	inline static bool isVirtualKeyPressed(int vkey) {return ((vkey & 0xffffff00) == 0) ? isVirtualKeyPressed_unsafe(vkey) : false; }

	inline static Window findWindowC(const char* clsname, const char* winname, bool recursive) 
		{ return UniqueInstance->this_findWindowC(clsname, winname, recursive);}
	inline static Window findVisibleWindowC(const char* clsname, const char* winname, bool recursive) 
		{ return UniqueInstance->this_findVisibleWindowC(clsname, winname, recursive);}
	inline static bool isWindow(Window win) {return UniqueInstance -> this_getWindowAttributes(win, true); }
	inline static Window findFirstChildWindow(Window win) {{return UniqueInstance -> this_findFirstChildWindow(win); }} 
	inline static bool isForegroundWindow(Window win) {{return UniqueInstance -> this_isForegroundWindow(win); }} 
	inline static bool getClientRect(Window win, RECT *rect) { return UniqueInstance->this_getClientRect(win, rect); }
	inline static bool clientToScreen(Window win, POINT* point) { return UniqueInstance->this_clientToScreen(win, point); }

	inline static bool keybdEvent_unsafe(int vkey, bool press) { return UniqueInstance->this_keybdEvent(vkey, press);}
	inline static bool keybdEvent(int vkey, bool press) 
		{ return ((vkey & 0xffffff00) == 0) ? UniqueInstance->this_keybdEvent(vkey, press) : false; }
		
	inline static bool mouseBtEvent(unsigned int btmask, bool press, bool update)
		{ return UniqueInstance->this_mouseBtEvent(btmask, press, update); }
	inline static bool mouseAmvEvent(int x, int y, bool update){ return UniqueInstance->this_mouseAmvEvent(x, y, update); }
	inline static bool mouseUmvEvent(int ux, int uy, bool update){ return UniqueInstance->this_mouseUmvEvent(ux, uy, update); }
	inline static bool mouseRmvEvent(int dx, int dy, bool update){ return UniqueInstance->this_mouseRmvEvent(dx, dy, update); }
	inline static void mouseEventUptade() { UniqueInstance->this_mouseEventUptade(); }
	inline static bool getCursorPos(POINT* point){ return UniqueInstance->this_getCursorPos(point); }
	inline static bool setCursorPos(int x, int y){ return UniqueInstance->this_mouseAmvEvent(x, y, true); }
	
	inline static XErrorHandler setExtraX11ErrorHandler(XErrorHandler handler) 
		{ return UniqueInstance->this_setExtraX11ErrorHandler(handler); }
};

X11DisplayCacheClass* X11DisplayCacheClass::UniqueInstance = new X11DisplayCacheClass();

VOID Sleep(DWORD dwMilliseconds)
{
	std::this_thread::sleep_for(std::chrono::milliseconds(dwMilliseconds));
}

HWND FindWindowW(LPCWSTR lpClassName, LPCWSTR lpWindowName)
{
	char* clsutfs = nullptr, * winutfs = nullptr;
	std::vector<char> clsutfv, winutfv;
	if(lpClassName != nullptr) 
	{
		size_t lenmax = wcstombs(nullptr,lpClassName, 0);
		if(lenmax == (size_t)(-1)) return 0;
		clsutfv = std::vector<char>(lenmax + 1, 0); 
		clsutfs = clsutfv.data();
		wcstombs(clsutfs, lpClassName, lenmax + 1);
	}
	if(lpWindowName != nullptr) 
	{
		size_t lenmax = wcstombs(nullptr, lpWindowName, 0);
		if(lenmax == (size_t)(-1)) return 0;
		winutfv = std::vector<char>(lenmax + 1, 0); 
		winutfs = winutfv.data(); 
		wcstombs(winutfs, lpWindowName, lenmax + 1);
	}
	return FindWindowA(clsutfs, winutfs);
}

HWND FindWindowA(LPCSTR lpClassName, LPCSTR lpWindowName)
{
#ifdef MOMO_X11_FIND_INVISIBLE_WINDOW
	return static_cast<HWND>(X11DisplayCacheClass::findWindowC(lpClassName, lpWindowName, false));
#else
	return static_cast<HWND>(X11DisplayCacheClass::findVisibleWindowC(lpClassName, lpWindowName, false));
#endif
}

BOOL IsWindow(HWND hWnd)
{
	return X11DisplayCacheClass::isWindow(static_cast<Window>(hWnd)) ? 1 : 0;
}

BOOL GetClientRect(HWND hWnd, LPRECT lpRect)
{
	return X11DisplayCacheClass::getClientRect(static_cast<Window>(hWnd), lpRect) ? 1 : 0;
}

BOOL ClientToScreen(HWND hWnd, LPPOINT lpPoint)
{
	return X11DisplayCacheClass::clientToScreen(static_cast<Window>(hWnd), lpPoint) ? 1 : 0;
}

constexpr const unsigned char VkToVscQueryList[/*0x100*/]=
{
	0x00, 0x00, 0x00, 0x46, 0x00, 0x00, 0x00, 0x00,  0x0e, 0x0f, 0x00, 0x00, 0x4c, 0x1c, 0x00, 0x00,
	0x2a, 0x1d, 0x38, 0x00, 0x3a, 0x00, 0x00, 0x00,  0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00,
	0x39, 0x49, 0x51, 0x4f, 0x47, 0x4b, 0x48, 0x4d,  0x50, 0x00, 0x00, 0x00, 0x54, 0x52, 0x53, 0x63,
	0x0b, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,  0x09, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x1e, 0x30, 0x2e, 0x20, 0x12, 0x21, 0x22,  0x23, 0x17, 0x24, 0x25, 0x26, 0x32, 0x31, 0x18,
	0x19, 0x10, 0x13, 0x1f, 0x14, 0x16, 0x2f, 0x11,  0x2d, 0x15, 0x2c, 0x5b, 0x5c, 0x5d, 0x00, 0x5f,
	0x52, 0x4f, 0x50, 0x51, 0x4b, 0x4c, 0x4d, 0x47,  0x48, 0x49, 0x37, 0x4e, 0x00, 0x4a, 0x53, 0x35,
	0x3b, 0x3c, 0x3d, 0x3e, 0x3f, 0x40, 0x41, 0x42,  0x43, 0x44, 0x57, 0x58, 0x64, 0x65, 0x66, 0x67,
	0x68, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6e, 0x76,  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x45, 0x46, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x2a, 0x36, 0x1d, 0x1d, 0x38, 0x38, 0x6a, 0x69,  0x67, 0x68, 0x65, 0x66, 0x32, 0x20, 0x2e, 0x30,
	0x19, 0x10, 0x24, 0x22, 0x6c, 0x6d, 0x6b, 0x21,  0x00, 0x00, 0x27, 0x0d, 0x33, 0x0c, 0x34, 0x35,
	0x29, 0x73, 0x7e, 0x00, 0x00, 0x00, 0x00, 0x00,  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  0x00, 0x00, 0x00, 0x1a, 0x2b, 0x1b, 0x28, 0x00,
	0x00, 0x00, 0x56, 0x00, 0x00, 0x00, 0x00, 0x00,  0x00, 0x71, 0x5c, 0x7b, 0x00, 0x6f, 0x5a, 0x00,
	0x00, 0x5b, 0x00, 0x5f, 0x00, 0x5e, 0x00, 0x00,  0x00, 0x5d, 0x00, 0x62, 0x00, 0x00, 0x00, 0x00
};
static_assert(sizeof(VkToVscQueryList) / sizeof(VkToVscQueryList[0]) == 0x100, "VkVscQueryList[size], the size must be 0x100");

constexpr const unsigned char VkToCharQueryList[/*0x100*/]=
{
	0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00,  0x08, 0x09, 0x00, 0x00, 0x00, 0x0d, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  0x00, 0x00, 0x00, 0x1b, 0x00, 0x00, 0x00, 0x00,
	0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,  0x38, 0x39, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47,  0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f,
	0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57,  0x58, 0x59, 0x5a, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,  0x38, 0x39, 0x2a, 0x2b, 0x00, 0x2d, 0x2e, 0x2f,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  0x00, 0x00, 0x3b, 0x3d, 0x2c, 0x2d, 0x2e, 0x2f,
	0x60, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  0x00, 0x00, 0x00, 0x5b, 0x5c, 0x5d, 0x27, 0x00,
	0x00, 0x00, 0x5c, 0x00, 0x00, 0x00, 0x00, 0x00,  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
static_assert(sizeof(VkToCharQueryList) / sizeof(VkToCharQueryList[0]) == 0x100, "VkToCharQueryList[size], the size must be 0x100");

constexpr const unsigned char VscToVkQueryList[/*0x80*/]=
{
	0x00, 0x1b, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36,  0x37, 0x38, 0x39, 0x30, 0xbd, 0xbb, 0x08, 0x09,
	0x51, 0x57, 0x45, 0x52, 0x54, 0x59, 0x55, 0x49,  0x4f, 0x50, 0xdb, 0xdd, 0x0d, 0x11, 0x41, 0x53,
	0x44, 0x46, 0x47, 0x48, 0x4a, 0x4b, 0x4c, 0xba,  0xde, 0xc0, 0x10, 0xdc, 0x5a, 0x58, 0x43, 0x56,
	0x42, 0x4e, 0x4d, 0xbc, 0xbe, 0xbf, 0x10, 0x6a,  0x12, 0x20, 0x14, 0x70, 0x71, 0x72, 0x73, 0x74,
	0x75, 0x76, 0x77, 0x78, 0x79, 0x90, 0x91, 0x24,  0x26, 0x21, 0x6d, 0x25, 0x0c, 0x27, 0x6b, 0x23,
	0x28, 0x22, 0x2d, 0x2e, 0x2c, 0x00, 0xe2, 0x7a,  0x7b, 0x0c, 0xee, 0xf1, 0xea, 0xf9, 0xf5, 0xf3,
	0x00, 0x00, 0xfb, 0x2f, 0x7c, 0x7d, 0x7e, 0x7f,  0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0xed,
	0x00, 0xe9, 0x00, 0xc1, 0x00, 0x00, 0x87, 0x00,  0x00, 0x00, 0x00, 0xeb, 0x09, 0x00, 0xc2, 0x00
};
static_assert(sizeof(VscToVkQueryList) / sizeof(VscToVkQueryList[0]) == 0x80, "VscToVkQueryList[size], the size should be 0x80");

constexpr const unsigned char VscToVkQueryList_E0 [/*0x80*/]=
{
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0xb1, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  0x00, 0xb0, 0x00, 0x00, 0x0d, 0x11, 0x00, 0x00,
	0xad, 0xb7, 0xb3, 0x00, 0xb2, 0x00, 0x00, 0x00,  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xae, 0x00,
	0xaf, 0x00, 0xac, 0x00, 0x00, 0x6f, 0x00, 0x2c,  0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x24,  0x26, 0x21, 0x00, 0x25, 0x00, 0x27, 0x00, 0x23,
	0x28, 0x22, 0x2d, 0x2e, 0x00, 0x00, 0x00, 0x00,  0x00, 0x00, 0x00, 0x5b, 0x5c, 0x5d, 0x00, 0x5f,
	0x00, 0x00, 0x00, 0x00, 0x00, 0xaa, 0xab, 0xa8,  0xa9, 0xa7, 0xa6, 0xb6, 0xb4, 0xb5, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
static_assert(sizeof(VscToVkQueryList_E0) / sizeof(VscToVkQueryList_E0[0]) == 0x80, "VscToVkQueryList_E0[size], the size should be 0x80");

UINT MapVirtualKeyA(UINT uCode, UINT uMapType)
{
	switch (uMapType)
	{
	case MAPVK_VK_TO_VSC: 
		if((uCode & 0xffffff00) == 0) return VkToVscQueryList[uCode & 0xff];
		else return 0;
	case MAPVK_VSC_TO_VK:
		if((uCode & 0xffffff80) == 0) return VscToVkQueryList[uCode & 0xff];
		else if((uCode & 0xffffff80) == 0xe000) return VscToVkQueryList_E0[uCode & 0xff];
		else if(uCode == 0xe11d) return 0x13;
		else return 0;
	case MAPVK_VK_TO_CHAR:
		if((uCode & 0xffffff00) == 0) return VkToCharQueryList[uCode & 0xff];
		else return 0;
	case MAPVK_VSC_TO_VK_EX:
		if((uCode & 0xffffff80) == 0)
		{
			if(uCode == 0x1d) return 0xa2; 
			else if(uCode == 0x2a) return 0xa0;
			else if(uCode == 0x36) return 0xa1; 
			else if(uCode == 0x38) return 0xa4;
			else return VscToVkQueryList[uCode & 0xff];
		}
		else if((uCode & 0xffffff80) == 0xe000)
		{
			if(uCode == 0xe01d) return 0xa3; else if(uCode == 0xe038) return 0xa5;
			else return VscToVkQueryList_E0[uCode & 0xff];
		}
		else if(uCode == 0xe11d) return 0x13;
		else return 0;
	case MAPVK_VK_TO_VSC_EX:
		if((uCode & 0xffffff00) == 0) 
		{
			if((uCode == 0x5b ||uCode == 0x5c || uCode == 0x5d || uCode == 0x5f || uCode == 0xa3 || uCode == 0x03 || uCode == 0x6f)
				|| (uCode >= 0xa5 && uCode <= 0xb7) ) return 0xe000 | VkToVscQueryList[uCode & 0xff];
			else if(uCode == 0x13) return 0xe11d;
			else return VkToVscQueryList[uCode & 0xff];
		}
		else return 0;
	default: break;
	}
	return 0;
}

SHORT GetAsyncKeyState(int vKey)
{
	if((vKey & 0xffffff00) == 0)
	{
		bool pressed = X11DisplayCacheClass::isVirtualKeyPressed_unsafe(vKey);
		SHORT result = pressed ? (SHORT) (1 << (sizeof(SHORT) * 8 - 1)) : 0; 
		static bool last [0x100]= {false};
		if(last[vKey]) result |= 1;
		last[vKey] = pressed;
		return result; 
	}
	else return 0;
}

constexpr SHORT VkKeyScanAQueryList [/*0x80*/]=
{
	0x0332, 0x0241, 0x0242, 0x0003, 0x0244, 0x0245, 0x0246, 0x0247,  0x0008, 0x0009, 0x020d, 0x024b, 0x024c, 0x000d, 0x024e, 0x024f,
	0x0250, 0x0251, 0x0252, 0x0253, 0x0254, 0x0255, 0x0256, 0x0257,  0x0258, 0x0259, 0x025a, 0x001b, 0x02dc, 0x02dd, 0x0336, 0x03bd,
	0x0020, 0x0131, 0x01de, 0x0133, 0x0134, 0x0135, 0x0137, 0x00de,  0x0139, 0x0130, 0x0138, 0x01bb, 0x00bc, 0x00bd, 0x00be, 0x00bf,
	0x0030, 0x0031, 0x0032, 0x0033, 0x0034, 0x0035, 0x0036, 0x0037,  0x0038, 0x0039, 0x01ba, 0x00ba, 0x01bc, 0x00bb, 0x01be, 0x01bf,
	0x0132, 0x0141, 0x0142, 0x0143, 0x0144, 0x0145, 0x0146, 0x0147,  0x0148, 0x0149, 0x014a, 0x014b, 0x014c, 0x014d, 0x014e, 0x014f,
	0x0150, 0x0151, 0x0152, 0x0153, 0x0154, 0x0155, 0x0156, 0x0157,  0x0158, 0x0159, 0x015a, 0x00db, 0x00dc, 0x00dd, 0x0136, 0x01bd,
	0x00c0, 0x0041, 0x0042, 0x0043, 0x0044, 0x0045, 0x0046, 0x0047,  0x0048, 0x0049, 0x004a, 0x004b, 0x004c, 0x004d, 0x004e, 0x004f,
	0x0050, 0x0051, 0x0052, 0x0053, 0x0054, 0x0055, 0x0056, 0x0057,  0x0058, 0x0059, 0x005a, 0x01db, 0x01dc, 0x01dd, 0x01c0, 0x0208
};
static_assert(sizeof(VkKeyScanAQueryList) / sizeof(VkKeyScanAQueryList[0]) == 0x80, "VscToVkQueryList_E0[size], the size must be 0x80");


SHORT VkKeyScanA(CHAR ch)
{
	if((ch & 0x80) == 0) return VkKeyScanAQueryList[ch & 0x7f];
	else return (SHORT)(-1);
}

VOID keybd_event(BYTE bVk, BYTE bScan, DWORD dwFlags, ULONG_PTR dwExtraInfo)
{
	if(dwExtraInfo != 0) std::wcerr<< "Error - mouse_event: dwExtraInfo is not available" << std::endl;

	if(bScan != 0 && (dwFlags & KEYEVENTF_EXTENDEDKEY) != 0)
	{
		UINT vk = MapVirtualKeyA((UINT) bScan & 0xe000u, MAPVK_VSC_TO_VK);
		if(vk != 0 &&X11DisplayCacheClass::keybdEvent_unsafe((int)vk, (dwFlags & KEYEVENTF_KEYUP) == 0)) return;
	}
	if(bVk != 0 && X11DisplayCacheClass::keybdEvent_unsafe((int)bVk, (dwFlags & KEYEVENTF_KEYUP) == 0)) return;
	if(bScan != 0)
	{
		UINT vk = MapVirtualKeyA((UINT) bScan, MAPVK_VSC_TO_VK);
		if(vk != 0 && X11DisplayCacheClass::keybdEvent_unsafe((int)vk, (dwFlags & KEYEVENTF_KEYUP) == 0)) return;
	}
}

VOID mouse_event(DWORD dwFlags, DWORD dx, DWORD dy, DWORD dwData, ULONG_PTR dwExtraInfo)
{
	if(dwExtraInfo != 0) std::wcerr<< "Error - mouse_event: dwExtraInfo is not available" << std::endl;

	if((dwFlags & MOUSEEVENTF_MOVE) != 0)
	{
		if((dwFlags & MOUSEEVENTF_ABSOLUTE) != 0) X11DisplayCacheClass::mouseUmvEvent(dx, dy, false);
		else X11DisplayCacheClass::mouseRmvEvent(dx, dy, false);
	}
	if((dwFlags & MOUSEEVENTF_LEFTDOWN) != 0) X11DisplayCacheClass::mouseBtEvent(Button1, true, false);
	if((dwFlags & MOUSEEVENTF_LEFTUP) != 0) X11DisplayCacheClass::mouseBtEvent(Button1, false, false);
	if((dwFlags & MOUSEEVENTF_MIDDLEDOWN) != 0) X11DisplayCacheClass::mouseBtEvent(Button2, true, false);
	if((dwFlags & MOUSEEVENTF_MIDDLEUP) != 0) X11DisplayCacheClass::mouseBtEvent(Button2, false, false);
	if((dwFlags & MOUSEEVENTF_RIGHTDOWN) != 0) X11DisplayCacheClass::mouseBtEvent(Button3, true, false);
	if((dwFlags & MOUSEEVENTF_RIGHTUP) != 0) X11DisplayCacheClass::mouseBtEvent(Button3, false, false);
	if((dwFlags & MOUSEEVENTF_XDOWN) != 0)
	{
		if((dwData & XBUTTON1) != 0) X11DisplayCacheClass::mouseBtEvent(Button8, true, false);
		if((dwData & XBUTTON2) != 0) X11DisplayCacheClass::mouseBtEvent(Button9, true, false);
	}
	if((dwFlags & MOUSEEVENTF_XUP) != 0)
	{
		if((dwData & XBUTTON1) != 0) X11DisplayCacheClass::mouseBtEvent(Button8, false, false);
		if((dwData & XBUTTON2) != 0) X11DisplayCacheClass::mouseBtEvent(Button9, false, false);
	}
	if((dwFlags & MOUSEEVENTF_WHEEL) != 0)
	{
		int32_t value = (int32_t)dwData;
		unsigned int button = (value > 0) ? Button5 : Button4;
		for(int32_t y = 0; y + WHEEL_DELTA <= std::abs(value); y+= WHEEL_DELTA)
		{
			X11DisplayCacheClass::mouseBtEvent(button, true, false);
			X11DisplayCacheClass::mouseBtEvent(button, false, false);
		}
	}
	if((dwFlags & MOUSEEVENTF_HWHEEL) != 0)
	{
		int32_t value = (int32_t)dwData;
		unsigned int button = (value > 0) ? Button7 : Button6;
		for(int32_t y = 0; y + WHEEL_DELTA <= std::abs(value); y+= WHEEL_DELTA)
		{
			X11DisplayCacheClass::mouseBtEvent(button, true, false);
			X11DisplayCacheClass::mouseBtEvent(button, false, false);
		}
	}
	X11DisplayCacheClass::mouseEventUptade();
}

BOOL SetCursorPos(int X, int Y)
{	
	return X11DisplayCacheClass::setCursorPos(X, Y) ? 1 : 0;
}

BOOL GetCursorPos(LPPOINT lpPoint)
{	
	return X11DisplayCacheClass::getCursorPos(lpPoint) ? 1 : 0;
}

HWND FindFirstChildWindow(HWND hwnd)
{
	return X11DisplayCacheClass::findFirstChildWindow(hwnd);
}

bool IsForegroundWindow(HWND hwnd)
{
	return X11DisplayCacheClass::isForegroundWindow(hwnd);
}

#ifdef NAMESPACE_MOMO_WINDOWS_OR_LINUX
};
void ExitMomoWindowsOrLinux() { MomoWindowsOrLinux::X11DisplayCacheClass::uninit(); }
bool ReinitMomoWindowsOrLinux() { return MomoWindowsOrLinux::X11DisplayCacheClass::reinit(); }
#else  
void ExitMomoWindowsOrLinux() { X11DisplayCacheClass::uninit(); }
bool ReinitMomoWindowsOrLinux() { return X11DisplayCacheClass::reinit(); }
#endif //NAMESPACE_MOMO_WINDOWS_OR_LINUX

#endif //_WIN32


