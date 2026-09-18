#pragma once

#include "lvgl.h"
#include "TextButton.h"
#include <string>

namespace Gui {


class Panel
{
public:
    Panel(lv_obj_t *parent, const std::string &title);
    ~Panel();

    lv_obj_t *getObj(){return mainContainer;}

private:
    lv_obj_t *mainContainer;
    lv_obj_t *lblTitle;
};

class Column
{
public:
    Column(lv_obj_t *parent);
    ~Column();
    lv_obj_t *getObj(){return mainContainer;}
    void setPage(int page,bool animated = false);

private:
    lv_obj_t *mainContainer;
    int currentPage;
};

} // namespace Gui