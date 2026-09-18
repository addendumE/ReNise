#include "AnalogCursor.h"
#include "CustomEvents.h"

namespace Gui {

AnalogCursor::AnalogCursor(lv_obj_t *parent, const std::string &name, int stepCount, bool mirror):
    mainContainer(nullptr),
    container(nullptr),
    lbl(nullptr),
    puls(nullptr),
    minus(nullptr),
    barGraph(nullptr)
    {
        mainContainer = lv_obj_create(parent);
        lv_obj_set_layout(mainContainer, LV_LAYOUT_FLEX);
        lv_obj_set_flex_flow(mainContainer, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_flex_align(mainContainer, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
        lv_obj_set_size(mainContainer,LV_PCT(100),LV_SIZE_CONTENT);    
        lbl = lv_label_create(mainContainer);
        lv_label_set_text(lbl,name.c_str());
        container = lv_obj_create(mainContainer);
        lv_obj_set_size(container,LV_PCT(100),LV_SIZE_CONTENT);    
        lv_obj_set_layout(container, LV_LAYOUT_FLEX);
        lv_obj_set_flex_flow(container, LV_FLEX_FLOW_ROW);
        lv_obj_set_flex_align(container, LV_FLEX_ALIGN_SPACE_AROUND, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
        minus = new TextButton(container,"-",
            [this]() {
                set(get()-1);
                intptr_t val = get(); // Otteniamo il nuovo valore
                lv_event_send(mainContainer, (lv_event_code_t)EVENT_CURSOR_MINUS, (void*)val);
            });
        
        barGraph = new LedBarGraph(container, stepCount, mirror);

        puls = new TextButton(container,"+",
            [this]() {
                set(get()+1);
                intptr_t val = get(); // Otteniamo il nuovo valore
                lv_event_send(mainContainer, (lv_event_code_t)EVENT_CURSOR_PLUS, (void*)val);
            });
    }

AnalogCursor::~AnalogCursor()
{
    if (minus) delete minus;
    if (puls) delete puls;
    if (barGraph) delete barGraph;
    lv_obj_del(mainContainer);
}

void AnalogCursor::set (int _value)
{
    if (barGraph) barGraph->set(_value);
}

int AnalogCursor::get()
{
    return barGraph ? barGraph->get() : 0;
}

} // namespace Gui
