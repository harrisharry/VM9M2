#pragma once
#include "Vector.h"
#include "Vertex.h"
#include <vector>
#include "MeshData.h"



class ShapeMesh : public StaticMesh
{
protected:
	MathLib::Vec3f worldPosition = MathLib::Vec3f(0, 1, 0);
	std::vector<STATIC_VERTEX> vertices;
	std::vector<unsigned int> indices;

	STATIC_VERTEX addVertex(MathLib::Vec3f p, MathLib::Vec3f n, float tu, float tv)
	{
		STATIC_VERTEX v;
		v.position = p;
		v.normal = n;
		v.tangent = MathLib::Vec4f(0, 0, 0, 1.0f); // For now
		v.tu = tu;
		v.tv = tv;
		return v;
	}
	ShapeMesh(TextureManager* manager) : StaticMesh(manager){

	}
	virtual void Init(Core* core) = 0;
	

};

class Plane : public ShapeMesh
{
protected:

public:
	Plane(TextureManager* manager,Core* core) : ShapeMesh(manager) {

		Init(core);

	}

	virtual void Init(Core* core) override {

		vertices.push_back(addVertex(MathLib::Vec3f(-15, 0, -15), MathLib::Vec3f(0, 1, 0), 0, 0));
		vertices.push_back(addVertex(MathLib::Vec3f(15, 0, -15), MathLib::Vec3f(0, 1, 0), 1, 0));
		vertices.push_back(addVertex(MathLib::Vec3f(-15, 0, 15), MathLib::Vec3f(0, 1, 0), 0, 1));
		vertices.push_back(addVertex(MathLib::Vec3f(15, 0, 15), MathLib::Vec3f(0, 1, 0), 1, 1));
		indices.push_back(2); indices.push_back(1); indices.push_back(0);
		indices.push_back(1); indices.push_back(2); indices.push_back(3);

		MeshData* mesh = new MeshData(core, vertices, indices);

		meshes.emplace_back(mesh);
	}

};

class Square : public ShapeMesh
{
public:

	Square(Core* core ) : ShapeMesh(manager) {
	
		Init(core);
	}

	virtual void Init(Core* core) override
	{
		MathLib::Vec3f p0 = MathLib::Vec3f(-1.0f, -1.0f, -1.0f);
		MathLib::Vec3f p1 = MathLib::Vec3f(1.0f, -1.0f, -1.0f);
		MathLib::Vec3f p2 = MathLib::Vec3f(1.0f, 1.0f, -1.0f);
		MathLib::Vec3f p3 = MathLib::Vec3f(-1.0f, 1.0f, -1.0f);
		MathLib::Vec3f p4 = MathLib::Vec3f(-1.0f, -1.0f, 1.0f);
		MathLib::Vec3f p5 = MathLib::Vec3f(1.0f, -1.0f, 1.0f);
		MathLib::Vec3f p6 = MathLib::Vec3f(1.0f, 1.0f, 1.0f);
		MathLib::Vec3f p7 = MathLib::Vec3f(-1.0f, 1.0f, 1.0f);

		vertices.push_back(addVertex(p0, MathLib::Vec3f(0.0f, 0.0f, -1.0f), 0.0f, 1.0f));
		vertices.push_back(addVertex(p1, MathLib::Vec3f(0.0f, 0.0f, -1.0f), 1.0f, 1.0f));
		vertices.push_back(addVertex(p2, MathLib::Vec3f(0.0f, 0.0f, -1.0f), 1.0f, 0.0f));
		vertices.push_back(addVertex(p3, MathLib::Vec3f(0.0f, 0.0f, -1.0f), 0.0f, 0.0f));

		vertices.push_back(addVertex(p5, MathLib::Vec3f(0.0f, 0.0f, 1.0f), 0.0f, 1.0f));
		vertices.push_back(addVertex(p4, MathLib::Vec3f(0.0f, 0.0f, 1.0f), 1.0f, 1.0f));
		vertices.push_back(addVertex(p7, MathLib::Vec3f(0.0f, 0.0f, 1.0f), 1.0f, 0.0f));
		vertices.push_back(addVertex(p6, MathLib::Vec3f(0.0f, 0.0f, 1.0f), 0.0f, 0.0f));

		vertices.push_back(addVertex(p4, MathLib::Vec3f(-1.0f, 0.0f, 0.0f), 0.0f, 1.0f));
		vertices.push_back(addVertex(p0, MathLib::Vec3f(-1.0f, 0.0f, 0.0f), 1.0f, 1.0f));
		vertices.push_back(addVertex(p3, MathLib::Vec3f(-1.0f, 0.0f, 0.0f), 1.0f, 0.0f));
		vertices.push_back(addVertex(p7, MathLib::Vec3f(-1.0f, 0.0f, 0.0f), 0.0f, 0.0f));

		vertices.push_back(addVertex(p1, MathLib::Vec3f(1.0f, 0.0f, 0.0f), 0.0f, 1.0f));
		vertices.push_back(addVertex(p5, MathLib::Vec3f(1.0f, 0.0f, 0.0f), 1.0f, 1.0f));
		vertices.push_back(addVertex(p6, MathLib::Vec3f(1.0f, 0.0f, 0.0f), 1.0f, 0.0f));
		vertices.push_back(addVertex(p2, MathLib::Vec3f(1.0f, 0.0f, 0.0f), 0.0f, 0.0f));

		vertices.push_back(addVertex(p3, MathLib::Vec3f(0.0f, 1.0f, 0.0f), 0.0f, 1.0f));
		vertices.push_back(addVertex(p2, MathLib::Vec3f(0.0f, 1.0f, 0.0f), 1.0f, 1.0f));
		vertices.push_back(addVertex(p6, MathLib::Vec3f(0.0f, 1.0f, 0.0f), 1.0f, 0.0f));
		vertices.push_back(addVertex(p7, MathLib::Vec3f(0.0f, 1.0f, 0.0f), 0.0f, 0.0f));

		vertices.push_back(addVertex(p4, MathLib::Vec3f(0.0f, -1.0f, 0.0f), 0.0f, 1.0f));
		vertices.push_back(addVertex(p5, MathLib::Vec3f(0.0f, -1.0f, 0.0f), 1.0f, 1.0f));
		vertices.push_back(addVertex(p1, MathLib::Vec3f(0.0f, -1.0f, 0.0f), 1.0f, 0.0f));
		vertices.push_back(addVertex(p0, MathLib::Vec3f(0.0f, -1.0f, 0.0f), 0.0f, 0.0f));

		indices.push_back(0); indices.push_back(1); indices.push_back(2);
		indices.push_back(0); indices.push_back(2); indices.push_back(3);
		indices.push_back(4); indices.push_back(5); indices.push_back(6);
		indices.push_back(4); indices.push_back(6); indices.push_back(7);
		indices.push_back(8); indices.push_back(9); indices.push_back(10);
		indices.push_back(8); indices.push_back(10); indices.push_back(11);
		indices.push_back(12); indices.push_back(13); indices.push_back(14);
		indices.push_back(12); indices.push_back(14); indices.push_back(15);
		indices.push_back(16); indices.push_back(17); indices.push_back(18);
		indices.push_back(16); indices.push_back(18); indices.push_back(19);
		indices.push_back(20); indices.push_back(21); indices.push_back(22);
		indices.push_back(20); indices.push_back(22); indices.push_back(23);

		MeshData* mesh = new MeshData(core, vertices, indices);
		meshes.emplace_back(mesh);
	}
};

class Sphere : public ShapeMesh
{
private:
	unsigned int _rings = 1;
	unsigned int _segments = 1;
	unsigned int _radius = 1; 
protected:

	float radius = 1.0f;

public:

	Sphere(Core* core, unsigned int rings, unsigned int segments,unsigned int radius, TextureManager* manager, bool flipNormals = false) : ShapeMesh(manager) {

		_rings = rings;
		_segments = segments;
		_radius = radius;
		flippedNormals = flipNormals;
		Init(core);

	}
	virtual void Init(Core* core)
	{
		for (int lat = 0; lat <= _rings; lat++) {
			float theta = lat * M_PI / _rings;
			float sinTheta = sinf(theta);
			float cosTheta = cosf(theta);
			for (int lon = 0; lon <= _segments; lon++) {
				float phi = lon * 2.0f * M_PI / _segments;
				float sinPhi = sinf(phi);
				float cosPhi = cosf(phi);
			MathLib::Vec3f position(radius * sinTheta * cosPhi, radius * cosTheta,
					radius * sinTheta * sinPhi);
				MathLib::Vec3f normal = position.normalize();
				float tu = 1.0f - (float)lon / _segments;
				float tv = 1.0f - (float)lat / _rings;
				vertices.push_back(addVertex(position, normal, tu, tv));
			}
		}

		for (int lat = 0; lat < _rings; lat++)
		{
			for (int lon = 0; lon < _segments; lon++)
			{
				int current = lat * (_segments + 1) + lon;
				int next = current + _segments + 1;
				indices.push_back(current);
				indices.push_back(next);
				indices.push_back(current + 1);
				indices.push_back(current + 1);
				indices.push_back(next);
				indices.push_back(next + 1);
			}
		}

		MeshData* mesh = new MeshData(core, vertices, indices);
		meshes.emplace_back(mesh);
	}
};

