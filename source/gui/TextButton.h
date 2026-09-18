#pragma once

#include "lvgl.h"
#include <string>
#include <functional>

namespace Gui {

class TextButton {
public:
    TextButton(lv_obj_t *parent, const std::string &text, std::function<void()> callback = nullptr);
    ~TextButton();
    enum class Status {
        Disabled,
        Enabled,
        Checked,
    };
    void setStatus(Status sts);
private:
    lv_obj_t *label;
    lv_obj_t *btn;
    std::function<void()> onClickCb;
};

} // namespace Gui