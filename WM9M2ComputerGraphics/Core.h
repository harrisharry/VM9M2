#pragma once
#include <d3d12.h>
#include <dxgi1_6.h>
#include <d3dcompiler.h>
#include <vector>
#include "Colour.h"

#pragma comment ( lib , "d3d12" )
#pragma comment ( lib , "dxgi" )
#pragma comment ( lib , "d3dcompiler.lib" )

#include "Barrier.h"
#include "Fence.h"
#include "DescriptorHeap.hpp"

class Core
{
public:
	//Represents a GPU in the hardware system.
	IDXGIAdapter1* adapter;

	//Core interfaces.
	ID3D12Device5* device;
	ID3D12CommandQueue* graphicsQueue;
	ID3D12CommandQueue* copyQueue;
	ID3D12CommandQueue* computeQueue;
	IDXGISwapChain3* swapchain;

	ID3D12CommandAllocator* graphicsCommandAllocator[2];
	ID3D12GraphicsCommandList4* graphicsCommandList[2];

	ID3D12DescriptorHeap* backbufferHeap;
	ID3D12Resource** backbuffers;

	GPUFence graphicsQueueFence[2];

	ID3D12DescriptorHeap* dsvHeap;
	ID3D12Resource* dsv;
	D3D12_CPU_DESCRIPTOR_HANDLE dsvHandle;

	D3D12_VIEWPORT viewport;
	D3D12_RECT scissorRect;


	ID3D12RootSignature* rootSignature;

	DescriptorHeap* srvHeap;


	void Init(HWND hwnd, int _width, int _height);
	void ResetCommandList() {

		unsigned int frameIndex = swapchain -> GetCurrentBackBufferIndex();
		//Reset the allocater and reset the list for the frame that we are currently writing to.
		graphicsCommandAllocator[frameIndex] -> Reset();
		graphicsCommandList[frameIndex] -> Reset(graphicsCommandAllocator[frameIndex], NULL);
	}
	/// <summary>
	/// Gets the current command list frame's command list. Used to issue commands.
	/// </summary>
	/// <returns></returns>
	ID3D12GraphicsCommandList4* getCommandList()
	{
		unsigned int frameIndex = swapchain -> GetCurrentBackBufferIndex();
		return graphicsCommandList[frameIndex];
	}
	//Close and excetue the list.
	void RunCommandList() {
		getCommandList() -> Close();
		ID3D12CommandList* lists[] = { getCommandList() };
		graphicsQueue -> ExecuteCommandLists(1, lists);
	}
	void flushGraphicsQueue() {
		graphicsQueueFence[0].signal(graphicsQueue);
		graphicsQueueFence[0].wait();
	}
	void BeginFrame() {
		//Find backbuffer index.
		unsigned int frameIndex = swapchain -> GetCurrentBackBufferIndex();
		//Wait for previous commands to finish.
		graphicsQueueFence[frameIndex].wait();

		//Find render target view at the index. Find the value from the heap and increment.by index.
		D3D12_CPU_DESCRIPTOR_HANDLE renderTargetViewHandle = backbufferHeap -> GetCPUDescriptorHandleForHeapStart();
		unsigned int renderTargetViewDescriptorSize = device -> GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
		renderTargetViewHandle.ptr += frameIndex * renderTargetViewDescriptorSize;

		ResetCommandList();
		Barrier::add(backbuffers[frameIndex], D3D12_RESOURCE_STATE_PRESENT,
			D3D12_RESOURCE_STATE_RENDER_TARGET, getCommandList());
		getCommandList() -> OMSetRenderTargets(1, &renderTargetViewHandle, FALSE, &dsvHandle);
		float color[4];
		color[0] = 0;
		color[1] = 0;
		color[2] = 1.0;
		color[3] = 1.0;
		getCommandList() -> ClearRenderTargetView(renderTargetViewHandle, color, 0, NULL);
		getCommandList() -> ClearDepthStencilView(dsvHandle, D3D12_CLEAR_FLAG_DEPTH, 1.0f, 0, 0, NULL);
	}
	void FinishFrame() {
		unsigned int frameIndex = swapchain -> GetCurrentBackBufferIndex();
		Barrier::add(backbuffers[frameIndex], D3D12_RESOURCE_STATE_RENDER_TARGET,
			D3D12_RESOURCE_STATE_PRESENT, getCommandList());
		RunCommandList();
		graphicsQueueFence[frameIndex].signal(graphicsQueue);
		swapchain -> Present(1, 0);

	}
	void UploadResource(ID3D12Resource* dstResource, const void* data, unsigned int size,
		D3D12_RESOURCE_STATES targetState, D3D12_PLACED_SUBRESOURCE_FOOTPRINT* texFootprint = NULL);

	void init(Core* core, void* vertices, int vertexSizeInBytes, int numVertices) {

	}
	/// <summary>
	/// Resets the command lists, and sets the root signiture.
	/// </summary>
	void BeginRenderPass() {
		getCommandList() -> RSSetViewports(1, &viewport);
		getCommandList() -> RSSetScissorRects(1, &scissorRect);
		getCommandList() -> SetGraphicsRootSignature(rootSignature);
		getCommandList() -> SetDescriptorHeaps(1, &srvHeap->heap);
	}
	int FrameIndex() {
		return swapchain->GetCurrentBackBufferIndex();
	}

};