#pragma once

#include "Math.h"
#include "StaticMesh.h"
#include "AnimatedMesh.h"
#include<Windows.h>
#include "Window.h"
#include "Core.h"
#include "ScreenSpaceTriangle.h"
#include "PSOManager.h"
#include "ScreenPrimitiveToDraw.h"
#include "SimpleTimer.hpp"
#include "ConstantBuffer.h"
#include "ShaderManager.h"
#include "VertexLayoutCashe.h"
#include "Texture.hpp"

#include "Plane.h"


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
	//Shader* lightsShader = shaderManager->HandleShaderCreation("LightsShader", "./vertexShader.txt", "./PulsingPixelShader.txt");
	//Shader* normalsShader = shaderManager->HandleShaderCreation("NormalsShader","./NormalsVertexShader.txt", "./NormalsPixelShader.txt");
	//Different pixel shader to the normalsShader, but the pixel shader still outputs the normal of the object.
	Shader* animationShader = shaderManager->HandleShaderCreation("AnimationShader", "./AnimationVertexShader.txt","./NormalsPixelShader.txt");
	Shader* ATShader = shaderManager->HandleShaderCreation("AnimationTextureShader", "./ATVetexShader.txt", "./ATPixelShader.txt");
	//PSOs creation
	PSOManager* psoManager = new PSOManager();
	//psoManager->createPSO(&core,"DefaultPSO",lightsShader->vertexShader, lightsShader->pixelShader,VertexLayoutCashe::GetStaticLayout());
	//psoManager->createPSO(&core, "NormalsPSO", normalsShader->vertexShader,normalsShader->pixelShader, VertexLayoutCashe::GetStaticLayout());
	psoManager->createPSO(&core, "AnimationPSO", animationShader->vertexShader, animationShader->pixelShader, VertexLayoutCashe::GetAnimatedLayout());
	psoManager->createPSO(&core, "AnimationTexturePSO", ATShader->vertexShader, ATShader->pixelShader, VertexLayoutCashe::GetAnimatedLayout());

	TextureManager* textureManager = new TextureManager(&core);
	textureManager->SetBindPoints(ATShader->GetTextureBPReflection(&core));


	StaticMesh bunny;
	bunny.LoadMesh("./Models/Bunny.gem",&core);
	bunny.Scale(50);

	AnimatedMesh tRex;
	tRex.LoadMesh("./Models/TRex.gem", &core, textureManager);
	tRex.Scale(0.01);

	SimpleTimer::Stopwatch timer;

	ConstantData dataStruct;
	float totalTime = 0;
	dataStruct.time = 0;
	MathLib::Mat4 identity;
	timer.Start();
	float deltaTime = 0;
	//AnimationInstance instance = tRex.instance;
	while (true) {

		MathLib::Vec3f fromPos = MathLib::Vec3f(11 * std::cos(totalTime),5,11 * std::sinf(totalTime));
		MathLib::Mat4 lookAt = MathLib::Mat4::LookAt(fromPos, MathLib::Vec3f(0,1,0), MathLib::Vec3f(0,1,0));
		MathLib::Mat4 perspectiveMat = MathLib::Mat4::PrespectiveMatrix(1024 / 1024, 90.0f, 0.01, 10000);
		//MathLib::Mat4 viewProj = lookAt.mul(perspectiveMat);
		MathLib::Mat4 viewProj = perspectiveMat.mul(lookAt);


		timer.Stop();
		deltaTime = timer.GetStopwatchSeconds();
		totalTime += deltaTime;
		timer.Start();
		//for (int i = 0; i < 4; i++)
		//{
		//	float angle = dataStruct.time + (i * M_PI / 2.0f);
		//	dataStruct.lights[i] = MathLib::Vec4f(win._width / 2.0f + (cosf(angle) * (win._width * 0.3f)),
		//		win._height / 2.0f + (sinf(angle) * (win._height * 0.3f)),
		//		0, 0);
		//}



		core.BeginFrame();
		win.ProcessMessages();
		if (win.keys[VK_ESCAPE] == 1)
		{
			break;
		}
		//tri.draw(&core, &constBufferCPU);
		
		core.BeginRenderPass();
		


		//MathLib::Mat4 model = bunny.ModelMatrix();
		//normalsShader->vertexConstBuffers[0].Update("W", &model);
		//normalsShader->vertexConstBuffers[0].Update("VP",&viewProj);
		//psoManager->bind(&core, "NormalsPSO"); //Bind the pso.
		//normalsShader->Apply(&core);
		//simplePlane.Draw(&core);
		//sphereShape.Draw(&core);
		//bunny.Draw(&core);

		{
			//instance.Update("Run", deltaTime);
			tRex.instance.Update("Run",deltaTime);
			MathLib::Mat4 model = tRex.ModelMatrix();
			ATShader->vertexConstBuffers[0].Update("W", &model);
			ATShader->vertexConstBuffers[0].Update("VP", &viewProj);
			ATShader->vertexConstBuffers[0].Update("bones", tRex.instance.matrices);
			textureManager->UpdateTexturePS("tex", textureManager->CreateTexture(tRex.GetTextureFileNames()[0])->heapOffset);
			psoManager->bind(&core, "AnimationTexturePSO");
			ATShader->Apply(&core);
			tRex.Draw(&core);

		}

		core.FinishFrame();

		timer.Stop();
	}
	core.flushGraphicsQueue();
}