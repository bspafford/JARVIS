#pragma once

#include <filesystem>
#include <iostream>
#include <vector>

#define DR_WAV_IMPLEMENTATION
#include "dr_wav.h"
#define MINIMP3_IMPLEMENTATION
#define MINIMP3_EX_IMPLEMENTATION
#include "minimp3.h"
#include "minimp3_ex.h"

/*
Note that the whisper-cli example currently runs only with 16-bit WAV files, so make sure to convert your input before running the tool. For example, you can use ffmpeg like this:
*/

// Load MP3 as mono float samples
std::vector<float> load_mp3(const char* filename) {
    mp3dec_ex_t dec;

    // Open file with default settings
    if (mp3dec_ex_open(&dec, filename, MP3D_SEEK_TO_SAMPLE) != 0) {
        throw std::runtime_error("Failed to open MP3 file");
    }

    // Allocate buffer for all decoded samples
    std::vector<mp3d_sample_t> buffer(dec.samples * dec.info.channels);
    int samples_read = mp3dec_ex_read(&dec, buffer.data(), dec.samples);

    if (samples_read <= 0) {
        mp3dec_ex_close(&dec);
        throw std::runtime_error("Failed to read MP3 samples");
    }

    // Convert to mono float
    std::vector<float> mono(samples_read);
    if (dec.info.channels == 1) {
        for (int i = 0; i < samples_read; i++) {
            mono[i] = buffer[i] / 32768.0f; // int16 -> float
        }
    } else {
        for (int i = 0; i < samples_read; i++) {
            float sum = 0;
            for (int c = 0; c < dec.info.channels; c++) {
                sum += buffer[i * dec.info.channels + c] / 32768.0f;
            }
            mono[i] = sum / dec.info.channels;
        }
    }

    mp3dec_ex_close(&dec);
    return mono;
}

// Load MP3 as mono float samples
std::vector<float> load_wav(const char* path) {
    drwav wav;
    if (!drwav_init_file(&wav, path, NULL)) {
        throw std::runtime_error("Failed to open WAV file");
    }

    std::vector<float> samples(wav.totalPCMFrameCount * wav.channels);
    drwav_read_pcm_frames_f32(&wav, wav.totalPCMFrameCount, samples.data());
    drwav_uninit(&wav);

    // Convert to mono if needed
    if (wav.channels > 1) {
        std::vector<float> mono(wav.totalPCMFrameCount);
        for (size_t i = 0; i < wav.totalPCMFrameCount; ++i) {
            float sum = 0;
            for (uint32_t c = 0; c < wav.channels; ++c)
                sum += samples[i * wav.channels + c];
            mono[i] = sum / wav.channels;
        }
        return mono;
    }

    return samples;
}

std::vector<float> loadAudio(std::filesystem::path path) {
    std::string ext = path.extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

    if (ext == ".wav")
        return load_wav(path.string().c_str());
    else if (ext == ".mp3")
        return load_mp3(path.string().c_str());
}