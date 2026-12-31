#include "KeyMouseInput.h"
#include "AL1SKei.h"
#include "MomoWindowsOrLinux.h"
#include <cstdio>
#include <cmath>


namespace DefaultKeyMouseInput
{
	AL1SKei* AL1SKeiInstance = nullptr;
	void KeyStrike(int keycode)
	{
		KeyDown(keycode);   
		KeyUp(keycode);
	}

	void KeyDown(int keycode)
	{
		if(AL1SKeiInstance == nullptr || !AL1SKeiInstance->isUsingHardwareMode()) keybd_event((BYTE)keycode, 0, 0, 0);  
		else keybd_event((BYTE)keycode, (BYTE)MapVirtualKeyA((UINT)keycode, MAPVK_VK_TO_VSC), 0, 0);	
	}
	void KeyUp(int keycode)
	{
		if(AL1SKeiInstance == nullptr || !AL1SKeiInstance->isUsingHardwareMode()) keybd_event((BYTE)keycode, 0, KEYEVENTF_KEYUP, 0);  
		else keybd_event((BYTE)keycode, (BYTE)MapVirtualKeyA((UINT)keycode, MAPVK_VK_TO_VSC), KEYEVENTF_KEYUP, 0);
	}

	void MouseMoveTo(double x, double y)
	{
		if(AL1SKeiInstance != nullptr) AL1SKeiInstance->transformCoord(&x, &y);
		SetCursorPos((int)round(x), (int)round(y));
	}

	void NoTransformMoveTo(double x, double y)
	{
		SetCursorPos((int)round(x), (int)round(y));
	}

	bool NoTransformGetPos(double *x, double *y)
	{
		POINT pt;
		auto rbool = GetCursorPos(&pt);
		if(rbool) { *x = (double)pt.x; *y = (double)pt.y; return true; }
		else return false;
	}

	void MouseLeftClick()
	{
		mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);
		mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
	}
	void MouseRightClick()
	{
		mouse_event(MOUSEEVENTF_RIGHTDOWN, 0, 0, 0, 0);
		mouse_event(MOUSEEVENTF_RIGHTUP, 0, 0, 0, 0);
	}
	void MouseMiddleClick()
	{
		mouse_event(MOUSEEVENTF_MIDDLEDOWN, 0, 0, 0, 0);
		mouse_event(MOUSEEVENTF_MIDDLEUP, 0, 0, 0, 0);
	}

	void MouseLeftDown()
	{
		mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);
	}
	void MouseLeftUp()
	{
		mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
	}
	void MouseRightDown()
	{
		mouse_event(MOUSEEVENTF_RIGHTDOWN, 0, 0, 0, 0);
	}
	void MouseRightUp()
	{
		mouse_event(MOUSEEVENTF_RIGHTUP, 0, 0, 0, 0);
	}
	void MouseMiddleDown()
	{
		mouse_event(MOUSEEVENTF_MIDDLEDOWN, 0, 0, 0, 0);
	}
	void MouseMiddleUp()
	{
		mouse_event(MOUSEEVENTF_MIDDLEUP, 0, 0, 0, 0);
	}

	void MouseLeftClickAt(double x, double y)
	{
		MouseMoveTo(x, y);
		MouseLeftClick();
	}
	void MouseRightClickAt(double x, double y)
	{
		MouseMoveTo(x, y);
		MouseRightClick();
	}
	void MouseMiddleClickAt(double x, double y)
	{
		MouseMoveTo(x, y);
		MouseMiddleClick();
	}

	void MouseLeftDownAt(double x, double y)
	{
		MouseMoveTo(x, y);
		MouseLeftDown();
	}
	void MouseLeftUpAt(double x, double y)
	{
		MouseMoveTo(x, y);
		MouseLeftUp();
	}
	void MouseRightDownAt(double x, double y)
	{
		MouseMoveTo(x, y);
		MouseRightDown();
	}
	void MouseRightUpAt(double x, double y)
	{
		MouseMoveTo(x, y);
		MouseRightUp();
	}
	void MouseMiddleDownAt(double x, double y)
	{
		MouseMoveTo(x, y);
		MouseMiddleDown();
	}
	void MouseMiddleUpAt(double x, double y)
	{
		MouseMoveTo(x, y);
		MouseMiddleUp();
	}

	void MouseWheelScroll(int scrolltimes)
	{
		mouse_event(MOUSEEVENTF_WHEEL, 0, 0, (UINT)(scrolltimes * 120), 0);
	}

	void SetMasterObjectInstance(AL1SKei *objcastptr)
	{
		AL1SKeiInstance = objcastptr;
	}
};