#pragma once
#include <Windows.h>
#include <string>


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


	void UpdateMouse(int x, int y)
	{
		mousex = x;
		mousey = y;
	}
	static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
	void ProcessMessages();
	void Initialise(unsigned int width, unsigned int height, std::string window_name);


};

