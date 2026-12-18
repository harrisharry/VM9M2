
#pragma once
#include "Shader.h"
#include <string>
//Uses by gameobjects to determine rendering attributes.
//E.g. What Shader to use, The PSO to bind.
struct Material {
public:

	Shader* shader;
	std::string psoName = "";
	bool useNormalMapping = true;

};