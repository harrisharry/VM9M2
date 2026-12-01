#pragma once
#include "Core.h"
#include "Vector.h"
#include <map>

struct ConstantData {
	float time = 0;
	float padding[3];
	MathLib::Vec4f lights[4];
};

struct ConstantBufferVariable
{
	unsigned int offset = 0;
	unsigned int size = 0;
};

class  alignas(16) Constant_Buffer {
public:

	std::string name = "";
	std::map<std::string, ConstantBufferVariable> constantBufferData;

	ID3D12Resource* constantBuffer;
	unsigned char* buffer;
	unsigned int cbSizeInBytes;
	unsigned int maxDrawCalls;
	unsigned int offsetIndex;


	void init(Core* core, unsigned int sizeInBytes, int _maxDrawCalls = 1024)
	{
		//cbSizeInBytes = (sizeInBytes + 255) & ~255;
		//HRESULT hr;
		//D3D12_HEAP_PROPERTIES heapprops = {};
		//heapprops.Type = D3D12_HEAP_TYPE_UPLOAD;
		//heapprops.CreationNodeMask = 1;
		//heapprops.VisibleNodeMask = 1;
		//D3D12_RESOURCE_DESC cbDesc = {};
		//cbDesc.Width = cbSizeInBytes * frames;
		//cbDesc.Height = 1;
		//cbDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		//cbDesc.DepthOrArraySize = 1;
		//cbDesc.MipLevels = 1;
		//cbDesc.SampleDesc.Count = 1;
		//cbDesc.SampleDesc.Quality = 0;
		//cbDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
		//hr = core -> device -> CreateCommittedResource(&heapprops, D3D12_HEAP_FLAG_NONE, &cbDesc,
		//	D3D12_RESOURCE_STATE_GENERIC_READ, NULL, __uuidof(ID3D12Resource), (void**)&constantBuffer);
		//hr = constantBuffer -> Map(0, NULL, (void**)&buffer);

		cbSizeInBytes = (sizeInBytes + 255) & ~255;
		maxDrawCalls = _maxDrawCalls;
		unsigned int cbSizeInBytesAligned = cbSizeInBytes * maxDrawCalls;
		//numInstances = _ maxDrawCalls;
		offsetIndex = 0;
		HRESULT hr;
		D3D12_HEAP_PROPERTIES heapprops = {};
		heapprops.Type = D3D12_HEAP_TYPE_UPLOAD;
		heapprops.CreationNodeMask = 1;
		heapprops.VisibleNodeMask = 1;
		D3D12_RESOURCE_DESC cbDesc = {};
		cbDesc.Width = cbSizeInBytesAligned;
		cbDesc.Height = 1;
		cbDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		cbDesc.DepthOrArraySize = 1;
		cbDesc.MipLevels = 1;
		cbDesc.SampleDesc.Count = 1;
		cbDesc.SampleDesc.Quality = 0;
		cbDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
		core -> device -> CreateCommittedResource(&heapprops, D3D12_HEAP_FLAG_NONE, &cbDesc, D3D12_RESOURCE_STATE_GENERIC_READ, NULL,
			IID_PPV_ARGS(&constantBuffer));
		constantBuffer -> Map(0, NULL, (void**)&buffer);
	}

	void Update(std::string name, void* data)
	{
		//memcpy(buffer + (frame * cbSizeInBytes), data, sizeInBytes);
		ConstantBufferVariable cbVariable = constantBufferData[name];
		unsigned int offset = offsetIndex * cbSizeInBytes;
		memcpy(&buffer[offset + cbVariable.offset],data,cbVariable.size);
	}
	void Next() {
		offsetIndex++;
		if (offsetIndex >= maxDrawCalls)
		{
			offsetIndex = 0;
		}
	}

	D3D12_GPU_VIRTUAL_ADDRESS GetGPUAddress() const
	{
		return (constantBuffer -> GetGPUVirtualAddress() + (offsetIndex * cbSizeInBytes));
	}
};