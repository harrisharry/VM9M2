#pragma once
#include "AnimatedMesh.h"
#include "Material.hpp"
#include <string>"

namespace Engine {
	class GameObject
	{
	private:
		Mesh* mesh = nullptr;
		Material* mat;
		AnimationController animController;


		void InitialiseAnimationController() {
			animController = AnimationController(mesh->GetAnimationData());
		}

		//Transform
	public:
		std::string name = "";

		GameObject(std::string objectName) {
			name = objectName;
		}
		GameObject(std::string objectName, Mesh* objMesh) {
			mesh = objMesh;
			name = objectName;
		}
		GameObject(std::string objectName, Mesh* objMesh, Material* material) {
			mesh = objMesh;
			name = objectName;
			mat = material;
			InitialiseAnimationController();
		}

		//Check if the mesh has a mesh for drawing.
		bool HasMesh() {
			if (mesh == nullptr)
				return false;
			return true;
		}
		void Draw(Core* core) {
			if (HasMesh()) {
				mesh->DrawMesh(core);
			}
		}
		Mesh* GetMesh() {
			return mesh;
		}
		const Material* GetMat() const{
			return mat;
		}
		AnimationController* GetAnimationController()  {
			return &animController;
		}
	};
}


