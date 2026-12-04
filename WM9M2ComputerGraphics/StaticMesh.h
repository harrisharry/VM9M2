#pragma once
#include "Math.h"
#include "Mesh.h"
#include <vector>
#include "GEMLoader.h"
class StaticMesh
{
private:

	std::vector<Mesh*> meshes;
	MathLib::Mat4 modelMatrix;


public:

	void LoadMesh(std::string fileName, Core* core) {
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
				v.normal = MathLib::Vec3f(0, 1, 0);
				vertices.push_back(v);
			}

			Mesh* mesh = new Mesh(core, vertices,gemmeshes[i].indices);
			meshes.push_back(mesh);
		}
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

