#include "CustomEvents.h"

namespace Gui {

uint32_t EVENT_HEADER_HOME;
uint32_t EVENT_HEADER_SETTINGS;
uint32_t EVENT_CD_PREV;
uint32_t EVENT_CD_PLAY;
uint32_t EVENT_CD_PAUSE;
uint32_t EVENT_CD_STOP;
uint32_t EVENT_CD_NEXT;
uint32_t EVENT_CURSOR_PLUS;
uint32_t EVENT_CURSOR_MINUS;
uint32_t EVENT_COLUMN_ENTER;
uint32_t EVENT_COLUMN_EXIT;


void CustomEvents_init() {
    EVENT_HEADER_HOME = lv_event_register_id();
    EVENT_HEADER_SETTINGS = lv_event_register_id();
    EVENT_CD_PREV = lv_event_register_id();
    EVENT_CD_PLAY = lv_event_register_id();
    EVENT_CD_PAUSE = lv_event_register_id();
    EVENT_CD_STOP = lv_event_register_id();
    EVENT_CD_NEXT = lv_event_register_id();
    EVENT_CURSOR_PLUS = lv_event_register_id();
    EVENT_CURSOR_MINUS = lv_event_register_id();
    EVENT_COLUMN_ENTER = lv_event_register_id();
    EVENT_COLUMN_EXIT = lv_event_register_id();

}

} // namespace Gui