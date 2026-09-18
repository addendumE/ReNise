#pragma once

#include "lvgl.h"

namespace Gui {
extern uint32_t EVENT_COLUMN_ENTER;
extern uint32_t EVENT_COLUMN_EXIT;
extern uint32_t EVENT_HEADER_HOME;
extern uint32_t EVENT_HEADER_SETTINGS;
extern uint32_t EVENT_CD_PREV;
extern uint32_t EVENT_CD_PLAY;
extern uint32_t EVENT_CD_PAUSE;
extern uint32_t EVENT_CD_STOP;
extern uint32_t EVENT_CD_NEXT;
extern uint32_t EVENT_CURSOR_PLUS;
extern uint32_t EVENT_CURSOR_MINUS;

void CustomEvents_init();

} // namespace Gui