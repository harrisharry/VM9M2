#pragma once


#include "stb_image.h"
#include <string>

#include <d3d12.h>
#include <dxgi1_6.h>
#include <d3dcompiler.h>

#include "Core.h"

class TextureData
{
public:
	int width = 0;
	int height = 0;
	int channels = 0;
	unsigned char* texels;

	TextureData() {}
	TextureData(int w, int h, int c, unsigned char* t) {
		width = w;
		height = h;
		channels = c;

		int dataSize = width * height * channels;
		texels = new unsigned char[dataSize];
		memcpy(texels, t, dataSize);
	}
};

class Texture
{
private:

public:
	std::string textureName;
	TextureData data;
	ID3D12Resource* tex;
	int heapOffset;
	DXGI_FORMAT format;

	void Init(Core* core, TextureData textData) {
		data = textData;
		format = DXGI_FORMAT_R8G8B8A8_UNORM;

		D3D12_HEAP_PROPERTIES heapDesc;
		memset(&heapDesc, 0, sizeof(D3D12_HEAP_PROPERTIES));
		heapDesc.Type = D3D12_HEAP_TYPE_DEFAULT;

		D3D12_RESOURCE_DESC textureDesc;
		memset(&textureDesc, 0, sizeof(D3D12_RESOURCE_DESC));
		textureDesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
		textureDesc.Width = data.width;
		textureDesc.Height = data.height;
		textureDesc.DepthOrArraySize = 1;
		textureDesc.MipLevels = 1;
		textureDesc.Format = format;
		textureDesc.SampleDesc.Count = 1;
		textureDesc.SampleDesc.Quality = 0;
		textureDesc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
		textureDesc.Flags = D3D12_RESOURCE_FLAG_NONE;

		core -> device -> CreateCommittedResource(&heapDesc, D3D12_HEAP_FLAG_NONE, &textureDesc,
			D3D12_RESOURCE_STATE_COPY_DEST, NULL, IID_PPV_ARGS(&tex));

		D3D12_RESOURCE_DESC desc = tex -> GetDesc();
		unsigned long long size;
		D3D12_PLACED_SUBRESOURCE_FOOTPRINT footprint;
		core -> device -> GetCopyableFootprints(&desc, 0, 1, 0, &footprint, NULL, NULL, &size);

		unsigned int alignedWidth = ((data.width * data.channels) + 255) & ~255;
		core -> UploadResource(tex, data.texels, alignedWidth * data.height,
			D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, &footprint);

		D3D12_CPU_DESCRIPTOR_HANDLE srvHandle = core->srvHeap->GetNextCPUHandle();
		D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
		srvDesc.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
		srvDesc.Format = format;
		srvDesc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
		srvDesc.Texture2D.MipLevels = 1;
		core -> device -> CreateShaderResourceView(tex, &srvDesc, srvHandle);
		heapOffset = core->srvHeap->used - 1;
	}
};

#include <map>
class TextureManager
{
private:
	Core* coreRef;
	std::map<std::string, Texture*> textures; //Texture name to required texture.
	std::map<std::string, int> textureBindPoints;

	TextureData LoadTextureFromFile(std::string filename) {
		int width = 0;
		int height = 0;
		int channels = 0;
		TextureData textureData;
		std::string projectFilename = "./" + filename; //Add a dot so it always finds it in the directory.
		unsigned char* texels = stbi_load(projectFilename.c_str(), &width, &height, &channels, 0);
		if (channels == 3 ) {
			channels = 4;
			unsigned char* texelsWithAlpha = new unsigned char[width * height * channels];
			for (int i = 0; i < (width * height); i++) {
				texelsWithAlpha[i * 4] = texels[i * 3];
				texelsWithAlpha[(i * 4) + 1] = texels[(i * 3) + 1];
				texelsWithAlpha[(i * 4) + 2] = texels[(i * 3) + 2];
				texelsWithAlpha[(i * 4) + 3] = 255;
			}
			// Initialize texture using width, height, channels, and texelsWithAlpha
			textureData = TextureData(width, height, channels, texelsWithAlpha);
			//delete[] texelsWithAlpha;
		}
		else {
			// Initialize texture using width, height, channels, and texels
			textureData = TextureData(width, height, channels,texels);
		}
		stbi_image_free(texels);

		return textureData;
	}

	//Returns false if the data is invalid.
	bool ValidateTexuteData(TextureData data) {
		if (data.channels == 0 || data.width == 0 || data.height == 0) {
			return false;
		}

		return true;
	}
public:

	TextureManager(Core* core) {
		coreRef = core;
	}

	Texture* CreateTexture(std::string filename) {

		if (textures.contains(filename)) return textures[filename]; //First check if it is already created a texture with that name. If it has return that texture.

		//Load the texture data.
		TextureData tData = LoadTextureFromFile(filename);
		Texture* t = new Texture(); 
		if (!ValidateTexuteData(tData)) {
			return nullptr;
		}

		t->textureName = filename;
		t->Init(coreRef,tData);

		textures.insert({filename, t});
		

		return t;
	}
	void UpdateTexturePS(std::string name, int heapOffset) {
		UINT bindPoint = textureBindPoints[name];
		D3D12_GPU_DESCRIPTOR_HANDLE handle = coreRef-> srvHeap->gpuHandle;
		handle.ptr = handle.ptr + (UINT64)(heapOffset - bindPoint) * (UINT64)coreRef-> srvHeap->incrementSize;
		coreRef-> getCommandList() -> SetGraphicsRootDescriptorTable(2, handle);
	}
	void SetBindPoints(std::map<std::string, int> bps) {
		textureBindPoints = bps;
	}
};