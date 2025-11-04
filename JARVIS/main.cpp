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
#include "icoSphere.h"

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
	shader->setMat4("model", model);

	std::vector<float> vertices = sphere1->generateIcosphere(1.f, 3).vertices;
	updatedSphereList.resize(vertices.size());
	// if new value is bigger than change
	// if new value is smaller don't do anything
	// slowly go back to default
	for (int i = 0; i < (int)vertices.size() / 3; ++i) {
		glm::vec3 vector = glm::vec3(vertices[i * 3], vertices[i * 3 + 1], vertices[i * 3 + 2]);
		glm::vec3 updateSphereVector = glm::vec3(updatedSphereList[i * 3], updatedSphereList[i * 3 + 1], updatedSphereList[i * 3 + 2]);
		if (i / 3 < fftMagnitudes.size()) {
			glm::vec3 newVal = vector * (fftMagnitudes[i / 3] * 0.25f + 1.f);
			if (glm::length(newVal) > glm::length(updateSphereVector)) { // instantly update to new spot
				updatedSphereList[i * 3] = newVal.x;
				updatedSphereList[i * 3 + 1] = newVal.y;
				updatedSphereList[i * 3 + 2] = newVal.z;
			} else { // slowly move back to default size
				updatedSphereList[i * 3] = std::lerp(vertices[i * 3], updatedSphereList[i * 3], 1 - deltaTime * 2.f);
				updatedSphereList[i * 3 + 1] = std::lerp(vertices[i * 3 + 1], updatedSphereList[i * 3 + 1], 1 - deltaTime * 2.f);
				updatedSphereList[i * 3 + 2] = std::lerp(vertices[i * 3 + 2], updatedSphereList[i * 3 + 2], 1 - deltaTime * 2.f);
			}
		}
	}

	sphere2->draw(shader);
	sphere1->setVertices(updatedSphereList);
	sphere1->draw(shader);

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

	sphere1 = new IcoSphere(1.f, 3);
	sphere1->setColor(glm::vec3(0, 1, 1), glm::vec3(1, 1, 1));
	sphere2 = new IcoSphere(.33f, 2);
	sphere2->setColor(glm::vec3(1, 0, 0), glm::vec3(1, 0, 0));

	angle = 0.f;
	while (!glfwWindowShouldClose(window)) {
		Stream::streamLoop();
	}

	delete shader;
	glfwDestroyWindow(window);
	glfwTerminate();
	Stream::destroy();
}