#pragma once

#include <string>
#include <vector>

class Shader;
class GLFWwindow;

class Main {
public:
	Main();
	static void submitCommand(std::string parsedAudio);
	static void audioCallback(std::vector<float> pcmf32_new);

private:
	static inline Shader* shader;
	static inline int width, height;
	static inline GLFWwindow* window;
	static inline unsigned int VAO, VBO;
	static inline float time = 0;
	static inline const int numBins = 256;
	static inline std::vector<float> fft = std::vector<float>(numBins);
};