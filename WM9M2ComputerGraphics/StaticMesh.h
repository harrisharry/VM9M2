#pragma once
#include "Math.h"
#include "Mesh.h"
#include <vector>
#include "GEMLoader.h"
class StaticMesh : public Mesh
{
private:

	MathLib::Mat4 modelMatrix;


public:

	StaticMesh(TextureManager* managerRef,bool flipNormals = false) {
		flippedNormals = flipNormals;
		manager = managerRef;
	}
	void LoadMesh(std::string fileName, Core* core) override {
		GEMLoader::GEMModelLoader loader;

		std::vector<GEMLoader::GEMMesh> gemmeshes;
		loader.load(fileName,gemmeshes);

		for (int i = 0; i < gemmeshes.size(); i++)
		{
			std::vector<STATIC_VERTEX> vertices;
			for (int j = 0; j < gemmeshes[i].verticesStatic.size(); j++)
			{
				STATIC_VERTEX v;
				memcpy(&v, &gemmeshes[i].verticesStatic[j], sizeof(STATIC_VERTEX));
				if (flippedNormals) {
					v.normal = v.normal * -1;
				}
				vertices.push_back(v);
			}

			//Load the textures.
			std::vector<std::string> textureFiles;
			textureFiles.emplace_back(gemmeshes[i].material.find("albedo").getValue());
			textureFiles.emplace_back(gemmeshes[i].material.find("nh").getValue());

			Texture* texture = manager->CreateTexture(textureFiles[0]);
			SetTexture(texture, TextureType::ALBEDO);
			texture = manager->CreateTexture(textureFiles[1]);
			SetTexture(texture, TextureType::NORMALS);

			MeshData* mesh = new MeshData(core, vertices,gemmeshes[i].indices,instances);
			meshes.push_back(mesh);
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

