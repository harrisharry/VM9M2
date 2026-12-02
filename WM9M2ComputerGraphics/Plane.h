#pragma once
#include "Vector.h"
#include "Vertex.h"
#include <vector>
#include "Mesh.h"

STATIC_VERTEX addVertex(MathLib::Vec3f p, MathLib::Vec3f n, float tu, float tv)
{
	STATIC_VERTEX v;
	v.position= p;
	v.normal = n;
	v.tangent = MathLib::Vec4f(0, 0, 0, 1.0f); // For now
	v.tu = tu;
	v.tv = tv;
	return v;
}

class Plane
{
private:

	Mesh* mesh;
public:
	MathLib::Vec3f worldPosition = MathLib::Vec3f(0,1,0);
	std::vector<STATIC_VERTEX> vertices;
	Plane(Core* core) {

		vertices.push_back(addVertex(MathLib::Vec3f(-15, 0, -15),MathLib:: Vec3f(0, 1, 0), 0, 0));
		vertices.push_back(addVertex(MathLib::Vec3f(15, 0, -15), MathLib::Vec3f(0, 1, 0), 1, 0));
		vertices.push_back(addVertex(MathLib::Vec3f(-15, 0, 15), MathLib::Vec3f(0, 1, 0), 0, 1));
		vertices.push_back(addVertex(MathLib::Vec3f(15, 0, 15),	MathLib::Vec3f(0, 1, 0), 1, 1));
		std::vector <unsigned int > indices;
		indices.push_back(2); indices.push_back(1); indices.push_back(0);
		indices.push_back(1); indices.push_back(2); indices.push_back(3);

		mesh = new Mesh(core, vertices, indices);
	}

	void Draw(Core* core) {
		mesh->Draw(core);
	}
};