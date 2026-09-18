#pragma once

#include "lvgl.h"
#include "AnalogCursor.h"

namespace Gui {

class ToneControl
{
public:
    ToneControl(lv_obj_t *parent);
    ~ToneControl();

    // Getter per esporre i cursori ad eventuali listener (moduli software)
    AnalogCursor &getBass() { return bass; }
    AnalogCursor &getMid() { return mid; }
    AnalogCursor &getHigh() { return high; }
    lv_obj_t *getObj() const { return mainContainer; }

private:
    lv_obj_t *mainContainer;
    AnalogCursor bass;
    AnalogCursor mid;
    AnalogCursor high;
};

} // namespace Gui