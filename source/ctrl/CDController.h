#pragma once

#include <string>
#include <sys/types.h>
#include "CDreader.h"
class CDController
{
public:
    enum class Status {
        NoReader,
        NoDisc,
        Stopped,
        Playing,
        Paused,
        Error
    };

    struct State {
        Status status = Status::NoReader;
        bool deviceOpened = false;
        std::string errorMessage;
        int track = 1;
        int totalTracks = 0;
        int absoluteSeconds = 0;
        int relativeSeconds = 0;
        int totalSeconds = 0;
    };

    explicit CDController(const std::string& device = "/dev/sr0");
    ~CDController();

    bool isRunning() const;

    bool play();
    bool pause();
    bool resume();
    bool stopPlayback();
    bool next();
    bool previous();
    bool playTrack(int track);
    bool eject();
    bool load();

    // Non bloccante. Restituisce true se lo stato è cambiato.
    bool poll();

    const State& state() const { return state_; }
    bool isDeviceOpened() const { return state_.deviceOpened; }
    const std::string& errorMessage() const { return state_.errorMessage; }
    const std::string& device() const { return device_; }
    void setDevice(const std::string& device) { device_ = device; }

private:
    std::string device_;
    State state_;
    CDreader cdreader;
};