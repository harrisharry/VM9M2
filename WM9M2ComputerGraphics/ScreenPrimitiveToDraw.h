#pragma once
#include <d3d12.h>
#include <dxgi1_6.h>
#include <d3dcompiler.h>
#include <string>
#include <fstream >
#include <sstream >
#include "ScreenSpaceTriangle.h"


class ScreenPrimitiveToDraw {

public:

	ScreenSpaceTriangle* tri;
	ID3DBlob* vertexShader;
	ID3DBlob* pixelShader;
	ID3DBlob* status;
	void Init(std::string vertexShaderIn, std::string pixelShaderIn) {


		std::string vertexShaderStr = ReadShaderFile(vertexShaderIn);
		std::string pixelShaderStr = ReadShaderFile(pixelShaderIn);
		HRESULT hr = D3DCompile(vertexShaderStr.c_str(), strlen(vertexShaderStr.c_str()), NULL,
			NULL, NULL, "VS", "vs_5_0", 0, 0, &vertexShader, &status);
		if (FAILED(hr))
		{
			(char*)status->GetBufferPointer();
		}
		hr = D3DCompile(pixelShaderStr.c_str(), strlen(pixelShaderStr.c_str()), NULL, NULL,
			NULL, "PS", "ps_5_0", 0, 0, &pixelShader, &status);
		if (FAILED(hr))
		{
			(char*)status->GetBufferPointer();
		}

	}
	std::string ReadShaderFile(std::string fileName) {
		std::ifstream file(fileName);
		std::stringstream buffer;
		buffer << file.rdbuf();
		return buffer.str();
	}



};