#include "main.h"
#include "AudioParser.h"
#include "detectWakeWord.h"
#include "functions.h"
#include "AudioRecorder.h"
#include "TTS.h"
#include "LLM.h"
#include "functionParser.h"
#include "stream.h"

#define GLFW_EXPOSE_NATIVE_WIN32
#include <windows.h>
#include <iostream>
#include <complex>
#include <cmath>
#include <algorithm>
#include <glm/gtc/matrix_transform.hpp>
#include "Shader.h"

#define PI 3.14159265358979323846f

int main(int argc, char* argv[]) {
	Main* _main = new Main();
	delete _main;
	return 0;
}

void Main::submitCommand(std::string parsedAudio) {
	std::string command = detectWakeWordCommand(parsedAudio);
	if (command.empty())
		return; // was no wake word

	std::string output = "";

	std::string unparsedFunction = LLM::generateCommand(command);
	ParsedCommand cmd = FunctionParser::parse(unparsedFunction);
	if (functions::registry.count(cmd.functionName))
		output = functions::registry[cmd.functionName].function(cmd);
	else {
		output = "I am unable to do that yet sir";
	}

	TTS::textToSpeech(output);
	std::cout << "Jarvis: " << output << "\n";
}


// In-place recursive FFT
void fft(std::vector<std::complex<float>>& a) {
	const size_t N = a.size();
	if (N <= 1) return;

	// Split even/odd
	std::vector<std::complex<float>> even(N / 2), odd(N / 2);
	for (size_t i = 0; i < N / 2; ++i) {
		even[i] = a[i * 2];
		odd[i] = a[i * 2 + 1];
	}

	fft(even);
	fft(odd);

	// Combine
	for (size_t k = 0; k < N / 2; ++k) {
		std::complex<float> t = std::polar(1.0f, -2.0f * PI * k / N) * odd[k];
		a[k] = even[k] + t;
		a[k + N / 2] = even[k] - t;
	}
}

float clamp(float val, float min, float max) {
	if (val < min) return min;
	else if (val > max) return max;
	return val;
}

size_t nextPowerOfTwo(size_t n) {
	size_t p = 1;
	while (p < n) p <<= 1;
	return p;
}

std::vector<float> computeFFT(const std::vector<float>& pcm) {
	if (pcm.empty()) return {};

	size_t N = nextPowerOfTwo(pcm.size()); // next power of two (e.g., 220 -> 256)

	std::vector<std::complex<float>> data(N, 0.0f);

	for (size_t i = 0; i < pcm.size(); ++i) {
		// Hann window
		float window = 0.5f * (1 - std::cos(2 * PI * i / (pcm.size() - 1)));
		data[i] = std::complex<float>(pcm[i] * window, 0.0f);
	}

	fft(data);

	std::vector<float> magnitudes(N / 2);
	for (size_t i = 0; i < N / 2; ++i)
		magnitudes[i] = std::abs(data[i]);

	// Optional logistics curve
	for (float& m : magnitudes) {
		m = 1 / (1 + pow((1 - m) / m, 2));
		m = clamp(m, 0, 1);
	}

	return magnitudes;
}

struct IcoSphere {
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

// helper: normalize a vector
static inline void normalize(std::vector<float>& verts, unsigned int i) {
	float x = verts[i];
	float y = verts[i + 1];
	float z = verts[i + 2];
	float len = std::sqrt(x * x + y * y + z * z);
	verts[i] /= len;
	verts[i + 1] /= len;
	verts[i + 2] /= len;
}

IcoSphere generateIcosphere(float radius, int subdivisions) {
	IcoSphere sphere;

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

void Main::audioCallback(std::vector<float> pcmf32_new) {
	auto currTime = std::chrono::steady_clock::now();
	deltaTime = std::chrono::duration<float>(currTime - lastTime).count();
	time += deltaTime;
	lastTime = currTime;
	
	// calculate Fast Fourier Transform
	std::vector<float> fftMagnitudes = computeFFT(pcmf32_new);

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.5f);  // camera position in world space
	glm::vec3 cameraTarget = glm::vec3(0.0f, 0.0f, 0.0f);  // point the camera looks at
	glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);  // up direction
	glm::mat4 view = glm::lookAt(cameraPos, cameraTarget, up);

	angle += 0.25f * deltaTime; // rotation speed
	glm::mat4 model = glm::rotate(glm::mat4(1.0f), angle, glm::vec3(0, 1, 0));
	glm::mat4 proj = glm::perspective(glm::radians(45.0f), (float)width / (float)height, 0.1f, 100.0f);
	glm::mat4 mvp = proj * view * model;

	shader->setMat4("MVP", mvp);

	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);

	IcoSphere sphere = generateIcosphere(1.f, 3);
	updatedSphereList.resize(sphere.vertices.size());
	// if new value is bigger than change
	// if new value is smaller don't do anything
	// slowly go back to default
	for (int i = 0; i < (int)sphere.vertices.size() / 3; ++i) {
		glm::vec3 vector = glm::vec3(sphere.vertices[i * 3], sphere.vertices[i * 3 + 1], sphere.vertices[i * 3 + 2]);
		glm::vec3 updateSphereVector = glm::vec3(updatedSphereList[i * 3], updatedSphereList[i * 3 + 1], updatedSphereList[i * 3 + 2]);
		if (i / 3 < fftMagnitudes.size()) {
			glm::vec3 newVal = vector * (fftMagnitudes[i / 3] * 0.25f + 1.f);
			if (glm::length(newVal) > glm::length(updateSphereVector)) { // instantly update to new spot
				updatedSphereList[i * 3] = newVal.x;
				updatedSphereList[i * 3 + 1] = newVal.y;
				updatedSphereList[i * 3 + 2] = newVal.z;
			} else { // slowly move back to default size
				updatedSphereList[i * 3] = std::lerp(sphere.vertices[i * 3], updatedSphereList[i * 3], 1 - deltaTime * 2.f);
				updatedSphereList[i * 3 + 1] = std::lerp(sphere.vertices[i * 3 + 1], updatedSphereList[i * 3 + 1], 1 - deltaTime * 2.f);
				updatedSphereList[i * 3 + 2] = std::lerp(sphere.vertices[i * 3 + 2], updatedSphereList[i * 3 + 2], 1 - deltaTime * 2.f);
			}
		} else {
			//std::cout << "size too big: " << i << " / 3 = " << i / 3 << ", size: " << fftMagnitudes.size() << std::endl;
		}
	}

	void* ptr = glMapBuffer(GL_ARRAY_BUFFER, GL_WRITE_ONLY);
	if (ptr) {
		memcpy(ptr, updatedSphereList.data(), updatedSphereList.size() * sizeof(float));
		glUnmapBuffer(GL_ARRAY_BUFFER);
	} else {
		std::cout << "ptr is NULL\n";
	}
	glDrawElements(GL_POINTS, sphere.indices.size(), GL_UNSIGNED_INT, 0);

	GLenum err = glGetError();
	if (err != GL_NO_ERROR) {
		std::cout << "glMapBuffer failed: 0x" << std::hex << err << "\n";
	}

	glfwSwapBuffers(window);
	glfwPollEvents();
}

Main::Main() {
	functions::functions(); // initialize registry map
	LLM::init();
	Stream::init();

	glfwInit();
	glfwWindowHint(GLFW_FLOATING, GLFW_TRUE);     // always on top
	glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);   // no borders
	glfwWindowHint(GLFW_TRANSPARENT_FRAMEBUFFER, GLFW_TRUE); // enable alpha channel

	window = glfwCreateWindow(300, 300, "Transparent Click-Through", nullptr, nullptr);
	glfwMakeContextCurrent(window);

	//Load GLAD so it configures OpenGL
	if (!gladLoadGL(glfwGetProcAddress)) {
		return;
	}

	// Get HWND handle
	HWND hwnd = glfwGetWin32Window(window);

	// Add layered + transparent flags
	LONG exStyle = GetWindowLong(hwnd, GWL_EXSTYLE);
	SetWindowLong(hwnd, GWL_EXSTYLE, exStyle | WS_EX_LAYERED | WS_EX_TRANSPARENT);

	// Make sure it stays visible
	SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);

	// Move to top-right corner
	RECT r;
	GetWindowRect(hwnd, &r);
	width = r.right - r.left;
	height = r.bottom - r.top;
	int screenW = GetSystemMetrics(SM_CXSCREEN);
	SetWindowPos(hwnd, HWND_TOPMOST, screenW - width, 0, width, height, SWP_SHOWWINDOW);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	// shaders
	shader = new Shader("shader.vert", "shader.frag");
	shader->Activate();
	shader->setVec2("frameSize", glm::vec2(width, height));

	lastTime = std::chrono::steady_clock::now();
	time = 0;

	IcoSphere sphere = generateIcosphere(1.f, 3);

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

	angle = 0.f;
	while (!glfwWindowShouldClose(window)) {
		Stream::streamLoop();
	}

	delete shader;
	glfwDestroyWindow(window);
	glfwTerminate();
	Stream::destroy();
}