#pragma once

#include "lvgl.h"
#include <vector>

namespace Gui {

class LedBarGraph
{
public:
    LedBarGraph(lv_obj_t *parent, int stepCount = 32, bool mirror = false);
    ~LedBarGraph();
    void set(int _value);
    int get() const;
private:
    int value;
    bool mirrored;
    lv_obj_t *stepContainer;
    std::vector<lv_obj_t *> steps;
    static lv_color_t value_to_color(int32_t value, int32_t max, bool mirror);
};

} // namespace Gui