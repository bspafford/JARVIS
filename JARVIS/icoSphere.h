#pragma once

#include <vector>
#include <cmath>
#include <unordered_map>
#include <glad/glad.h>
#include <glm/glm.hpp>

class Shader;

struct Sphere {
	std::vector<float> vertices;        // x, y, z
	std::vector<unsigned int> indices;  // triangle indices
};

// helper: hash pair of ints for unordered_map
struct EdgeKey {
	unsigned int v1, v2;
	bool operator==(const EdgeKey& other) const {
		return (v1 == other.v1 && v2 == other.v2) || (v1 == other.v2 && v2 == other.v1);
	}
};

struct EdgeHash {
	std::size_t operator()(const EdgeKey& e) const noexcept {
		return std::hash<unsigned int>()(e.v1) ^ std::hash<unsigned int>()(e.v2 << 1);
	}
};

class IcoSphere {
public:
	IcoSphere(float radius, int subdivisions);

	void draw(Shader* shader);

	std::vector<float> getVertices();
	void setVertices(std::vector<float> newVertices);
	Sphere generateIcosphere(float radius, int subdivisions);

	void setColor(glm::vec3 color1, glm::vec3 color2);

private:
	void normalize(std::vector<float>& verts, unsigned int i);

	Sphere sphere;
	GLuint VAO, VBO, EBO;
	glm::vec3 color1 = glm::vec3(1);
	glm::vec3 color2 = glm::vec3(1);
};