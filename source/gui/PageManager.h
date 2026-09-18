#pragma once

#include <lvgl.h>
#include <vector>

class PageManager
{
public:

    enum class Transition {
        None,
        Fade
    };

    explicit PageManager(lv_obj_t *container);
    ~PageManager();

    PageManager(const PageManager &) = delete;
    PageManager &operator=(const PageManager &) = delete;

    void show(int page,
              Transition transition = Transition::Fade,
              uint32_t duration = 250);

    void add(lv_obj_t *page);

private:
    lv_obj_t *container;
    lv_obj_t *transitionOldPage;
    lv_obj_t *transitionNewPage;
    std::vector <lv_obj_t *> pages;
    int currentPage;
    void fadeTo(int page,uint32_t duration);
    static void setOpacity(void *obj,
                           int32_t value);

};