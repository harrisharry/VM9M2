#pragma once
#include "Animation.h"
#include "Core.h"
#include "Vertex.h"
#include "VertexLayoutCashe.h"
#include <vector>

struct INSTANCE
{
	MathLib::Mat4 w;
};

class MeshData
{
private:

	ID3D12Resource* vertexBuffer;
	ID3D12Resource* indexBuffer;
	ID3D12Resource* instanceBuffer;
	D3D12_VERTEX_BUFFER_VIEW vbView;
	D3D12_INDEX_BUFFER_VIEW ibView;
	D3D12_VERTEX_BUFFER_VIEW instancedView;
	D3D12_INPUT_LAYOUT_DESC inputLayoutDesc;
	unsigned int numMeshIndices;
	std::vector<INSTANCE> instancedData;

	void LoadFromVerts(Core* core, std::vector <STATIC_VERTEX> vertices, std::vector <unsigned int> indices)
	{
		Init(core, &vertices[0], sizeof(STATIC_VERTEX), vertices.size(), &indices[0], indices.size());
		inputLayoutDesc = VertexLayoutCashe::GetStaticLayout();
	}
	void LoadFromVerts(Core* core, std::vector <Animated_Vertex> vertices, std::vector <unsigned int > indices)
	{
		Init(core, &vertices[0], sizeof(Animated_Vertex), vertices.size(), &indices[0], indices.size());
		inputLayoutDesc = VertexLayoutCashe::GetAnimatedLayout();
	}
	void Init(Core* core,void* vertices,int vertexSizeInBytes, int numVertices,unsigned int* indices, int numIndices) {


		HRESULT hr;
		D3D12_HEAP_PROPERTIES heapprops = {};
		heapprops.Type = D3D12_HEAP_TYPE_DEFAULT;
		heapprops.CreationNodeMask = 1;
		heapprops.VisibleNodeMask = 1;

		//Create vertex buffer on the GPU.
		D3D12_RESOURCE_DESC vbDesc = {};
		vbDesc.Width = numVertices * vertexSizeInBytes;
		vbDesc.Height = 1;
		vbDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		vbDesc.DepthOrArraySize = 1;
		vbDesc.MipLevels = 1;
		vbDesc.SampleDesc.Count = 1;
		vbDesc.SampleDesc.Quality = 0;
		vbDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;

		core->device->CreateCommittedResource(&heapprops, D3D12_HEAP_FLAG_NONE, &vbDesc,
			D3D12_RESOURCE_STATE_COMMON, NULL, IID_PPV_ARGS(&vertexBuffer));

		core->UploadResource(vertexBuffer, vertices, numVertices * vertexSizeInBytes,
			D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER);

		vbView.BufferLocation = vertexBuffer->GetGPUVirtualAddress();
		vbView.StrideInBytes = vertexSizeInBytes;
		vbView.SizeInBytes = numVertices * vertexSizeInBytes;

		//Create the Index buffer on the GPU.
		D3D12_RESOURCE_DESC ibDesc;
		memset(&ibDesc, 0, sizeof(D3D12_RESOURCE_DESC));
		ibDesc.Width = numIndices * sizeof(unsigned int);
		ibDesc.Height = 1;
		ibDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		ibDesc.DepthOrArraySize = 1;
		ibDesc.MipLevels = 1;
		ibDesc.SampleDesc.Count = 1;
		ibDesc.SampleDesc.Quality = 0;
		ibDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
		hr = core -> device -> CreateCommittedResource(&heapprops, D3D12_HEAP_FLAG_NONE, &ibDesc,
			D3D12_RESOURCE_STATE_COMMON, NULL, IID_PPV_ARGS(&indexBuffer));
		core ->UploadResource(indexBuffer, indices, numIndices * sizeof(unsigned int),
			D3D12_RESOURCE_STATE_INDEX_BUFFER);

		//Create view for the index buffer.
		ibView.BufferLocation = indexBuffer -> GetGPUVirtualAddress();
		ibView.Format = DXGI_FORMAT_R32_UINT;
		ibView.SizeInBytes = numIndices * sizeof(unsigned int);
		numMeshIndices = numIndices;

		if (instancedData.size() != 0) //Only creates something if it already has instanced data before init is calle .
		{
			//Create instance buffer on the GPU.
			D3D12_RESOURCE_DESC instancedDesc{};
			instancedDesc.Width = numVertices * vertexSizeInBytes;
			instancedDesc.Height = 1;
			instancedDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
			instancedDesc.DepthOrArraySize = 1;
			instancedDesc.MipLevels = 1;
			instancedDesc.SampleDesc.Count = 1;
			instancedDesc.SampleDesc.Quality = 0;
			instancedDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;

			core->device->CreateCommittedResource(&heapprops, D3D12_HEAP_FLAG_NONE, &instancedDesc,
				D3D12_RESOURCE_STATE_COMMON, NULL, IID_PPV_ARGS(&instanceBuffer));

			core->UploadResource(instanceBuffer, &instancedData[0], instancedData.size() * sizeof(INSTANCE),
				D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER);

			instancedView.BufferLocation = instanceBuffer->GetGPUVirtualAddress();
			instancedView.StrideInBytes = sizeof(INSTANCE);
			instancedView.SizeInBytes = instancedData.size() * sizeof(INSTANCE);
		}
	}

public:
	MeshData() = default; //Uninitialised.
	//Load from animated vertices.
	MeshData(Core* core, std::vector <Animated_Vertex> vertices, std::vector<unsigned int> indicies)
	{
		LoadFromVerts(core, vertices, indicies);
	}
	//Load from static vertices.
	MeshData(Core* core, std::vector <STATIC_VERTEX> vertices, std::vector<unsigned int> indicies, std::vector<INSTANCE> instances = std::vector<INSTANCE>())
	{
		instancedData = instances;
		LoadFromVerts(core,vertices,indicies);
	}
	void SetInstanceData(std::vector<INSTANCE> instanceData) {
		instancedData = instanceData;
	}
	void Draw(Core* core) {
		core->getCommandList()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		core->getCommandList()->IASetVertexBuffers(0,1,&vbView);
		core->getCommandList()->IASetIndexBuffer(&ibView);
		core->getCommandList()->DrawIndexedInstanced(numMeshIndices, 1, 0, 0, 0);
	}
	void DrawInstanced(Core* core) {
		if (instanceBuffer == nullptr) return; //Don't do anything if the instanceBuffer wasnt set up. Safety.

		D3D12_VERTEX_BUFFER_VIEW bufferViews[2]{ vbView, instancedView };
		core->getCommandList()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		core->getCommandList() -> IASetVertexBuffers(0, 2, bufferViews);
		core->getCommandList() -> IASetIndexBuffer(&ibView);
		core->getCommandList() -> DrawIndexedInstanced(numMeshIndices, instancedData.size(), 0, 0, 0);
	}
};

