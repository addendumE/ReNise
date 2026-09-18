#include "LedBarGraph.h"

namespace Gui {

LedBarGraph::LedBarGraph(lv_obj_t *parent, int stepCount, bool mirror):
    value(0),
    mirrored(mirror),
    stepContainer(nullptr)
{
    stepContainer = lv_obj_create(parent);
    lv_obj_set_layout(stepContainer, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(stepContainer, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(stepContainer, 1, LV_PART_MAIN);
    lv_obj_set_size(stepContainer, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_align(stepContainer, LV_ALIGN_CENTER);

    for (int i = 0; i < stepCount; i++)
    {
        lv_obj_t *step = lv_obj_create(stepContainer);
        lv_obj_set_style_bg_opa(step, LV_OPA_COVER, LV_PART_MAIN);
        lv_obj_set_style_bg_color(step, value_to_color(i, stepCount, mirror), LV_PART_MAIN);
        lv_obj_set_style_radius(step, 2, LV_PART_MAIN);
        lv_obj_set_size(step, 6, 32);
        steps.push_back(step);
    }
    set(0);
}

LedBarGraph::~LedBarGraph()
{
    if (stepContainer) lv_obj_del(stepContainer);
}

void LedBarGraph::set(int _value)
{
    if (_value < 0 || _value > (int)steps.size())
    {
        return;
    }

    for (int i = 0; i < (int)steps.size(); i++)
    {
        if ((i < _value && !mirrored) || (i == _value && mirrored))
            lv_obj_set_style_bg_opa(steps[i], LV_OPA_COVER, LV_PART_MAIN);
        else
            lv_obj_set_style_bg_opa(steps[i], 96, LV_PART_MAIN);
    }
    value = _value;
}

int LedBarGraph::get() const
{
    return value;
}

lv_color_t LedBarGraph::value_to_color(int32_t value, int32_t max, bool mirror)
{
    if (max <= 0)
        return lv_palette_main(LV_PALETTE_GREEN);

    value = LV_CLAMP(0, value, max);

    const lv_color_t green  = lv_palette_main(LV_PALETTE_GREEN);
    const lv_color_t yellow = lv_palette_main(LV_PALETTE_YELLOW);
    const lv_color_t red    = lv_palette_main(LV_PALETTE_RED);

    if (!mirror) {
        int32_t half = max / 2;
        if (value <= half) {
            uint8_t t = (uint8_t)(((int64_t)value * 255) / half);
            return lv_color_mix(yellow, green, t);
        } else {
            uint8_t t = (uint8_t)(((int64_t)(value - half) * 255) / (max - half));
            return lv_color_mix(red, yellow, t);
        }
    }

    const int32_t s1 = max / 4;
    const int32_t s2 = max / 2;
    const int32_t s3 = (max * 3) / 4;

    if (value <= s1) {
        uint8_t t = (uint8_t)(((int64_t)value * 255) / s1);
        return lv_color_mix(yellow, red, t);
    }
    if (value <= s2) {
        uint8_t t = (uint8_t)(((int64_t)(value - s1) * 255) / (s2 - s1));
        return lv_color_mix(green, yellow, t);
    }
    if (value <= s3) {
        uint8_t t = (uint8_t)(((int64_t)(value - s2) * 255) / (s3 - s2));
        return lv_color_mix(yellow, green, t);
    }

    uint8_t t = (uint8_t)(((int64_t)(value - s3) * 255) / (max - s3));
    return lv_color_mix(red, yellow, t);
}

} // namespace Gui