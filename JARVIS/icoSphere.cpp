#include "icoSphere.h"
#include "Shader.h"

IcoSphere::IcoSphere(float radius, int subdivisions) {
	sphere = generateIcosphere(radius, subdivisions);

	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	glBindVertexArray(VAO);

	// Vertices
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sphere.vertices.size() * sizeof(float), sphere.vertices.data(), GL_DYNAMIC_DRAW);

	// Indices
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sphere.indices.size() * sizeof(unsigned int), sphere.indices.data(), GL_STATIC_DRAW);

	// Vertex layout
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
}

void IcoSphere::draw(Shader* shader) {
	shader->Activate();
	glBindVertexArray(VAO);

	shader->setVec3("color1", color1);
	shader->setVec3("color2", color2);

	glDrawElements(GL_POINTS, sphere.indices.size(), GL_UNSIGNED_INT, 0);
}

std::vector<float> IcoSphere::getVertices() {
	return sphere.vertices;
}

void IcoSphere::setVertices(std::vector<float> newVertices) {
	sphere.vertices = newVertices;

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	void* ptr = glMapBuffer(GL_ARRAY_BUFFER, GL_WRITE_ONLY);
	if (ptr) {
		memcpy(ptr, sphere.vertices.data(), sphere.vertices.size() * sizeof(float));
		glUnmapBuffer(GL_ARRAY_BUFFER);
	}
}

// helper: normalize a vector
void IcoSphere::normalize(std::vector<float>& verts, unsigned int i) {
	float x = verts[i];
	float y = verts[i + 1];
	float z = verts[i + 2];
	float len = std::sqrt(x * x + y * y + z * z);
	verts[i] /= len;
	verts[i + 1] /= len;
	verts[i + 2] /= len;
}

Sphere IcoSphere::generateIcosphere(float radius, int subdivisions) {
	Sphere sphere;

	const float t = (1.0f + std::sqrt(5.0f)) / 2.0f;

	std::vector<float>& verts = sphere.vertices;
	std::vector<unsigned int>& indices = sphere.indices;

	// 12 initial vertices of an icosahedron
	verts = {
		-1,  t,  0,   1,  t,  0,  -1, -t,  0,   1, -t,  0,
		 0, -1,  t,   0,  1,  t,   0, -1, -t,   0,  1, -t,
		 t,  0, -1,   t,  0,  1,  -t,  0, -1,  -t,  0,  1
	};

	// normalize to unit sphere
	for (size_t i = 0; i < verts.size(); i += 3)
		normalize(verts, i);

	// 20 triangular faces of an icosahedron
	indices = {
		0,11,5,  0,5,1,  0,1,7,  0,7,10,  0,10,11,
		1,5,9,  5,11,4, 11,10,2, 10,7,6,  7,1,8,
		3,9,4,  3,4,2,  3,2,6,  3,6,8,  3,8,9,
		4,9,5,  2,4,11, 6,2,10, 8,6,7,  9,8,1
	};

	// ---- Subdivide ----
	for (int s = 0; s < subdivisions; ++s) {
		std::unordered_map<EdgeKey, unsigned int, EdgeHash> midpointCache;
		std::vector<unsigned int> newIndices;

		auto midpoint = [&](unsigned int v1, unsigned int v2) -> unsigned int {
			EdgeKey key{ v1, v2 };
			if (midpointCache.count(key)) return midpointCache[key];

			unsigned int i1 = v1 * 3;
			unsigned int i2 = v2 * 3;
			float x = (verts[i1] + verts[i2]) * 0.5f;
			float y = (verts[i1 + 1] + verts[i2 + 1]) * 0.5f;
			float z = (verts[i1 + 2] + verts[i2 + 2]) * 0.5f;

			verts.push_back(x);
			verts.push_back(y);
			verts.push_back(z);
			unsigned int i = (verts.size() / 3) - 1;
			normalize(verts, i * 3);
			midpointCache[key] = i;
			return i;
			};

		for (size_t i = 0; i < indices.size(); i += 3) {
			unsigned int v1 = indices[i];
			unsigned int v2 = indices[i + 1];
			unsigned int v3 = indices[i + 2];

			unsigned int a = midpoint(v1, v2);
			unsigned int b = midpoint(v2, v3);
			unsigned int c = midpoint(v3, v1);

			newIndices.insert(newIndices.end(), {
				v1, a, c,
				v2, b, a,
				v3, c, b,
				a, b, c
				});
		}

		indices.swap(newIndices);
	}

	// scale to desired radius
	for (size_t i = 0; i < verts.size(); i += 3) {
		verts[i] *= radius;
		verts[i + 1] *= radius;
		verts[i + 2] *= radius;
	}

	return sphere;
}

void IcoSphere::setColor(glm::vec3 color1, glm::vec3 color2) {
	this->color1 = color1;
	this->color2 = color2;
}