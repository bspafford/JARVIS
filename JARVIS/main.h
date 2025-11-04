#pragma once

#include <string>
#include <vector>
#include <chrono>

class Shader;
class GLFWwindow;
class IcoSphere;

class Main {
public:
	Main();
	static void submitCommand(std::string parsedAudio);
	static void audioCallback(std::vector<float> pcmf32_new);

private:
	static inline Shader* shader;
	static inline int width, height;
	static inline GLFWwindow* window;
	static inline float time = 0;
	static inline float angle = 0;
	static inline float deltaTime = 0;
	static inline std::chrono::steady_clock::time_point lastTime;
	static inline const int numBins = 256;
	static inline std::vector<float> fft = std::vector<float>(numBins);
	static inline std::vector<float> updatedSphereList;

	static inline IcoSphere* sphere1;
	static inline IcoSphere* sphere2;
};