#pragma 

#include "Math.h"
#include "StaticMesh.h"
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

#include "Plane.h"

class AnimatedMesh
{
private:

	std::vector<Mesh*> meshes;
	Animation animation;
	MathLib::Mat4 modelMatrix;

public:
	//Test for animation instance
	AnimationInstance instance;


	void LoadMesh(std::string fileName, Core* core) {
		GEMLoader::GEMModelLoader loader;

		std::vector<GEMLoader::GEMMesh> gemmeshes;
		GEMLoader::GEMAnimation gemAnimation;
		loader.load(fileName, gemmeshes, gemAnimation);

		for (int i = 0; i < gemmeshes.size(); i++)
		{
			std::vector<Animated_Vertex> vertices;
			for (int j = 0; j < gemmeshes[i].verticesAnimated.size(); j++)
			{
				Animated_Vertex v;
				memcpy(&v, &gemmeshes[i].verticesAnimated[j], sizeof(Animated_Vertex));
				vertices.push_back(v);
			}

			Mesh* mesh = new Mesh(core, vertices, gemmeshes[i].indices);
			meshes.push_back(mesh);
		}

		//Load animation data 
		for (int i = 0; i < gemAnimation.bones.size(); i++)
		{
			Bone bone;
			bone.name = gemAnimation.bones[i].name;
			memcpy(&bone.offset, &gemAnimation.bones[i].offset, 16 * sizeof(float));
			bone.parentIndex = gemAnimation.bones[i].parentIndex;
			animation.skeleton.bones.push_back(bone); //Add the newly created bones to the
		}
		for (int i = 0; i < gemAnimation.animations.size(); i++)
		{
			std::string name = gemAnimation.animations[i].name;
			AnimationSequence aseq;
			aseq.ticksPerSecond = gemAnimation.animations[i].ticksPerSecond;
			for (int n = 0; n < gemAnimation.animations[i].frames.size(); n++)
			{
				AnimationFrame frame;
				for (int index = 0; index < gemAnimation.animations[i].frames[n].positions.size(); index++)
				{
					MathLib::Vec3f p;
					MathLib::Quaternion q;
					MathLib::Vec3f s;
					memcpy(&p, &gemAnimation.animations[i].frames[n].positions[index], sizeof(MathLib::Vec3f));
					frame.positions.push_back(p);
					memcpy(&q, &gemAnimation.animations[i].frames[n].rotations[index], sizeof(MathLib::Quaternion));
					frame.rotations.push_back(q);
					memcpy(&s, &gemAnimation.animations[i].frames[n].scales[index], sizeof(MathLib::Vec3f));
					frame.scales.push_back(s);
				}
				aseq.frames.push_back(frame);
			}
			animation.animations.insert({ name, aseq });
		}

		instance.animation = &animation;
		
	}



	void Draw(Core* core) {
		for (int i = 0; i < meshes.size(); i++)
		{
			meshes[i]->Draw(core);
		}
	}

	void Scale(float scale = 1)
	{
		modelMatrix.Scale(scale);
	}
	MathLib::Mat4 ModelMatrix() {
		return modelMatrix;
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
	//Shader* lightsShader = shaderManager->HandleShaderCreation("LightsShader", "./vertexShader.txt", "./PulsingPixelShader.txt");
	//Shader* normalsShader = shaderManager->HandleShaderCreation("NormalsShader","./NormalsVertexShader.txt", "./NormalsPixelShader.txt");
	//Different pixel shader to the normalsShader, but the pixel shader still outputs the normal of the object.
	Shader* animationShader = shaderManager->HandleShaderCreation("AnimationShader", "./AnimationVertexShader.txt","./NormalsPixelShader.txt");
	//PSOs creation
	PSOManager* psoManager = new PSOManager();
	//psoManager->createPSO(&core,"DefaultPSO",lightsShader->vertexShader, lightsShader->pixelShader,VertexLayoutCashe::GetStaticLayout());
	//psoManager->createPSO(&core, "NormalsPSO", normalsShader->vertexShader,normalsShader->pixelShader, VertexLayoutCashe::GetStaticLayout());
	psoManager->createPSO(&core, "AnimationPSO", animationShader->vertexShader, animationShader->pixelShader, VertexLayoutCashe::GetAnimatedLayout());

	StaticMesh bunny;
	bunny.LoadMesh("./Models/Bunny.gem",&core);
	bunny.Scale(50);

	AnimatedMesh tRex;
	tRex.LoadMesh("./Models/TRex.gem", &core);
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
			animationShader->vertexConstBuffers[0].Update("W", &model);
			animationShader->vertexConstBuffers[0].Update("VP", &viewProj);
			animationShader->vertexConstBuffers[0].Update("bones", tRex.instance.matrices);
			psoManager->bind(&core, "AnimationPSO");
			animationShader->Apply(&core);
			tRex.Draw(&core);

		}

		core.FinishFrame();

		timer.Stop();
	}
	core.flushGraphicsQueue();
}