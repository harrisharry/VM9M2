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
		constBuffer->Update((void*) & constBuffer->data, sizeof(ConstantData), core->FrameIndex());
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
	constBufferCPU.init(&core,256,5);
	constBufferCPU.data.time = 0;

	SimpleTimer::Stopwatch timer;
	timer.Start();
	while (true) {

		timer.Stop();
		constBufferCPU.data.time += timer.GetStopwatchSeconds();
		timer.Start();
		for (int i = 0; i < 4; i++)
		{
			float angle = constBufferCPU.data.time + (i * M_PI / 2.0f);
			constBufferCPU.data.lights[i] = MathLib::Vec4f(win._width / 2.0f + (cosf(angle) * (win._width * 0.3f)),
				win._height / 2.0f + (sinf(angle) * (win._height * 0.3f)),
				0, 0);
		}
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