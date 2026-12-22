#pragma once

#include "lvgl.h"
#include "TextButton.h"
#include <string>
#include <vector>


namespace Gui {

class CDplayer
{
public:
    CDplayer(lv_obj_t *parent);
    ~CDplayer();

    enum class Status {
        NoDisc,
        Stopped,
        Playing,
        Paused,
        Error
    };

    struct Tracks {
        std::string title;
        int duration;
    };

    // Metodi pubblici per aggiornare l'interfaccia runtime
    void setTracks(const std::vector <Tracks> &tracks);
    void setTime(int currentSecs, int totalSecs = 0);
    void setError(const std::string &errorStr);
    void setStatus(Status sts);

    // Ritorna il container per iscriversi agli eventi dall'esterno
    lv_obj_t *getObj() const { return mainContainer; }

private:
    lv_obj_t *mainContainer;
    lv_obj_t *infoContainer;
    lv_obj_t *controlsContainer;
    
    lv_obj_t *trackList;
    lv_obj_t *timeLabel;

    TextButton *btnPrev;
    TextButton *btnPlay;
    TextButton *btnPause;
    TextButton *btnStop;
    TextButton *btnNext;
    static std::string formatSeconds(uint32_t seconds);
    std::vector <Tracks> tracks;

};

} // namespace Gui