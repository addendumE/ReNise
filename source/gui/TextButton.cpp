#include "TextButton.h"

namespace Gui {

TextButton::TextButton(lv_obj_t *parent, const std::string &text, std::function<void()> callback) :
    onClickCb(callback)
{
    btn = lv_btn_create(parent);
    label = lv_label_create(btn);
    lv_label_set_text(label, text.c_str());

    lv_obj_add_event_cb(btn, [](lv_event_t *e) {
        auto *self = static_cast<TextButton *>(lv_event_get_user_data(e));
        if (self->onClickCb)
            self->onClickCb();
    }, LV_EVENT_CLICKED, this);

    lv_obj_add_event_cb(btn, [](lv_event_t *e) {
        auto *self = static_cast<TextButton *>(lv_event_get_user_data(e));
        if (self->onClickCb)
            self->onClickCb();
    }, LV_EVENT_LONG_PRESSED_REPEAT, this);
}

TextButton::~TextButton() {
    if (btn) lv_obj_del(btn);
}

void TextButton::setStatus(Status sts)
{
    switch (sts)
    {
        case Status::Disabled:
            lv_obj_clear_flag(btn, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_add_state(btn, LV_STATE_DISABLED);
            lv_obj_clear_state(btn, LV_STATE_CHECKED);
            break;
        case Status::Enabled:
            lv_obj_add_flag(btn, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_clear_state(btn, LV_STATE_DISABLED);
            lv_obj_clear_state(btn, LV_STATE_CHECKED);
            break;
        case Status::Checked:
            lv_obj_add_flag(btn, LV_OBJ_FLAG_CHECKABLE);
            lv_obj_add_flag(btn, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_clear_state(btn, LV_STATE_DISABLED);
            lv_obj_add_state(btn, LV_STATE_CHECKED);
            break;
    }
}

} // namespace Gui