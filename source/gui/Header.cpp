#include "Header.h"
#include "CustomEvents.h"

namespace Gui {

Header::Header(lv_obj_t *parent) :
    mainContainer(nullptr),
    btnHome(nullptr),
    lblTitle(nullptr),
    btnSettings(nullptr)
{
    mainContainer = lv_obj_create(parent);
    lv_obj_set_size(mainContainer, LV_PCT(100),LV_SIZE_CONTENT);
    
    lv_obj_set_layout(mainContainer, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(mainContainer, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(mainContainer, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    btnHome = new TextButton(mainContainer, "Home", [this]() {
        lv_event_send(mainContainer, (lv_event_code_t)EVENT_HEADER_HOME, this);
    });
    lblTitle = lv_label_create(mainContainer);
    btnSettings = new TextButton(mainContainer, LV_SYMBOL_SETTINGS, [this]() {
        lv_event_send(mainContainer, (lv_event_code_t)EVENT_HEADER_SETTINGS, this);
    });
}

Header::~Header() {
    if (btnHome) delete btnHome;
    if (btnSettings) delete btnSettings;
    if (mainContainer) lv_obj_del(mainContainer);
}

void Header::setTitle(const std::string &title) {
    if (lblTitle) lv_label_set_text(lblTitle, title.c_str());
}
}