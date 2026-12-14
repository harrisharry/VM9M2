#pragma once
#define STB_IMAGE_IMPLEMENTATION
#include "Math.h"
#include "StaticMesh.h"
#include "AnimatedMesh.h"
#include<Windows.h>
#include "Window.h"
#include "Core.h"
#include "ScreenSpaceTriangle.h"
#include "PSOManager.h"
#include "ScreenPrimitiveToDraw.h"
#include "ConstantBuffer.h"
#include "ShaderManager.h"
#include "VertexLayoutCashe.h"
#include "Texture.hpp"
#include "GameObject.h"
#include "Plane.h"
#include "Camera.hpp"


#include "GraphicsEngine.h"



int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
	PSTR lpCmdLine, int nCmdShow)
{
	std::vector<Engine::GameObject> gameObjects;


	SimpleTimer::Stopwatch timer;

	GraphicsEngine graphics;
	graphics.IntialiseSubSystem();


	float totalTime = 0;
	float deltaTime = 0;
	timer.Start();
	while (true) {

		if (graphics.ShouldClose())
		{
			break;
		}


		timer.Stop();
		deltaTime = timer.GetStopwatchSeconds();
		totalTime += deltaTime;
		timer.Start();


		graphics.Update(deltaTime);

	}

} 