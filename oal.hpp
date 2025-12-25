#pragma once

#include <AL/al.h>
#include <AL/alc.h>
#include <string>

class OpenALPlayer {
public:
    OpenALPlayer();
    ~OpenALPlayer();

    bool loadWAV(const std::string& filename);
    void play();
    void stop();
    void setVolume(float volume);  
    bool isPlaying() const;
    void pause();                  
    bool isPaused() const;

    static void checkError(const char* context = nullptr);

private:
    ALCdevice* device;
    ALCcontext* context;
    ALuint buffer;
    ALuint source;
    bool hasSound;
};