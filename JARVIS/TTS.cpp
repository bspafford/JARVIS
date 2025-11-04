#include "TTS.h"

#include <iostream>
#include <cstdlib>
#include <fstream>
#include <filesystem>
#include <chrono>
#include <thread>
#include "dr_wav.h"

#include "main.h"

void TTS::textToSpeech(std::string text) {
	std::string path = "C:\\CPPLibraries\\piper\\temp_out.wav";

    //std::string jarvisPath = "C:\\CPPLibraries\\piper\\jarvis-high.onnx";
    std::string jarvisPath = "C:\\CPPLibraries\\piper\\jgkawell\\jarvis-high.onnx";


	std::string cmd =
		"cmd.exe /C echo \"" + text + "\" | "
		"\"C:\\CPPLibraries\\piper\\piper.exe\" "
		"-m \"" + jarvisPath + "\" "
		"-f \"" + path + "\"";

	std::cout << "\n\n" << cmd << "\n\n";

	// Run it (returns implementation-defined value; on Windows nonzero typically means failure)
	int rc = std::system(cmd.c_str());
	std::cout << "system() returned: " << rc << "\n";

	if (std::filesystem::exists("temp_out.wav")) {
		std::cout << "Output written to temp_out.wav\n";
	} else {
		std::cerr << "No output file found.\n";
	}

	playAudioFile(path);
}

void TTS::data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount) {   
    std::lock_guard<std::mutex> lock(taskMutex);
    ma_decoder* pDecoder = (ma_decoder*)pDevice->pUserData;
    if (pDecoder == NULL) {
        return;
    }

    float g_volume = 0.15f;

    ma_uint64 framesRead;
    ma_decoder_read_pcm_frames(pDecoder, pOutput, frameCount, &framesRead);

    //std::cout << "framesRead: " << framesRead << ", frameCount: " << frameCount << "\n";
    if (framesRead < frameCount) {
        finishedPlayingTTS = true;
    }

    // Apply volume scaling (assuming float32 output)
    ma_uint32 totalSamples = framesRead * pDecoder->outputChannels;
    int16_t* samples = (int16_t*)pOutput;
    std::vector<float> samplesVector(totalSamples);
    for (ma_uint32 i = 0; i < totalSamples; ++i) {
        samples[i] = (int16_t)(samples[i] * g_volume);
        samplesVector[i] = (float)samples[i];
    }

    mainThreadTasks.push([samplesVector]() {
        Main::audioCallback(samplesVector);
    });

    (void)pInput;
}

void TTS::processMainThreadTasks() {
    std::lock_guard<std::mutex> lock(taskMutex);
    while (!mainThreadTasks.empty()) {
        auto task = mainThreadTasks.front();
        mainThreadTasks.pop();
        task(); // execute on main thread
    }
}

void TTS::playAudioFile(std::string path) {
    finishedPlayingTTS = false;

    ma_result result;
    ma_decoder decoder;
    ma_device_config deviceConfig;
    ma_device device;

    result = ma_decoder_init_file(path.c_str(), NULL, &decoder);
    if (result != MA_SUCCESS) {
        printf("Could not load file: %s\n", path);
        return;
    }

    deviceConfig = ma_device_config_init(ma_device_type_playback);
    deviceConfig.playback.format = decoder.outputFormat;
    deviceConfig.playback.channels = decoder.outputChannels;
    deviceConfig.sampleRate = decoder.outputSampleRate;
    deviceConfig.dataCallback = data_callback;
    deviceConfig.pUserData = &decoder;

    if (ma_device_init(NULL, &deviceConfig, &device) != MA_SUCCESS) {
        printf("Failed to open playback device.\n");
        ma_decoder_uninit(&decoder);
        return;
    }

    if (ma_device_start(&device) != MA_SUCCESS) {
        printf("Failed to start playback device.\n");
        ma_device_uninit(&device);
        ma_decoder_uninit(&decoder);
        return;
    }

    // wait until audio finishes
    while (!finishedPlayingTTS) {
        processMainThreadTasks();
        //std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    ma_device_uninit(&device);
    ma_decoder_uninit(&decoder);
}

