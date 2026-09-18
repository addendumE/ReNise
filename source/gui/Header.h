#pragma once

#include "lvgl.h"
#include "TextButton.h"
#include <string>

namespace Gui {

class Header
{
public:
    Header(lv_obj_t *parent);
    ~Header();

    // Metodo per configurare il testo dall'esterno
    void setTitle(const std::string &title);

    // Ritorna il container per iscriversi agli eventi dall'esterno
    lv_obj_t *getObj() const { return mainContainer; }

private:
    lv_obj_t *mainContainer;
    TextButton *btnHome;
    lv_obj_t *lblTitle;
    TextButton *btnSettings;
};

} // namespace Gui