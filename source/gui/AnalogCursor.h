#pragma once
#include "lvgl.h"
#include <string>
#include <functional>

#include "TextButton.h"
#include "LedBarGraph.h"

namespace Gui {

class AnalogCursor
{
public:
    AnalogCursor(lv_obj_t *parent, const std::string &name, int stepCount = 32, bool mirror = false);
    ~AnalogCursor();
    void set (int _value);
    int get();

    // Ritorna il container per iscriversi agli eventi dall'esterno
    lv_obj_t *getObj() const { return mainContainer; }
private:
    lv_obj_t *mainContainer;
    lv_obj_t *container;
    lv_obj_t *lbl;
    TextButton *puls;
    TextButton *minus;
    LedBarGraph *barGraph;
};

} // namespace Gui
