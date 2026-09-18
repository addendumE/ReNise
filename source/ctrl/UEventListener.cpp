#include "UEventListener.h"

#include <sys/socket.h>
#include <sys/ioctl.h>

#include <linux/netlink.h>
#include <linux/cdrom.h>

#include <unistd.h>
#include <fcntl.h>
#include <cerrno>
#include <cstring>

#include <cstdio>
#include <utility>
#include <iostream>

UEventListener::UEventListener():
    m_fd(-1)
{
}


UEventListener::~UEventListener()
{
    stop();
}


// ============================================================
// start
// ============================================================

bool UEventListener::start()
{
    if (m_running)
        return false;

    /*
     * NETLINK_KOBJECT_UEVENT
     *
     * Il kernel invia qui gli eventi hotplug/uevent.
     */
    m_fd = socket(AF_NETLINK,
                  SOCK_DGRAM,
                  NETLINK_KOBJECT_UEVENT);

    if (m_fd < 0)
    {
        perror("UEventListener: socket");
        return false;
    }

    /*
     * Buffer di ricezione abbastanza grande.
     */
    int bufferSize = 64 * 1024;

    setsockopt(m_fd,
               SOL_SOCKET,
               SO_RCVBUF,
               &bufferSize,
               sizeof(bufferSize));

    sockaddr_nl addr{};

    addr.nl_family = AF_NETLINK;

    /*{-1}
     * 0 permette al kernel di assegnare automaticamente
     * il port ID.
     */
    addr.nl_pid = 0;

    /*
     * Gruppo broadcast degli uevent.
     */
    addr.nl_groups = 1;

    if (bind(m_fd,
             reinterpret_cast<sockaddr*>(&addr),
             sizeof(addr)) < 0)
    {
        perror("UEventListener: bind");

        close(m_fd);
        m_fd = -1;

        return false;
    }

    m_running = true;

    m_thread = std::thread(&UEventListener::run, this);

    return true;
}


// ============================================================
// stop
// ============================================================

void UEventListener::stop()
{
    if (!m_running)
        return;

    m_running = false;

    /*
     * Non facciamo affidamento solo su shutdown():
     * AF_NETLINK può non sbloccare recv() in tutte le situazioni.
     *
     * Rendiamo quindi il socket non bloccante e usiamo
     * anche un timeout nel thread.
     */
    if (m_fd >= 0)
    {
        timeval tv{};

        tv.tv_sec = 0;
        tv.tv_usec = 200000;     // 200 ms

        setsockopt(m_fd,
                   SOL_SOCKET,
                   SO_RCVTIMEO,
                   &tv,
                   sizeof(tv));
    }

    if (m_thread.joinable())
        m_thread.join();

    if (m_fd >= 0)
    {
        close(m_fd);
        m_fd = -1;
    }

}


// ============================================================
// parseUEvent
// ============================================================

bool UEventListener::parseUEvent(
    const char* buffer,
    size_t len,
    std::string& action,
    std::string& subsystem,
    std::string& devname,
    std::string& devtype,
    std::string& devpath)
{
    size_t pos = 0;

    while (pos < len)
    {
        const char* entry = buffer + pos;

        size_t remaining = len - pos;

        size_t entryLen = strnlen(entry, remaining);

        if (entryLen == 0)
        {
            ++pos;
            continue;
        }

        std::string item(entry, entryLen);

        /*
         * Il primo campo può essere:
         *
         * add@/devices/...
         * remove@/devices/...
         * change@/devices/...
         */
        if (action.empty() &&
            item.find('=') == std::string::npos)
        {
            size_t at = item.find('@');

            if (at != std::string::npos)
            {
                action = item.substr(0, at);

                devpath = item.substr(at + 1);
            }
        }
        else
        {
            size_t equal = item.find('=');

            if (equal != std::string::npos)
            {
                std::string key =
                    item.substr(0, equal);

                std::string value =
                    item.substr(equal + 1);

                if (key == "ACTION")
                    action = value;

                else if (key == "SUBSYSTEM")
                    subsystem = value;

                else if (key == "DEVNAME")
                    devname = value;

                else if (key == "DEVTYPE")
                    devtype = value;

                else if (key == "DEVPATH")
                    devpath = value;
            }
        }

        pos += entryLen + 1;
    }

    if (action.empty())
        return false;
std::cout << action << " " << subsystem << " "<<devname << std::endl;
    return true;
}




// ============================================================
// run
// ============================================================

void UEventListener::run()
{
    constexpr size_t BUFFER_SIZE = 64 * 1024;

    char buffer[BUFFER_SIZE];

    while (m_running)
    {
        ssize_t len = recv(m_fd,
                           buffer,
                           sizeof(buffer),
                           0);

        if (len < 0)
        {
            if (errno == EINTR)
                continue;

            /*
             * Timeout del socket.
             */
            if (errno == EAGAIN ||
                errno == EWOULDBLOCK)
            {
                continue;
            }

            if (!m_running)
                break;

            perror("UEventListener: recv");

            continue;
        }

        if (len == 0)
            continue;


        std::string action;
        std::string subsystem;
        std::string devname;
        std::string devtype;
        std::string devpath;


        if (!parseUEvent(buffer,
                         static_cast<size_t>(len),
                         action,
                         subsystem,
                         devname,
                         devtype,
                         devpath))
        {
            continue;
        }

        if (devname.empty())
            continue;


        handleEvent(action,
                        subsystem,
                        devname,
                        devtype,
                        devpath);
    }
}