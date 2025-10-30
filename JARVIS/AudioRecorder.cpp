#include "AudioRecorder.h"
#include <chrono>
#include <thread>
#include "dr_wav.h"

std::vector<float> g_samples;

// This is the callback that miniaudio will call when audio is captured
void AudioRecorder::data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount)
{
    if (pInput == nullptr) return;

    const float* inputF32 = static_cast<const float*>(pInput);
    g_samples.insert(g_samples.end(), inputF32, inputF32 + frameCount);
}

std::vector<float> AudioRecorder::start() {
    ma_device_config config = ma_device_config_init(ma_device_type_capture);
    config.capture.format = ma_format_f32;
    config.capture.channels = 1;
    config.sampleRate = 16000;
    config.dataCallback = data_callback;

    ma_device device;
    if (ma_device_init(NULL, &config, &device) != MA_SUCCESS) {
        printf("Failed to initialize audio device\n");
        return {};
    }

    printf("Recording...\n");
    ma_device_start(&device);

    // Record for 5 seconds
    std::this_thread::sleep_for(std::chrono::milliseconds(5000));

    ma_device_uninit(&device);

    printf("Recorded %zu samples\n", g_samples.size());

    return g_samples;
}