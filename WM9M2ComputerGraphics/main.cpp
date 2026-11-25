#include "Math.h"
#include<Windows.h>
#include "Window.h"
#include "Core.h"
#include "ScreenSpaceTriangle.h"
#include "PSOManager.h"
#include "ScreenPrimitiveToDraw.h"
#include "SimpleTimer.hpp"
#include "ConstantBuffer.h"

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
		x.Init("./vertexShader.txt", "./PulsingPixelShader.txt");
		PSOManager.createPSO(core, "Triangle", x.vertexShader, x.pixelShader, screenTriangle.inputLayoutDesc);
	}

	void draw(Core* core, Constant_Buffer* constBuffer) {
		core->BeginRenderPass();
		constBuffer->Update((void*) & constBuffer->time, sizeof(constBuffer->time), core->FrameIndex());
		core->getCommandList()->SetGraphicsRootConstantBufferView(1, constBuffer->GetGPUAddress(core->FrameIndex()));
		PSOManager.bind(core, "Triangle");
		screenTriangle.draw(core);
	}
};


int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
	PSTR lpCmdLine, int nCmdShow)
{
	Window win;
	win.Initialise(1024,1024,"Cool Window");

	Core core;
	core.Init(win.hwnd,win._width,win._height);

	firsttri tri;
	tri.create(&core);

	Constant_Buffer constBufferCPU;
	constBufferCPU.init(&core,256,1);
	constBufferCPU.time = 0;

	SimpleTimer::Stopwatch timer;
	timer.Start();
	while (true) {

		timer.Stop();
		constBufferCPU.time += timer.GetStopwatchSeconds();
		timer.Start();
		core.BeginFrame();
		win.ProcessMessages();
		if (win.keys[VK_ESCAPE] == 1)
		{
			break;
		}
		tri.draw(&core, &constBufferCPU);
		core.FinishFrame();

		timer.Stop();
	}
	core.flushGraphicsQueue();
}