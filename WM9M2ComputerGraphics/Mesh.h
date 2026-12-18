#pragma once
#include "MeshData.h"
#include "Texture.hpp"
#include <array>
enum TextureType
{
	ALBEDO,
	NORMALS,
	
};

class Mesh
{
protected:
	TextureManager* manager;
	std::vector<MeshData*> meshes;
	MathLib::Mat4 modelMatrix;
	bool flippedNormals = false;
	std::vector<INSTANCE> instances;

	//Stores textures.
	std::array<Texture*, 2> meshTextures {};//NOTE: Needs to be the number of texture types
public:
	virtual void LoadMesh(std::string fileName, Core* core) = 0;
	virtual  Animation* GetAnimationData() { return nullptr; }
	virtual std::vector<std::string> GetTextureFileNames() {
		return std::vector<std::string>();
	}
	std::array<Texture*, 2> GetTexture() {
		return meshTextures;
	}
	void DrawMesh(Core* core) {
		for (int i = 0; i < meshes.size(); i++) {
			meshes[i]->Draw(core);
		}
	}
	void SetMeshInstance(std::vector<INSTANCE> data) {
		instances = data;
	}
	void DrawInstancedMesh(Core* core) {
		for (int i = 0; i < meshes.size(); i++) {
			meshes[i]->DrawInstanced(core);
		}
	}
	MathLib::Mat4& ModelMatrix() {
		return modelMatrix;
	}
	void SetTexture(Texture* t, TextureType type) {
		meshTextures[type] = t;
	}
	void ScaleMesh(float scalar) {
		modelMatrix.Scale(scalar);
	}
};