#pragma once
#include "Shader.h"
#include <map>
#include <string>
#
class ShaderManager
{
private:
	std::map<std::string, Shader*> shaders; //Store shader using a string name as a key.
	Core* coreRef;
public:
	ShaderManager(Core* core)
	{
		coreRef = core;
	}

	/// <summary>
	/// Creates and stores the shader for the manager to handle and be used via the manager.
	/// </summary>
	/// <param name="shaderIdentifier"> Name identifier for the shader.</param>
	/// <param name="vertexShaderFileDir">Vertex shader HSLS file directory location.</param>
	/// <param name="pixelShaderFileDir">Pixelshader HSLS file directory location</param>
	/// <returns></returns>
	Shader* HandleShaderCreation(std::string shaderIdentifier,std::string vertexShaderFileDir, std::string pixelShaderFileDir) {

		Shader* shader = new Shader(coreRef,vertexShaderFileDir, pixelShaderFileDir);
		shaders.insert({ shaderIdentifier,shader });
		return shader;
	}

	/// <summary>
	/// Creates a shader using the directory of shader code as text files.
	/// </summary>
	/// <param name="vertexShaderFileDir">Vertex shader HSLS file directory location.</param>
	/// <param name="pixelShaderFileDir">Pixel shader HSLS file directory location.</param>
	/// <returns>The newly created shared, unmanaged by the manager</returns>
	Shader* CreateShader(std::string vertexShaderFileDir, std::string pixelShaderFileDir) {

		return new Shader(coreRef,vertexShaderFileDir,pixelShaderFileDir);
	}

	Shader* GetShader(std::string shaderName)
	{
		return shaders[shaderName];
	}

};

