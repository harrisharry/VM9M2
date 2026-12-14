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
#include "SimpleTimer.hpp"
#include "ConstantBuffer.h"
#include "ShaderManager.h"
#include "VertexLayoutCashe.h"
#include "Texture.hpp"
#include "GameObject.h"
#include "Plane.h"
#include "Camera.hpp"

void HandleCameraControls(Camera& mainCamera,Window win, float deltaTime) {

	//Test camera rotation.
		if (win.keys[VK_LEFT] == 1) {
			
			mainCamera.RotateCamera(MathLib::Vec3f(0,-(45 * deltaTime * mainCamera.Speed()), 0));
		}
		if (win.keys[VK_RIGHT] == 1) {
			mainCamera.RotateCamera(MathLib::Vec3f(0, 45 * deltaTime * mainCamera.Speed(), 0));
		}
		if (win.keys[VK_UP] == 1) {
			mainCamera.RotateCamera(MathLib::Vec3f(-45 * deltaTime * mainCamera.Speed(), 0, 0));
		}
		if (win.keys[VK_DOWN] == 1) {
			mainCamera.RotateCamera(MathLib::Vec3f(45 * deltaTime * mainCamera.Speed(), 0, 0));
		}

	//NOTE: Tried to use mouse delta but because the screen is small, and the mouse can go out of window, it isnt very intuitive.
	//if (win.mouseState->delta.x > 25) {
	//	mainCamera.RotateCamera(MathLib::Vec3f(0, -(45 * deltaTime * mainCamera.Speed()), 0));
	//}
	//else if (win.mouseState->delta.x < -25) {

	//	mainCamera.RotateCamera(MathLib::Vec3f(0, 45 * deltaTime * mainCamera.Speed(), 0));
	//}


	if (win.keys[87] == 1) { //If the w key is pressed.
		mainCamera.MoveCameraForward(deltaTime);
	}
	if (win.keys[83] == 1) { //If the s key is pressed.
		mainCamera.MoveCameraBackward(deltaTime);
	}
	if (win.keys[65] == 1) { //If the a key is pressed.
		mainCamera.MoveCameraLeft(deltaTime);
	}
	if (win.keys[68] == 1) { //If the d key is pressed.
		mainCamera.MoveCameraRight(deltaTime);
	}
	if (win.keys[VK_SPACE] == 1) //If the space bar is pressed
	{
		mainCamera.MoveCameraUp(deltaTime);
	}
	if (win.keys[VK_CONTROL] == 1) {
		mainCamera.MoveCameraDown(deltaTime);
	}
}


int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
	PSTR lpCmdLine, int nCmdShow)
{
	Window win;
	win.Initialise(1024,1024,"Cool Window");

	Core core;
	core.Init(win.hwnd,win._width,win._height);

	ShaderManager* shaderManager = new ShaderManager(&core);
	
	//Create the neccesary shader.
	//Shader* lightsShader = shaderManager->HandleShaderCreation("LightsShader", "./vertexShader.txt", "./PulsingPixelShader.txt");
	Shader* normalsShader = shaderManager->HandleShaderCreation("NormalsShader","./NormalsVertexShader.txt", "./NormalsPixelShader.txt");
	//Different pixel shader to the normalsShader, but the pixel shader still outputs the normal of the object.
	Shader* animationShader = shaderManager->HandleShaderCreation("AnimationShader", "./AnimationVertexShader.txt","./NormalsPixelShader.txt");
	Shader* ATShader = shaderManager->HandleShaderCreation("AnimationTextureShader", "./ATVetexShader.txt", "./ATPixelShader.txt");
	//PSOs creation
	PSOManager* psoManager = new PSOManager();
	//psoManager->createPSO(&core,"DefaultPSO",lightsShader->vertexShader, lightsShader->pixelShader,VertexLayoutCashe::GetStaticLayout());
	psoManager->createPSO(&core, "NormalsPSO", normalsShader->vertexShader,normalsShader->pixelShader, VertexLayoutCashe::GetStaticLayout());
	psoManager->createPSO(&core, "AnimationPSO", animationShader->vertexShader, animationShader->pixelShader, VertexLayoutCashe::GetAnimatedLayout());
	psoManager->createPSO(&core, "AnimationTexturePSO", ATShader->vertexShader, ATShader->pixelShader, VertexLayoutCashe::GetAnimatedLayout());

	TextureManager* textureManager = new TextureManager(&core);
	textureManager->SetBindPoints(ATShader->GetTextureBPReflection(&core));

	std::vector<Engine::GameObject> gameObjects;

	StaticMesh bunny;
	bunny.LoadMesh("./Models/Bunny.gem",&core);
	bunny.Scale(50);

	AnimatedMesh* tRex = new AnimatedMesh;
	tRex->LoadMesh("./Models/TRex.gem", &core, textureManager);
	tRex->Scale(0.01);

	StaticMesh tree;
	tree.LoadMesh("./Models/acacia_003.gem",&core);


	SimpleTimer::Stopwatch timer;

	ConstantData dataStruct;
	float totalTime = 0;
	dataStruct.time = 0;
	MathLib::Mat4 identity;
	timer.Start();
	float deltaTime = 0;
	//AnimationInstance instance = tRex.instance;
	
	Camera mainCamera;
	mainCamera._worldPosiion = MathLib::Vec3f(0, 5, -5);

	Material mat1;
	mat1.psoName = "AnimationTexturePSO";
	mat1.shader = ATShader;
	Engine::GameObject player("Player",tRex, &mat1);
	player.GetAnimationController()->SetAnimationState("Run");
	gameObjects.emplace_back(player);


	Plane* floor = new Plane(&core);

	while (true) {

		 

		timer.Stop();
		deltaTime = timer.GetStopwatchSeconds();
		totalTime += deltaTime;
		timer.Start();

		

		core.BeginFrame();
		win.ProcessMessages();
		float speed = 2.0f;
		if (win.keys[VK_ESCAPE] == 1)
		{
			break;
		}

		HandleCameraControls(mainCamera,win,deltaTime);


		//mainCamera._worldPosiion = MathLib::Vec3f(11 * std::cos(totalTime), 5, 11 * std::sinf(totalTime));

		MathLib::Mat4 perspectiveProj = mainCamera.CaculatePerpectiveMatrix();
		MathLib::Mat4 viewMatrix = mainCamera.CalcualteViewMatrix();

		MathLib::Mat4 viewProj = perspectiveProj * viewMatrix;

		
		core.BeginRenderPass();
		





		//MathLib::Mat4 model = tRex.ModelMatrix();
		//model.Translate(MathLib::Vec3f(0, 0, -5));
		//normalsShader->vertexConstBuffers[0].Update("W", &model);
		//normalsShader->vertexConstBuffers[0].Update("VP", &viewProj);
		//psoManager->bind(&core, "NormalsPSO");
		//normalsShader->Apply(&core);
		//tRex.Draw(&core);
		


		//{
		//	MathLib::Mat4 identity[256]; //Temporary.
		//	//instance.Update("Run", deltaTime);
		//	tRex->instance.Update("Run", deltaTime);
		//	MathLib::Mat4 model = tRex->ModelMatrix();
		//	ATShader->vertexConstBuffers[0].Update("W", &model);
		//	ATShader->vertexConstBuffers[0].Update("VP", &viewProj);
		//	ATShader->vertexConstBuffers[0].Update("bones", identity);
		//	ATShader->vertexConstBuffers[0].Update("bones", tRex->instance.matrices);
		//	textureManager->UpdateTexturePS("tex", textureManager->CreateTexture(tRex->GetTextureFileNames()[0])->heapOffset);
		//	psoManager->bind(&core, "AnimationTexturePSO");
		// 
		//	ATShader->Apply(&core);
		//	tRex->Draw(&core);

		//}


		MathLib::Mat4 modelMatrix;


		modelMatrix = player.GetMesh()->ModelMatrix();
		//player.GetMesh()->instance.Update("Run", deltaTime); //Update the animation in the gameobject.
		player.GetAnimationController()->PlayAnimation();
		player.GetAnimationController()->Update(deltaTime);
		//	---- TODO: Create a Transform class that stores a gameobjects world position, its scale, rotation. Build the model matrix from this instead.
		modelMatrix = player.GetMesh()->ModelMatrix(); //Get the objects model matrix. This should really be created via the objects transform component. 
		
		//Update constant buffers corrisponding to the object.
		player.GetMat()->shader->vertexConstBuffers[0].Update("W", &modelMatrix); //Upload model matrix to const buffer.
		player.GetMat()->shader->vertexConstBuffers[0].Update("VP", &viewProj);//Upload the projection * model matrix.

		// ----- TODO: Create a AnimationPlayer / AnimationFSM to play animations. Then that AnimationPlayer will provide what matrices should be used to transform the mesh into its animation.
		player.GetMat()->shader->vertexConstBuffers[0].Update("bones", (void*)(player.GetAnimationController()->GetMatrices())); //Load the matrices for current animation to be played.
		textureManager->UpdateTexturePS("tex",textureManager->CreateTexture(player.GetMesh()->GetTextureFileNames()[0])->heapOffset);
		psoManager->bind(&core, player.GetMat()->psoName);
		player.GetMat()->shader->Apply(&core);
		player.Draw(&core);
		
		modelMatrix = MathLib::Mat4();
		normalsShader->vertexConstBuffers[0].Update("W", &modelMatrix);
		normalsShader->vertexConstBuffers[0].Update("VP", &viewProj);
		psoManager->bind(&core, "NormalsPSO");
		normalsShader->Apply(&core);
		floor->Draw(&core);

		core.FinishFrame();

		timer.Stop();
	}
	core.flushGraphicsQueue();

	win.mouseState->delta = MathLib::Vec3f(0,0,0);

} 