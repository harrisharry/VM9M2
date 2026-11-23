#include "Window.h"

#define WINDOW_GET_X_LPARAM( lp ) (( int )( short ) LOWORD( lp ))
#define WINDOW_GET_Y_LPARAM( lp ) (( int )( short ) HIWORD( lp ))

Window* window;



void Window::Initialise(unsigned int width, unsigned int height, std::string window_name) {

	WNDCLASSEX wc;
	hInstance = GetModuleHandle(NULL);
	name = window_name;
	wc.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC; // | Bitwise operator, sets flags in a byte.
	wc.lpfnWndProc = WndProc;
	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	wc.hInstance = hInstance;
	wc.hIcon = LoadIcon(NULL, IDI_WINLOGO);
	wc.hIconSm = wc.hIcon;
	wc.hCursor = LoadCursor(NULL, IDC_ARROW);
	wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
	wc.lpszMenuName = NULL;
	std::wstring wname = std::wstring(name.begin(), name.end());
	wc.lpszClassName = wname.c_str();
	wc.cbSize = sizeof(WNDCLASSEX);
	RegisterClassEx(&wc);

	_width = width;
	_height = height;
	DWORD style = WS_OVERLAPPEDWINDOW | WS_VISIBLE;

	hwnd = CreateWindowEx(WS_EX_APPWINDOW, wname.c_str(), wname.c_str(), style,
		0,0, _width,_height, NULL,NULL,hInstance, this);

	window = this;
}

LRESULT CALLBACK Window::WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {

	switch (msg) {
		case WM_DESTROY:
		{
			PostQuitMessage(0);
			exit(0);
			return 0;
		}
		case WM_CLOSE:
		{
			PostQuitMessage(0);
			exit(0);
			return 0;
		}
		case WM_KEYDOWN:
		{
			window -> keys[(unsigned int)wParam] = true;
			return 0;
		}
		case WM_KEYUP:
		{
			window -> keys[(unsigned int)wParam] = false;
			return 0;
		}
		case WM_LBUTTONDOWN:
		{
			window -> UpdateMouse(WINDOW_GET_X_LPARAM(lParam), WINDOW_GET_Y_LPARAM(lParam));
			window -> mouseButtons[0] = true;
			return 0;
		}
		case WM_LBUTTONUP:
		{
			window -> UpdateMouse(WINDOW_GET_X_LPARAM(lParam), WINDOW_GET_Y_LPARAM(lParam));
			window -> mouseButtons[0] = false;
			return 0;
		}
		case WM_MOUSEMOVE:
		{
			window -> UpdateMouse(WINDOW_GET_X_LPARAM(lParam), WINDOW_GET_Y_LPARAM(lParam));
			return 0;
		}
		default:
		{
			return DefWindowProc(hwnd, msg, wParam, lParam);
		}
	}
}
void Window::ProcessMessages() {
	MSG msg;
	ZeroMemory(&msg, sizeof(MSG));
	while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
}
