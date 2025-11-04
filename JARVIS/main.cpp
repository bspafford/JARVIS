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

// Converts time-domain PCM data to frequency magnitudes
std::vector<float> computeFFT(const std::vector<float>& pcm) {
	// Choose FFT size (power of 2, smaller = faster, larger = smoother)
	const size_t N = 1024;
	if (pcm.size() < N) return {};

	// Take the last N samples
	std::vector<std::complex<float>> data(N);
	for (size_t i = 0; i < N; ++i) {
		// Apply Hann window to reduce spectral leakage
		float window = 0.5f * (1 - std::cos(2 * PI * i / (N - 1)));
		data[i] = std::complex<float>(pcm[pcm.size() - N + i] * window, 0.0f);
	}

	// Run FFT
	fft(data);

	// Compute magnitudes (only first half is useful)
	std::vector<float> magnitudes(N / 2);
	for (size_t i = 0; i < N / 2; ++i)
		magnitudes[i] = std::abs(data[i]);

	// logistics curve for audio
	for (float& m : magnitudes) {
		m = 1 / (1 + pow((1 - m) / m, 2));
		m = clamp(m, 0, 1);
	}

	return magnitudes;
}

void Main::audioCallback(std::vector<float> pcmf32_new) {
	// calculate Fast Fourier Transform
	std::vector<float> fftMagnitudes = computeFFT(pcmf32_new);

	fft = std::vector<float>(numBins);
	for (int i = 0; i < numBins; ++i) {
		float y = (float)fftMagnitudes.size() / (float)numBins * (float)i;
		std::cout << "i: " << i << "\n";
		float mag = fftMagnitudes[round(y / 4.f)];
		fft[i] = mag * 20 - 10;
	}

	float radius = sin(time) * 5.f + 95.f;
	shader->setFloat("radius", radius);

	shader->setVec2("iResolution", glm::vec2(width, height));

	shader->setInt("numBins", numBins);

	glUniform1fv(glGetUniformLocation(shader->ID, "uFFT"), numBins, fft.data());

	glClearColor(0.0f, 0.0f, 0.0f, 0.0f); // fully transparent background
	glClear(GL_COLOR_BUFFER_BIT);

	glBindVertexArray(VAO);    // binds attribute setup + VBO
	glDrawArrays(GL_TRIANGLES, 0, 6);

	// draw your stuff (OpenGL)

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

	float vertices[] = {
		// positions         // colors (RGBA)
		// triangle 1
	   -1.f, -1.f, 0.0f,   1.0f, 0.0f, 0.0f, 1.0f, // bottom left
		1.f, -1.f, 0.0f,   0.0f, 1.0f, 0.0f, 1.0f, // bottom right
		1.f,  1.f, 0.0f,   0.0f, 0.0f, 1.0f, 1.0f, // top right

		// triangle 2
		1.f,  1.f, 0.0f,   0.0f, 0.0f, 1.0f, 1.0f, // top right
	   -1.f,  1.f, 0.0f,   1.0f, 1.0f, 0.0f, 1.0f, // top left
	   -1.f, -1.f, 0.0f,   1.0f, 0.0f, 0.0f, 1.0f  // bottom left
	};

	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);

	// Bind VAO first — it remembers attribute state
	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	// position attribute (location = 0)
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	// color attribute (location = 1)
	glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	// Unbind (optional)
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	auto lastTime = std::chrono::steady_clock::now();
	float time = 0;

	while (!glfwWindowShouldClose(window)) {
		auto currTime = std::chrono::steady_clock::now();
		float deltaTime = std::chrono::duration<float>(currTime - lastTime).count();
		time += deltaTime;
		lastTime = currTime;

		Stream::streamLoop();

		/*float radius = sin(time) * 5.f + 95.f;
		shader->setFloat("radius", radius);

		shader->setVec2("iResolution", glm::vec2(width, height));

		shader->setInt("numBins", numBins);

		glUniform1fv(glGetUniformLocation(shader->ID, "uFFT"), numBins, fft.data());

		glClearColor(0.0f, 0.0f, 0.0f, 0.0f); // fully transparent background
		glClear(GL_COLOR_BUFFER_BIT);

		glBindVertexArray(VAO);    // binds attribute setup + VBO
		glDrawArrays(GL_TRIANGLES, 0, 6);

		// draw your stuff (OpenGL)

		glfwSwapBuffers(window);
		glfwPollEvents();*/
	}

	delete shader;
	glfwDestroyWindow(window);
	glfwTerminate();
	Stream::destroy();
}