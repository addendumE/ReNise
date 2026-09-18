#include "CDplayer.h"
#include "CustomEvents.h"
#include <iomanip>
#include <sstream>
#include <string>
namespace Gui {

CDplayer::CDplayer(lv_obj_t *parent) :
    mainContainer(nullptr),
    infoContainer(nullptr),
    controlsContainer(nullptr),
    trackList(nullptr),
    timeLabel(nullptr),
    btnPrev(nullptr),
    btnPlay(nullptr),
    btnPause(nullptr),
    btnStop(nullptr),
    btnNext(nullptr)
{
    // Contenitore principale
    mainContainer = lv_obj_create(parent);
    lv_obj_set_align(mainContainer,LV_ALIGN_CENTER);
    lv_obj_set_layout(mainContainer, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(mainContainer, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(mainContainer, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_size(mainContainer, LV_PCT(100), LV_PCT(100));

    // Contenitore delle etichette (Informazioni Traccia e Tempo)
    infoContainer = lv_obj_create(mainContainer);
    lv_obj_set_size(infoContainer, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_set_layout(infoContainer, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(infoContainer, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(infoContainer, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

   // trackLabel = lv_label_create(infoContainer);
    //lv_label_set_text(trackLabel, ""); // Default
trackList = lv_obj_create(mainContainer);
lv_obj_set_layout(trackList, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(trackList, LV_FLEX_FLOW_COLUMN);
    timeLabel = lv_label_create(infoContainer);
    lv_label_set_text(timeLabel, ""); // Default

    // Contenitore dei controlli (Pulsanti)
    controlsContainer = lv_obj_create(mainContainer);
    lv_obj_set_size(controlsContainer, LV_PCT(100), LV_SIZE_CONTENT);
    lv_obj_set_layout(controlsContainer, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(controlsContainer, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(controlsContainer, LV_FLEX_ALIGN_SPACE_AROUND, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    // Creazione bottoni utilizzando i simboli font integrati in LVGL
    btnPrev  = new TextButton(controlsContainer, LV_SYMBOL_PREV, [this]() {
        lv_event_send(mainContainer, (lv_event_code_t)EVENT_CD_PREV, this);
    });
    btnPlay  = new TextButton(controlsContainer, LV_SYMBOL_PLAY, [this]() {
        lv_event_send(mainContainer, (lv_event_code_t)EVENT_CD_PLAY, this);
    });
    btnPause = new TextButton(controlsContainer, LV_SYMBOL_PAUSE, [this]() {
        lv_event_send(mainContainer, (lv_event_code_t)EVENT_CD_PAUSE, this);
    });
    btnStop  = new TextButton(controlsContainer, LV_SYMBOL_STOP, [this]() {
        lv_event_send(mainContainer, (lv_event_code_t)EVENT_CD_STOP, this);
    });
    btnNext  = new TextButton(controlsContainer, LV_SYMBOL_NEXT, [this]() {
        lv_event_send(mainContainer, (lv_event_code_t)EVENT_CD_NEXT, this);
    });
}

CDplayer::~CDplayer()
{
    if (btnPrev)  delete btnPrev;
    if (btnPlay)  delete btnPlay;
    if (btnPause) delete btnPause;
    if (btnStop)  delete btnStop;
    if (btnNext)  delete btnNext;
    if (mainContainer) lv_obj_del(mainContainer);
}

void CDplayer::setTracks(const std::vector <Tracks> &tracks)
{
    lv_obj_clean(trackList);
    int tidx = 1;
    for (auto t:tracks)
    {
        lv_obj_t *trackLabel = lv_label_create(trackList);
        std::string title = t.title.c_str();
        if (title.empty()) title= "traccia "+ std::to_string(tidx++);
        lv_label_set_text(trackLabel, title.c_str()); // Default


    }
}

void CDplayer::setTime(int currentSecs, int totalSecs) {
    std::string text = formatSeconds(currentSecs) + " / " + formatSeconds(totalSecs);
    lv_label_set_text(timeLabel, text.c_str());
}

std::string CDplayer::formatSeconds(uint32_t seconds)
{
    uint32_t h = seconds / 3600;
    uint32_t m = (seconds % 3600) / 60;
    uint32_t s = seconds % 60;

    std::ostringstream oss;
    if (h > 0) {
        oss << std::setfill('0')
            << std::setw(2) << h << ":"
            << std::setw(2) << m << ":"
            << std::setw(2) << s;
    } else {
        oss << std::setfill('0')
            << std::setw(2) << m << ":"
            << std::setw(2) << s;
    }

    return oss.str();
}
void CDplayer::setError(const std::string &errorStr)
{
}

void CDplayer::setStatus(Status sts)
{
    switch (sts)
    {
        case Status::NoDisc:
        case Status::Error:
            btnPrev->setStatus(TextButton::Status::Disabled);
            btnPlay->setStatus(TextButton::Status::Disabled);
            btnPause->setStatus(TextButton::Status::Disabled);
            btnStop->setStatus(TextButton::Status::Disabled);
            btnNext->setStatus(TextButton::Status::Disabled);
            break;
        case Status::Stopped:
            btnPrev->setStatus(TextButton::Status::Enabled);
            btnPlay->setStatus(TextButton::Status::Enabled);
            btnPause->setStatus(TextButton::Status::Enabled);
            btnStop->setStatus(TextButton::Status::Checked);
            btnNext->setStatus(TextButton::Status::Enabled);
            break;
        case Status::Playing:
            btnPrev->setStatus(TextButton::Status::Enabled);
            btnPlay->setStatus(TextButton::Status::Checked);
            btnPause->setStatus(TextButton::Status::Enabled);
            btnStop->setStatus(TextButton::Status::Enabled);
            btnNext->setStatus(TextButton::Status::Enabled);
            break;
        case Status::Paused:
            btnPrev->setStatus(TextButton::Status::Enabled);
            btnPlay->setStatus(TextButton::Status::Enabled);
            btnPause->setStatus(TextButton::Status::Checked);
            btnStop->setStatus(TextButton::Status::Enabled);
            btnNext->setStatus(TextButton::Status::Enabled);
            break;
    }

}

}
