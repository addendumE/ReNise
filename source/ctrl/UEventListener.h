#pragma once
#include <string>
#include <thread>
#include <atomic>
#include <cstdint>
#include <climits>
class UEventListener
{
public:

    struct Event
    {
       std::string devname;
       std::string device;
       std::string devpath;
    };

    UEventListener();
    ~UEventListener();

    bool start();
    void stop();
    virtual void handleEvent(const std::string& action,
                          const std::string& subsystem,
                          const std::string& devname,
                          const std::string& devtype,
                          const std::string& devpath) = 0;

private:
    bool parseUEvent(
        const char* buffer,
        size_t len,
        std::string& action,
        std::string& subsystem,
        std::string& devname,
        std::string& devtype,
        std::string& devpath)
    ;

    void run();
    int m_fd;
    std::thread m_thread;
    std::atomic<bool> m_running{false};
};

