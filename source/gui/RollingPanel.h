#pragma once

#include "lvgl.h"
#include "TextButton.h"
#include <string>

namespace Gui {


class Panel
{
public:
    Panel(lv_obj_t *parent, const std::string &title, const std::string &icon = "");
    ~Panel();

    lv_obj_t *getObj(){return mainContainer;}

private:
    lv_obj_t *mainContainer;
    lv_obj_t *header;
    lv_obj_t *lblTitle;
    lv_obj_t *imgIcon;
};

class RollingPanel
{
public:
    RollingPanel(lv_obj_t *parent);
    ~RollingPanel();
    lv_obj_t *getObj(){return mainContainer;}
    void setPage(int page,bool animated = false);

private:
    lv_obj_t *mainContainer;
    int currentPage;
};

} // namespace Gui