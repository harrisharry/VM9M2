#pragma once
#include "MeshData.h"
#include "Texture.hpp"
class Mesh
{
protected:
	std::vector<MeshData*> meshes;
	MathLib::Mat4 modelMatrix;
	Texture* texture = nullptr; //Store its textures. Test for now is just a singular texture. Used when drawing mesh.
public:
	virtual void LoadMesh(std::string fileName, Core* core) = 0;
	virtual  Animation* GetAnimationData() { return nullptr; }
	virtual std::vector<std::string> GetTextureFileNames() {
		return std::vector<std::string>();
	}
	virtual Texture* GetTexture() {
		return texture;
	}
	void DrawMesh(Core* core) {
		for (int i = 0; i < meshes.size(); i++) {
			meshes[i]->Draw(core);
		}
	}
	MathLib::Mat4 ModelMatrix() {
		return modelMatrix;
	}
	void SetTexture(Texture* t) {
		texture = t;
	}
	void ScaleMesh(float scalar) {
		modelMatrix.Scale(scalar);
	}
};