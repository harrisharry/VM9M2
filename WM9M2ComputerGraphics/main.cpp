#include "Math.h"
#include<Windows.h>
#include "Window.h"
#include "Core.h"
#include "ScreenSpaceTriangle.h"
#include "PSOManager.h"
#include "ScreenPrimitiveToDraw.h"

class firsttri
{
public:



	ScreenSpaceTriangle screenTriangle;
	PSOManager PSOManager;
	ScreenPrimitiveToDraw x;

	firsttri() {};

	void create(Core* core)
	{
		screenTriangle.create(core);
		x.Init("./vertexShader.txt", "./PixelShader.txt");
		PSOManager.createPSO(core, "Triangle", x.vertexShader, x.pixelShader, screenTriangle.inputLayoutDesc);
	}

	void draw(Core* core) {
		core->BeginRenderPass();
		PSOManager.bind(core, "Triangle");
		screenTriangle.draw(core);
	}
};

struct alignas (16) ConstantBuffer
{
	float time;
};

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
	PSTR lpCmdLine, int nCmdShow)
{
	Window win;
	win.Initialise(1024,1024,"Cool Window");

	Core core;
	core.Init(win.hwnd,win._width,win._height);
	//PSOManager.createPSO(&core,"Triangle",	vertexShader,pixelShader, screenTriangle.);

	firsttri tri;
	tri.create(&core);

	ConstantBuffer constBufferCPU;
	constBufferCPU.time = 0;

	while (true) {

		float dt = .01f;
		constBufferCPU.time += dt;
		core.BeginFrame();
		win.ProcessMessages();
		if (win.keys[VK_ESCAPE] == 1)
		{
			break;
		}
		tri.draw(&core);
		core.FinishFrame();
	}
	core.flushGraphicsQueue();
}