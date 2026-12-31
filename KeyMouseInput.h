#pragma once

class AL1SKei;
namespace DefaultKeyMouseInput
{
	void KeyStrike(int keycode);
	void KeyDown(int keycode);
	void KeyUp(int keycode);

	void MouseMoveTo(double x, double y);
	void NoTransformMoveTo(double x, double y);
	bool NoTransformGetPos(double *x, double *y);

	void MouseLeftClick();
	void MouseRightClick();
	void MouseMiddleClick();

	void MouseLeftDown();
	void MouseLeftUp();
	void MouseRightDown();
	void MouseRightUp();
	void MouseMiddleDown();
	void MouseMiddleUp();

	void MouseLeftClickAt(double x, double y);
	void MouseRightClickAt(double x, double y);
	void MouseMiddleClickAt(double x, double y);

	void MouseLeftDownAt(double x, double y);
	void MouseLeftUpAt(double x, double y);
	void MouseRightDownAt(double x, double y);
	void MouseRightUpAt(double x, double y);
	void MouseMiddleDownAt(double x, double y);
	void MouseMiddleUpAt(double x, double y);

	void MouseWheelScroll(int scrolltimes);

	void SetMasterObjectInstance(AL1SKei* objcastptr);
}