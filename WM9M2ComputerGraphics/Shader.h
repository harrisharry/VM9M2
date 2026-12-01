#pragma once
#include "Core.h"
#include <fstream>
#include <sstream>


class Shader {

private:

	ID3DBlob* vertexShader;
	ID3DBlob* pixelShader;
	ID3DBlob* status;

	std::string ReadShaderFile(std::string fileName) {
		std::ifstream file(fileName);
		std::stringstream buffer;
		buffer << file.rdbuf();
		return buffer.str();
	}
	void CompileShaderFromStrings(std::string vertexShaderIn, std::string pixelShaderIn) {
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

public:

	Shader(std::string vertexFileDirectory, std::string pixelFileDirectory) {
		CompileShaderFromStrings(vertexFileDirectory, pixelFileDirectory);
	}
};