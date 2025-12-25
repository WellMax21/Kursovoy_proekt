#include "oal.hpp"
#include "AudioFile.h"  
#include <iostream>
#include <memory>

static ALenum getALFormat(int channels, int bitsPerSample) { 
        if (channels == 1)
            return (bitsPerSample == 8) ? AL_FORMAT_MONO8 : AL_FORMAT_MONO16;
        if (channels == 2)
            return (bitsPerSample == 8) ? AL_FORMAT_STEREO8 : AL_FORMAT_STEREO16;
        return 0;
}


void OpenALPlayer::checkError(const char* context) {
    ALenum err = alGetError();
    if (err != AL_NO_ERROR) {
        std::cerr << "OpenAL ошибка";
        if (context) std::cerr << " (" << context << ")";
        std::cerr << ": " << err << "\n";
    }
}

OpenALPlayer::OpenALPlayer()
    : device(nullptr), context(nullptr), buffer(0), source(0), hasSound(false)
{
    device = alcOpenDevice(nullptr);
    if (!device) {
        std::cerr << "Не удалось открыть аудиоустройство.\n";
        return;
    }

    context = alcCreateContext(device, nullptr);
    if (!context || alcMakeContextCurrent(context) == ALC_FALSE) {
        std::cerr << "Не удалось создать контекст OpenAL.\n";
        if (context) alcDestroyContext(context);
        context = nullptr;
        if (device) alcCloseDevice(device);
        device = nullptr;
        return;
    }

    alGenSources(1, &source);
    checkError("alGenSources");
    alGenBuffers(1, &buffer);
    checkError("alGenBuffers");

    alListenerf(AL_GAIN, 1.0f);
    checkError("alListenerf(AL_GAIN)");

    alDistanceModel(AL_NONE);
    alSourcei(source, AL_SOURCE_RELATIVE, AL_TRUE);
    alSource3f(source, AL_POSITION, 0.0f, 0.0f, 0.0f);
    alListener3f(AL_POSITION, 0.0f, 0.0f, 0.0f);
    checkError("alModels");
}

OpenALPlayer::~OpenALPlayer() {
    stop();
    if (source) alDeleteSources(1, &source);
    if (buffer) alDeleteBuffers(1, &buffer);
    checkError("cleanup");

    alcMakeContextCurrent(nullptr);
    if (context) alcDestroyContext(context);
    if (device) alcCloseDevice(device);
}

bool OpenALPlayer::loadWAV(const std::string& filename) {
    alSourcei(source, AL_BUFFER, 0);  
    checkError("detach buffer");

    AudioFile<float> audioFile;
    if (!audioFile.load(filename)) {
        std::cerr << "Не удалось загрузить WAV файл: " << filename << "\n";
        return false;
    }

    int channels = audioFile.getNumChannels();
    int sampleRate = audioFile.getSampleRate();
    int numSamples = audioFile.getNumSamplesPerChannel();

    ALenum format = getALFormat(channels, 16); 
    if (format == 0) {
        std::cerr << "Неподдерживаемое количество каналов: " << channels << "\n";
        return false;
    }

    std::vector<short> int16Samples(numSamples * channels);
    for (int i = 0; i < numSamples; ++i) {
        for (int c = 0; c < channels; ++c) {
            float sample = audioFile.samples[c][i];
            if (sample < -1.0f) sample = -1.0f;
            if (sample > 1.0f) sample = 1.0f;
            int16Samples[i * channels + c] = static_cast<short>(sample * 32767.0f);
        }
    }

    alBufferData(buffer, format, int16Samples.data(), int16Samples.size() * sizeof(short), sampleRate);
    checkError("alBufferData");

    alSourcei(source, AL_BUFFER, buffer);
    checkError("alSourcei(AL_BUFFER)");

    hasSound = true;
    return alGetError() == AL_NO_ERROR;
}

void OpenALPlayer::play() {
    if (hasSound) {
        alSourcePlay(source);
        checkError("alSourcePlay");
    }
}

void OpenALPlayer::stop() {
    alSourceStop(source);
    checkError("alSourceStop");
}

void OpenALPlayer::setVolume(float volume) {
    if (volume < 0.0f) volume = 0.0f;
    alListenerf(AL_GAIN, volume);
    checkError("alListenerf(AL_GAIN)");
}

bool OpenALPlayer::isPlaying() const {
    if (!hasSound) return false;
    ALint state;
    alGetSourcei(source, AL_SOURCE_STATE, &state);
    return state == AL_PLAYING;
}

void OpenALPlayer::pause() {
    if (!hasSound) return;

    ALint state;
    alGetSourcei(source, AL_SOURCE_STATE, &state);

    if (state == AL_PLAYING) {
        alSourcePause(source);
        checkError("alSourcePause");
    } else if (state == AL_PAUSED) {
        alSourcePlay(source);
        checkError("alSourcePlay (resume)");
    }
}

bool OpenALPlayer::isPaused() const {
    if (!hasSound) return false;
    ALint state;
    alGetSourcei(source, AL_SOURCE_STATE, &state);
    return state == AL_PAUSED;
}