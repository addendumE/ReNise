#include "PageManager.h"
#include <cstdio>

PageManager::PageManager(lv_obj_t *container)
    : container(container),
    transitionOldPage(nullptr),
    transitionNewPage(nullptr),
    currentPage(-1)
{
}


PageManager::~PageManager()
{

}


void PageManager::add(lv_obj_t *page)
{
    if (lv_obj_get_parent(page) != container)
        return;
    lv_obj_set_pos(page, 0, 0);
    lv_obj_set_pos(page, 0, 0);
    lv_obj_add_flag(page,LV_OBJ_FLAG_HIDDEN);
    pages.push_back(page);
}



// -----------------------------------------------------------------------------
// Show
// -----------------------------------------------------------------------------

void PageManager::show(int index,
                       Transition transition,
                       uint32_t duration)
{
    if (index <0 || index >=pages.size()) return;    
    switch (transition) {
        case Transition::Fade:
            fadeTo(index, duration);
        break;
    }
    currentPage = index;
}


// -----------------------------------------------------------------------------
// Fade transition
// -----------------------------------------------------------------------------

void PageManager::fadeTo(int newPage,
                         uint32_t duration)
{
    if (currentPage >= 0)
        transitionOldPage = pages.at(currentPage);
    else
        transitionOldPage = nullptr;

    transitionNewPage = pages.at(newPage);

    lv_obj_clear_flag(
        transitionNewPage,
        LV_OBJ_FLAG_HIDDEN
    );

    lv_obj_set_style_opa(
        transitionNewPage,
        LV_OPA_TRANSP,
        0
    );

    lv_obj_move_foreground(transitionNewPage);

    if (transitionOldPage)
    {
        lv_obj_set_style_opa(
            transitionOldPage,
            LV_OPA_COVER,
            0
        );
    }

    lv_anim_t animation;

    lv_anim_init(&animation);

    lv_anim_set_var(
        &animation,
        this
    );

    lv_anim_set_values(
        &animation,
        LV_OPA_COVER,
        LV_OPA_TRANSP
    );

    /*lv_anim_set_duration(
        &animation,
        duration
    );*/

    lv_anim_set_exec_cb(
        &animation,
        setOpacity
    );

    lv_anim_start(&animation);

}


// -----------------------------------------------------------------------------
// Animation callback
// -----------------------------------------------------------------------------

void PageManager::setOpacity(void *obj,
                             int32_t value)
{
    PageManager *me = (PageManager*)obj;
    lv_opa_t opaOld = static_cast<lv_opa_t>(value);
    lv_opa_t opaNew = 255 - opaOld;
    if (me->transitionOldPage)
    {
        lv_obj_set_style_opa(me->transitionOldPage,opaOld,0);
        if (opaOld == 0 ) lv_obj_add_flag(me->transitionOldPage,LV_OBJ_FLAG_HIDDEN);
    }
    lv_obj_set_style_opa(me->transitionNewPage,opaNew,0);
}
