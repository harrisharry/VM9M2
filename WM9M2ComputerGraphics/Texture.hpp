#pragma once


#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <string>

#include <d3d12.h>
#include <dxgi1_6.h>
#include <d3dcompiler.h>

class TextureData
{
public:
	int width = 0;
	int height = 0;
	int channels = 0;

	unsigned char* texels;
	void LoadData(std::string filename) {
		unsigned char* texels = stbi_load(filename.c_str(), &width, &height, &channels, 0);
		if (channels == 3) {
			channels = 4;
			unsigned char* texelsWithAlpha = new unsigned char[width * height * channels];
			for (int i = 0; i < (width * height); i++) {
				texelsWithAlpha[i * 4] = texels[i * 3];
				texelsWithAlpha[(i * 4) + 1] = texels[(i * 3) + 1];
				texelsWithAlpha[(i * 4) + 2] = texels[(i * 3) + 2];
				texelsWithAlpha[(i * 4) + 3] = 255;
			}
			// Initialize texture using width, height, channels, and texelsWithAlpha
			delete[] texelsWithAlpha;
		}
		else {
			// Initialize texture using width, height, channels, and texels
		}
		stbi_image_free(texels);
	}
};

class Texture
{
private:

public:
	ID3D12Resource* tex;
	int heapOffset;
};