#pragma once
#include "Core.h"
#include <fstream>
#include <sstream>
#include <vector>
#include "ConstantBuffer.h"

class Shader {


public:
	ID3DBlob* vertexShader;
	ID3DBlob* pixelShader;
	ID3DBlob* status;

	std::vector<Constant_Buffer> vertexConstBuffers;
	std::vector<Constant_Buffer> pixelConstBuffers;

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


	Shader(Core* core,std::string vertexFileDirectory, std::string pixelFileDirectory) {
		CompileShaderFromStrings(vertexFileDirectory, pixelFileDirectory);
		ReflectShaders(core);
	}

	void ReflectShaders(Core* core) {
		ID3D12ShaderReflection* reflection;
		D3DReflect(vertexShader->GetBufferPointer(), vertexShader->GetBufferSize(), IID_PPV_ARGS(&reflection));
		D3D12_SHADER_DESC desc;
		reflection->GetDesc(&desc);

		for (int i = 0; i < desc.ConstantBuffers; i++) {

			Constant_Buffer buffer;
			ID3D12ShaderReflectionConstantBuffer* constantBuffer = reflection->GetConstantBufferByIndex(i);
			D3D12_SHADER_BUFFER_DESC cbDesc;
			constantBuffer->GetDesc(&cbDesc);
			buffer.name = cbDesc.Name;
			unsigned int totalSize = 0;

			for (int j = 0; j < cbDesc.Variables; j++)
			{
				ID3D12ShaderReflectionVariable* var = constantBuffer->GetVariableByIndex(j);
				D3D12_SHADER_VARIABLE_DESC vDesc;
				var->GetDesc(&vDesc);
				ConstantBufferVariable bufferVariable;
				bufferVariable.offset = vDesc.StartOffset;
				bufferVariable.size = vDesc.Size;
				buffer.constantBufferData.insert({vDesc.Name,bufferVariable});
				totalSize += bufferVariable.size;
			}
			buffer.init(core,totalSize);
			vertexConstBuffers.emplace_back(buffer);
		}

		{
			ID3D12ShaderReflection* reflection;
			D3DReflect(pixelShader->GetBufferPointer(), pixelShader->GetBufferSize(), IID_PPV_ARGS(&reflection));
			D3D12_SHADER_DESC desc;
			reflection->GetDesc(&desc);

			for (int i = 0; i < desc.ConstantBuffers; i++) {

				Constant_Buffer buffer;
				ID3D12ShaderReflectionConstantBuffer* constantBuffer = reflection->GetConstantBufferByIndex(i);
				D3D12_SHADER_BUFFER_DESC cbDesc;
				constantBuffer->GetDesc(&cbDesc);
				buffer.name = cbDesc.Name;
				unsigned int totalSize = 0;

				for (int j = 0; j < cbDesc.Variables; j++)
				{
					ID3D12ShaderReflectionVariable* var = constantBuffer->GetVariableByIndex(j);
					D3D12_SHADER_VARIABLE_DESC vDesc;
					var->GetDesc(&vDesc);
					ConstantBufferVariable bufferVariable;
					bufferVariable.offset = vDesc.StartOffset;
					bufferVariable.size = vDesc.Size;
					buffer.constantBufferData.insert({ vDesc.Name,bufferVariable });
					totalSize += bufferVariable.size;
				}
				buffer.init(core, totalSize);
				pixelConstBuffers.emplace_back(buffer);
			}
		}

	}
	std::map<std::string, int > GetTextureBPReflection(Core* core)
	{
		ID3D12ShaderReflection* reflection;
		D3DReflect(vertexShader->GetBufferPointer(), vertexShader->GetBufferSize(), IID_PPV_ARGS(&reflection));
		D3D12_SHADER_DESC desc;
		reflection->GetDesc(&desc);

		std::map<std::string, int > textureBindPoints;

		for (int i = 0; i < desc.BoundResources; i++)
		{
			D3D12_SHADER_INPUT_BIND_DESC bindDesc;
			reflection -> GetResourceBindingDesc(i, &bindDesc);
			if (bindDesc.Type == D3D_SIT_TEXTURE)
			{
				textureBindPoints.insert({ bindDesc.Name , bindDesc.BindPoint });
			}
		}
		return textureBindPoints;
	}
	void Apply(Core* core) {
		for (int i = 0; i < vertexConstBuffers.size(); i++)
		{
			core->getCommandList()->SetGraphicsRootConstantBufferView(0, vertexConstBuffers[i].GetGPUAddress());
			vertexConstBuffers[i].Next();
		}
		for (int i = 0; i < pixelConstBuffers.size(); i++) {
			core->getCommandList()->SetGraphicsRootConstantBufferView(0, pixelConstBuffers[i].GetGPUAddress());
			pixelConstBuffers[i].Next();
		}
	}
};