#include "ToneControl.h"

namespace Gui {

ToneControl::ToneControl(lv_obj_t *parent) :
    mainContainer(lv_obj_create(parent)),
    bass(mainContainer, "Bassi", 32, false),
    mid(mainContainer, "Medi", 32, true),
    high(mainContainer, "Alti", 32, false)
{
    lv_obj_set_align(mainContainer,LV_ALIGN_CENTER);
    lv_obj_set_layout(mainContainer, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(mainContainer, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(mainContainer, LV_FLEX_ALIGN_SPACE_AROUND, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_size(mainContainer, LV_PCT(100), LV_PCT(100));
}

ToneControl::~ToneControl()
{
    if (mainContainer) lv_obj_del(mainContainer);
}

} // namespace Gui