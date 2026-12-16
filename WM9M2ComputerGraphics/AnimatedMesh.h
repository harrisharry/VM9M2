#pragma once

#include "Mesh.h"
#include <vector>
#include <string>
#include "GEMLoader.h"

class AnimatedMesh : public Mesh
{
private:
	TextureManager* manager;
	Animation animation;
	
	std::vector<std::string> textureFiles;
	

public:
	//Test for animation instance
	//AnimationInstance instance;

	AnimatedMesh(TextureManager* managerRef, bool flipNormals = false) {
		manager = managerRef;
		flippedNormals = flipNormals;
	}
	virtual void Mesh::LoadMesh(std::string fileName, Core* core) override {
		GEMLoader::GEMModelLoader loader;
		std::vector<GEMLoader::GEMMesh> gemmeshes;
		GEMLoader::GEMAnimation gemAnimation;

		loader.load(fileName, gemmeshes, gemAnimation);

		for (int i = 0; i < gemmeshes.size(); i++)
		{
			std::vector<Animated_Vertex> vertices;
			for (int j = 0; j < gemmeshes[i].verticesAnimated.size(); j++)
			{
				GEMLoader::GEMAnimatedVertex gemV = gemmeshes[i].verticesAnimated[j];
				
				Animated_Vertex v;
				memcpy(&v, &gemmeshes[i].verticesAnimated[j], sizeof(Animated_Vertex));

				if (flippedNormals) {
					v.normal = v.normal * -1;
				}
				vertices.push_back(v);
			}

			//Get the texture names.
			textureFiles.emplace_back(gemmeshes[i].material.find("albedo").getValue());
			textureFiles.emplace_back(gemmeshes[i].material.find("nh").getValue());
			//Load the textures.
			Texture* texture = manager->CreateTexture(textureFiles[0]); //Load & create the albedo texture using the texture manager.
			SetTexture(texture, TextureType::ALBEDO); //Make sure that the albedo texture created is stored in the mesh to be used in shaders.
			texture = manager->CreateTexture(textureFiles[1]); //Load & create the normals texture using the texture manager.
			SetTexture(texture, TextureType::NORMALS); //Make sure that the albedo texture created is stored in the mesh to be used in shaders.
			MeshData* mesh = new MeshData(core, vertices, gemmeshes[i].indices);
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
	}

	Animation* GetAnimationData() override {
		return &animation;
	}
	virtual std::vector<std::string> GetTextureFileNames() override {
		return textureFiles;
	}
};