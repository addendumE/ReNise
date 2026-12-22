#include "RollingPanel.h"
#include "CustomEvents.h"

namespace Gui {

Panel::Panel(lv_obj_t *parent, const std::string &title, const std::string &icon) :
    mainContainer(nullptr),
    lblTitle(nullptr),
    imgIcon(nullptr)
{
    mainContainer = lv_obj_create(parent);
    lv_obj_set_size(mainContainer,LV_PCT(100),LV_PCT(100));
    lv_obj_set_flex_grow(mainContainer, 0);
    lv_obj_set_style_pad_all(mainContainer,4,LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(mainContainer,lv_palette_darken(LV_PALETTE_GREY,4),LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(mainContainer,LV_OPA_COVER,LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(mainContainer, 4,LV_PART_MAIN|LV_STATE_DEFAULT);

    header = lv_obj_create(mainContainer);
    lv_obj_set_size(header,LV_PCT(100),LV_SIZE_CONTENT);
    lv_obj_set_layout(header, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(header, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(header, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER);

    lblTitle = lv_label_create(header);
    lv_label_set_text(lblTitle,title.c_str());
    if (!icon.empty()) {
        imgIcon = lv_img_create(header);
        lv_img_set_src(imgIcon, icon.c_str());
        lv_img_set_zoom(imgIcon,48);
    }
}

Panel::~Panel() {
    if (mainContainer) lv_obj_del(mainContainer);
}

RollingPanel::RollingPanel(lv_obj_t *parent) :
    mainContainer(nullptr),
    currentPage(-1)
{

    mainContainer = lv_obj_create(parent);
    lv_obj_set_flex_grow(mainContainer,1);
    lv_obj_set_height(mainContainer,LV_PCT(100));
    lv_obj_set_layout(mainContainer, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(mainContainer, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_scroll_snap_y(mainContainer, LV_SCROLL_SNAP_CENTER);
    lv_obj_set_style_pad_row(mainContainer, 10, LV_PART_MAIN);
    lv_obj_add_event_cb(mainContainer, [](lv_event_t *e) {

    if (lv_event_get_code(e) != LV_EVENT_SCROLL_END)
        return;

    auto *self = static_cast<RollingPanel *>(lv_event_get_user_data(e));
    lv_obj_t *obj = (lv_obj_t*)lv_event_get_target(e);

    const int32_t pageHeight = lv_obj_get_height(obj);
    const uint32_t pageCount = lv_obj_get_child_cnt(obj);

    if (pageCount < 2 || pageHeight <= 0)
        return;

    int32_t y = lv_obj_get_scroll_y(obj);

    /*
     * Trova sempre la pagina più vicina.
     */
    int page = (y + pageHeight / 2) / pageHeight;

    /*
     * Evita valori fuori range.
     */
    if (page < 0)
        page = 0;

    if (page >= (int)pageCount)
        page = pageCount - 1;

    /*
     * Posizione esatta della pagina.
     */
    const int32_t targetY = page * pageHeight;

    /*
     * Se siamo rimasti a metà pagina, completiamo
     * lo scroll verso la pagina più vicina.
     */
    if (y != targetY) {
        lv_obj_scroll_to_y(
            obj,
            targetY,
            LV_ANIM_ON
        );

        return;
    }

    /*
     * LOOP verso il basso.
     *
     * Siamo sull'ultima pagina.
     * Spostiamo la prima in fondo.
     */
    if (page == (int)pageCount - 1) {

        lv_obj_t *first = lv_obj_get_child(obj, 0);

        lv_obj_move_to_index(
            first,
            pageCount - 1
        );

        /*
         * Dopo aver spostato la pagina,
         * manteniamo la stessa posizione visuale.
         */
        lv_obj_scroll_to_y(
            obj,
            y - pageHeight,
            LV_ANIM_OFF
        );

        page--;

        printf("Loop DOWN -> %d\n", page);
    }

    /*
     * LOOP verso l'alto.
     */
    else if (page == 0 && y <= 0) {

        lv_obj_t *last =
            lv_obj_get_child(obj, pageCount - 1);

        lv_obj_move_to_index(
            last,
            0
        );

        lv_obj_scroll_to_y(
            obj,
            pageHeight,
            LV_ANIM_OFF
        );

        page = 1;
    }

    lv_obj_t *pageObj = lv_obj_get_child(obj, page);
   // if (self->onPageChanged)
    //    self->onPageChanged(pageObj);
    printf("Pagina selezionata: %d, lv_obj_t*: %p\n", page, (void *)pageObj);

}, LV_EVENT_SCROLL_END, this);
}

RollingPanel::~RollingPanel() {
    if (mainContainer) lv_obj_del(mainContainer);
}

void RollingPanel::setPage(int page,bool animated)
{
        int32_t page_height = lv_obj_get_height(mainContainer);

        lv_obj_scroll_to_y(
            mainContainer,
            page * page_height,
            animated ? LV_ANIM_ON : LV_ANIM_OFF
        );

        // Se non c'è animazione, SCROLL_END potrebbe essere
        // generato immediatamente; aggiorniamo comunque lo stato.
        if(!animated) {
            if(currentPage != page) {
                currentPage = page;
            }
        }
}

}