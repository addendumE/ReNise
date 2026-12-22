#include "CDController.h"

#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>
#include <fcntl.h>

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sstream>

CDController::CDController(const std::string& device)
    : device_(device)
{
}

CDController::~CDController()
{
}

bool CDController::isRunning() const
{
    return true;
}


// ------------------------------------------------------------
// Commands
// ------------------------------------------------------------

bool CDController::play()
{
    cdreader.play();
    state_.status = Status::Playing;
    return true;
}

bool CDController::pause()
{
    return true;
}

bool CDController::resume()
{

    return true;
}

bool CDController::stopPlayback()
{
    cdreader.stop();
    state_.status = Status::Stopped;
    return true;
}

bool CDController::next()
{
    cdreader.playNext();
    state_.status = Status::Playing;
    return true;
}

bool CDController::previous()
{
    
    return true;
}

bool CDController::playTrack(int track)
{
    cdreader.playTrack(track);
    state_.status = Status::Playing;
    return true;

}

bool CDController::eject()
{

    return true;
}

bool CDController::load()
{
    int i = cdreader.open();
    if (i == 0)
    {
        state_.status = Status::Stopped;
    }
    else if (i == 1)
    {
        state_.status = Status::NoReader;
    }
    else if (i == 2)
    {
        state_.status = Status::NoDisc;
    }
    return true;
}




bool CDController::poll()
{
    return true;
}
