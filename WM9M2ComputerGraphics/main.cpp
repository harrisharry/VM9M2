#include "Math.h"
#include<Windows.h>
#include "Window.h"
#include "Core.h"
#include "ScreenSpaceTriangle.h"
#include "PSOManager.h"
#include "ScreenPrimitiveToDraw.h"
#include "SimpleTimer.hpp"
#include "ConstantBuffer.h"
#include "ShaderManager.h"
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
		//core->BeginRenderPass();
		//constBuffer->Update((void*) & constBuffer->data, sizeof(ConstantData), core->FrameIndex());
		//core->getCommandList()->SetGraphicsRootConstantBufferView(1, constBuffer->GetGPUAddress());
		//PSOManager.bind(core, "DefaultPSO");
		//screenTriangle.draw(core);
	}
};


int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
	PSTR lpCmdLine, int nCmdShow)
{
	Window win;
	win.Initialise(1024,1024,"Cool Window");

	Core core;
	core.Init(win.hwnd,win._width,win._height);


	ScreenSpaceTriangle triangleData; //Triangle data we want to draw.
	triangleData.create(&core);

	ShaderManager* shaderManager = new ShaderManager(&core);
	
	//Create the neccesary shader.
	Shader* lightsShader = shaderManager->HandleShaderCreation("LightsShader", "./vertexShader.txt", "./PulsingPixelShader.txt");

	//PSOs creation
	PSOManager* psoManager = new PSOManager();
	psoManager->createPSO(&core,"DefaultPSO",lightsShader->vertexShader, lightsShader->pixelShader,triangleData.inputLayoutDesc);

	//firsttri tri;
	//tri.create(&core);

	Constant_Buffer constBufferCPU;
	constBufferCPU.init(&core,256,5);

	SimpleTimer::Stopwatch timer;

	ConstantData dataStruct;
	dataStruct.time = 0;
	timer.Start();
	while (true) {

		timer.Stop();
		dataStruct.time += timer.GetStopwatchSeconds();
		timer.Start();
		for (int i = 0; i < 4; i++)
		{
			float angle = dataStruct.time + (i * M_PI / 2.0f);
			dataStruct.lights[i] = MathLib::Vec4f(win._width / 2.0f + (cosf(angle) * (win._width * 0.3f)),
				win._height / 2.0f + (sinf(angle) * (win._height * 0.3f)),
				0, 0);
		}



		core.BeginFrame();
		win.ProcessMessages();
		if (win.keys[VK_ESCAPE] == 1)
		{
			break;
		}
		//tri.draw(&core, &constBufferCPU);
		
		core.BeginRenderPass();
		lightsShader->pixelConstBuffers[0].Update("lights", &dataStruct.lights);
		lightsShader->pixelConstBuffers[0].Update("time", &dataStruct.time);
		//constBufferCPU.Update((void*)&constBufferCPU.data, sizeof(ConstantData), core.FrameIndex()); //Update the constant buffer on the GPU with the required data.
		//lightsShader->pixelConstBuffers[0].Update("time", );
		core.getCommandList()->SetGraphicsRootConstantBufferView(1, constBufferCPU.GetGPUAddress()); //Set the graphics root constant buffer view.
		psoManager->bind(&core, "DefaultPSO"); //Bind the pso.
		triangleData.draw(&core);


		core.FinishFrame();

		timer.Stop();
	}
	core.flushGraphicsQueue();
}