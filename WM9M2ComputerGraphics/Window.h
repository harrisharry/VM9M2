#pragma once
#include "Math.h"
#include <Windows.h>
#include <string>

class MouseState {
public:
	MathLib::Vec3f prevPos;
	MathLib::Vec3f currentPos;
	MathLib::Vec3f delta;

	MathLib::Vec3f centerOfScreen;

	void CalculateCenterOfWindow(HWND window) {
		RECT windowRect;
		GetClientRect(window, &windowRect);

		centerOfScreen.x = (windowRect.right - windowRect.left) * .5f;
		centerOfScreen.y = (windowRect.bottom - windowRect.top) * .5f;
	}
	void Update(HWND window) {
		POINT pt{};
		if (!GetCursorPos(&pt)) {
			return;
		}
		ScreenToClient(window, &pt);

		currentPos.x = pt.x;
		currentPos.y = pt.y;

		delta.x = currentPos.x - prevPos.x;
		delta.y = currentPos.y - prevPos.y;

		prevPos = currentPos;

	}
};

class Window
{

public:
	
	HWND hwnd;
	HINSTANCE hInstance;
	std::string name;
	unsigned int _width;
	unsigned int _height;

	bool keys[256];
	int mousex;
	int mousey;
	bool mouseButtons[3];

	MouseState* mouseState = new MouseState;

	void UpdateMouse(int x, int y)
	{
		mousex = x;
		mousey = y;
		mouseState->Update(hwnd);
	}
	static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
	void ProcessMessages();
	void Initialise(unsigned int width, unsigned int height, std::string window_name);


};

