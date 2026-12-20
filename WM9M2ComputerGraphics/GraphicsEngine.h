#pragma once

#include "Math.h"
#include<Windows.h>
#include "Window.h"
#include "Camera.hpp"
#include "Texture.hpp"
#include "Material.hpp"
#include "ShaderManager.h"
#include "PSOManager.h"
#include "VertexLayoutCashe.h"
#include "AnimatedMesh.h"
#include "StaticMesh.h"
#include "SimpleTimer.hpp"
#include "GameObject.h"
#include "Light.hpp"


#include "Plane.h"

class SubSystem {
public:
	virtual void IntialiseSubSystem() = 0;
	virtual void Update(float deltaTime) = 0;
};



class GraphicsEngine : public SubSystem
{
private:
	Window win = Window();
	Core* core = new Core();
	ShaderManager* shaderManager;
	PSOManager* psoManager;
	TextureManager* textureManager;

	std::vector<Engine::GameObject> gameObjects;

	Camera* mainCamera = new Camera(MathLib::Vec3f(0, 5, -5));

	Light pointLight = Light(MathLib::Vec3f(-1,-1.0f,1), 2);


	void HandleCameraControls(Camera& mainCamera, Window win, float deltaTime) {

		//Test camera rotation.
		if (win.keys[VK_LEFT] == 1) {
			//Rotate camera based on mouse movement.

			mainCamera.RotateCamera(MathLib::Vec3f(0, -(45 * deltaTime * mainCamera.Speed()), 0));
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





		//if(win.mouseState->delta.x > 0)
		//	mainCamera.RotateCamera(MathLib::Vec3f(0, (45 * deltaTime * mainCamera.Speed()), 0));
		//else if(win.mouseState->delta.x < 0)
		//	mainCamera.RotateCamera(MathLib::Vec3f(0, ( - 45 * deltaTime * mainCamera.Speed()), 0));


		//if (win.mouseState->delta.y > .5f)
		//	mainCamera.RotateCamera(MathLib::Vec3f((45 * deltaTime * mainCamera.Speed()) * 1.5f, 0, 0));
		//else if (win.mouseState->delta.y < -.5f)
		//	mainCamera.RotateCamera(MathLib::Vec3f(-45 * deltaTime * mainCamera.Speed() * 1.5f,0 , 0));

		//Handle moving position.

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

		win.mouseState->delta = MathLib::Vec3f(0, 0, 0);
	}

public:


	virtual void IntialiseSubSystem() override {

		win.Initialise(2560,1440,"Cool Window");
		mainCamera->CalculateAspectRatio(win._width,win._height);
		core->Init(win.hwnd,win._width,win._height);


		shaderManager = new ShaderManager(core);


		win.mouseState->CalculateCenterOfWindow(win.hwnd);

		//Create shaders.
		//Shader* lightsShader = shaderManager->HandleShaderCreation("LightsShader", "./vertexShader.txt", "./PulsingPixelShader.txt");
		Shader* normalsShader = shaderManager->HandleShaderCreation("NormalsShader", "./StaticVertexShader.txt", "./NormalsPixelShader.txt");
		//Different pixel shader to the normalsShader, but the pixel shader still outputs the normal of the object.
		//Shader* animationShader = shaderManager->HandleShaderCreation("AnimationShader", "./AnimationVertexShader.txt", "./NormalsPixelShader.txt");
		Shader* ATShader = shaderManager->HandleShaderCreation("AnimationTextureShader", "./ATVetexShader.txt", "./ATPixelShader.txt");
		Shader* AnimNormalMapping = shaderManager->HandleShaderCreation("AnimatedNormalMappingShader","./ATVetexShader.txt", "./DifuseBRDF.txt");
		Shader* BRDFOnly = shaderManager->HandleShaderCreation("BRDFOnly", "./StaticVertexShader.txt", "./BRDFOnlyPixelShader.txt");
		Shader* StaticNormalMapping = shaderManager->HandleShaderCreation("StaticNormalMappingShader", "./StaticVertexShader.txt", "./DifuseBRDF.txt");
		Shader* StaticNormalMappingInstancing = shaderManager->HandleShaderCreation("StaticNormalMappingInstancing", "./StaticInstancingVertexShader.txt", "./DifuseBRDF.txt");
		Shader* basicColour = shaderManager->HandleShaderCreation("BasicColour", "./StaticVertexShader.txt", "./BasicColourPixelShader.txt");
		//Create PSO.
		psoManager = new PSOManager();
		//psoManager->createPSO(&core,"DefaultPSO",lightsShader->vertexShader, lightsShader->pixelShader,VertexLayoutCashe::GetStaticLayout());
		psoManager->createPSO(core, "NormalsPSO", normalsShader->vertexShader, normalsShader->pixelShader, VertexLayoutCashe::GetStaticLayout());
		//psoManager->createPSO(core, "AnimationPSO", animationShader->vertexShader, animationShader->pixelShader, VertexLayoutCashe::GetAnimatedLayout());
		psoManager->createPSO(core, "AnimationTexturePSO", ATShader->vertexShader, ATShader->pixelShader, VertexLayoutCashe::GetAnimatedLayout());
		psoManager->createPSO(core, "BRDFOnlyPSO", BRDFOnly->vertexShader, BRDFOnly->pixelShader, VertexLayoutCashe::GetStaticLayout());
		psoManager->createPSO(core,"StaticBRDF", StaticNormalMapping->vertexShader, StaticNormalMapping->pixelShader, VertexLayoutCashe::GetStaticLayout());
		psoManager->createPSO(core, "AnimatedBRDF", AnimNormalMapping->vertexShader, AnimNormalMapping->pixelShader, VertexLayoutCashe::GetAnimatedLayout());
		psoManager->createPSO(core, "BasicColourPSO", basicColour->vertexShader, basicColour->pixelShader, VertexLayoutCashe::GetStaticLayout());
		psoManager->createPSO(core, "StaticInstancingPSO", StaticNormalMappingInstancing->vertexShader, StaticNormalMappingInstancing->pixelShader, VertexLayoutCashe::GetStaticInstanceLayout());

		//Create texture manager.
		textureManager = new TextureManager(core);
		Texture* skyTexture = textureManager->CreateTexture("./Models/Textures/SkyMapTexture.png");
		Texture* defaultNormalTexture = textureManager->CreateTexture("./Models/Textures/DefaultNormal.png"); //Create default.
		Texture* defaultTexture = textureManager->CreateTexture("./Models/Textures/DefaultTexture.png"); //Create default.

		textureManager->SetBindPoints(AnimNormalMapping->GetTextureBPReflection(core));

		//Load the meshes required.

		//StaticMesh bunny(textureManager);
		//bunny.LoadMesh("./Models/Bunny.gem", core);
		//bunny.Scale(50);

		Mesh* tRex = new AnimatedMesh(textureManager);
		tRex->LoadMesh("./Models/TRex.gem", core);
		tRex->ScaleMesh(0.01);

		Mesh* treeMesh = new StaticMesh(textureManager);
		std::vector<INSTANCE> data = { INSTANCE{ MathLib::Mat4() }, INSTANCE{ MathLib::Mat4::Translate(MathLib::Vec3f(0,0,10)) } };
		treeMesh->SetMeshInstance(data);
		treeMesh->LoadMesh("./Models/acacia_003.gem", core);
		treeMesh->ScaleMesh(.05f);

		Material* treeMat = new Material;
		treeMat->psoName = "StaticInstancingPSO";
		treeMat->shader = StaticNormalMappingInstancing;
		Engine::GameObject tree("Tree",treeMesh,treeMat);
		gameObjects.emplace_back(tree);

		Material* mat1 = new Material();
		mat1->psoName = "AnimatedBRDF";
		mat1->shader = AnimNormalMapping;
		Engine::GameObject player("Player", tRex, mat1);
		//player.SetTexture(skyTexture, TextureType::ALBEDO);
		player.GetAnimationController()->SetAnimationState("Run");
		player.GetAnimationController()->PlayAnimation();
		gameObjects.emplace_back(player);

		Material* mat2 = new Material();
		mat2->psoName = "NormalsPSO";
		mat2->shader = normalsShader;
		mat2->useNormalMapping = false;
		Plane* floorMesh = new Plane(textureManager,core);
		Engine::GameObject floorPlane("Floor", floorMesh, mat2);
		gameObjects.emplace_back(floorPlane);


		Material* skyDomeMat = new Material();
		skyDomeMat->psoName = "BasicColourPSO";
		skyDomeMat->shader = basicColour;
		skyDomeMat->useNormalMapping = false;
		Engine::GameObject skyDome("Sky_Dome", new Sphere(core, 10,10,1,textureManager,true), skyDomeMat);
		skyDome.SetTexture(skyTexture,TextureType::ALBEDO);
		skyDome.SetTexture(defaultNormalTexture, TextureType::NORMALS);
		skyDome.GetMesh()->ScaleMesh(99);
		MathLib::Quaternion rotation(MathLib::Vec3f(0, 0, MathLib::ToRadians(180)));
		skyDome.GetMesh()->ModelMatrix() = skyDome.GetMesh()->ModelMatrix() * rotation.ToMatrix();
		gameObjects.emplace_back(skyDome);

	}
	bool ShouldClose() {
		if (win.keys[VK_ESCAPE] == 1)
		{
			return true;
		}

		return false;
	}

	virtual void Update(float deltaTime) override
	{
		core->BeginFrame();
		win.ProcessMessages();
		float speed = 2.0f;

		HandleCameraControls(*mainCamera, win, deltaTime);

		

		MathLib::Mat4 perspectiveProj = mainCamera->CaculatePerpectiveMatrix();
		MathLib::Mat4 viewMatrix = mainCamera->CalcualteViewMatrix();

		MathLib::Mat4 viewProj = perspectiveProj * viewMatrix;
		core->BeginRenderPass();


		//Draw all gameobjects.
		//No AABB to use to test whether objects are within the cameras viewing planes to be culled. All objects are sent to the GPU.
		for (int i = 0; i < gameObjects.size(); i++) {
			
			AnimationController* anim = gameObjects[i].GetAnimationController();
			if (anim != nullptr) {
				anim->Update(deltaTime);
				gameObjects[i].GetMat()->shader->vertexConstBuffers[0].Update("bones", (void*)(anim->GetMatrices())); //Load the matrices for current animation to be played.
			}
			if (gameObjects[i].GetMat()->useNormalMapping) {
				//Send light information to the shader.
				gameObjects[i].GetMat()->shader->pixelConstBuffers[0].Update("lightDirection", (void*)(&pointLight._lightDirection));
				gameObjects[i].GetMat()->shader->pixelConstBuffers[0].Update("lightColour", (void*)&pointLight.colour);
				gameObjects[i].GetMat()->shader->pixelConstBuffers[0].Update("intensity", (void*)&pointLight.intensity);
			}

			//	---- TODO: Create a Transform class that stores a gameobjects world position, its scale, rotation. Build the model matrix from this instead.
			MathLib::Mat4 modelMatrix = gameObjects[i].GetMesh()->ModelMatrix(); //Get the objects model matrix. This should really be created via the objects transform component. 


			//Update constant buffers corrisponding to the object.
			//Can be done once per frame. 
			gameObjects[i].GetMat()->shader->vertexConstBuffers[0].Update("W", &modelMatrix); //Upload model matrix to const buffer.
			gameObjects[i].GetMat()->shader->vertexConstBuffers[0].Update("VP", &viewProj);//Upload the projection * model matrix.


			std::array<Texture*, 2> textures = gameObjects[i].GetTexture();

			// ----- TODO: Create a AnimationPlayer / AnimationFSM to play animations. Then that AnimationPlayer will provide what matrices should be used to transform the mesh into its animation.

				if (textures[TextureType::ALBEDO] != nullptr) {
					textureManager->UpdateTexturePS("tex", textures[TextureType::ALBEDO]->heapOffset);
				}
				if (textures[TextureType::NORMALS] != nullptr)
				{
					textureManager->UpdateTexturePS("normalsTexture", textures[TextureType::NORMALS]->heapOffset);
				}
				psoManager->bind(core, gameObjects[i].GetMat()->psoName);
				gameObjects[i].GetMat()->shader->Apply(core);
				if (gameObjects[i].GetMat()->psoName == "StaticInstancingPSO") //If instancing
				{
					gameObjects[i].GetMesh()->DrawInstancedMesh(core);
				}
				else { 
					gameObjects[i].Draw(core);
				}
			
		}

		core->FinishFrame();



	}



	Shader* GetShader(std::string shaderName) {
		return shaderManager->GetShader(shaderName);
	}
};

