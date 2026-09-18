#include "lvgl.h"
#include <unistd.h>
#include <stdio.h>

#include "gui/TextButton.h"
#include "gui/AnalogCursor.h"
#include "gui/ToneControl.h"
#include "gui/CDplayer.h"
#include "gui/Column.h"
#include "gui/CustomEvents.h"
#include "gui/PageManager.h"
#include "ctrl/CDController.h"
#include "ctrl/UEventListener.h"
#include "ThreadEvt.h"
static lv_style_t style_btn;
static lv_style_t style_btn_checked;
static lv_style_t style_btn_pressed;
static lv_style_t style_label;


#include "lvgl.h"
#include <unistd.h>


#if USE_SDL
#include "lv_drivers/sdl/sdl.h"
#else
#include "lv_drivers/display/sunxifb.h"
#include "lv_drivers/indev/evdev.h"
#endif

#if USE_SDL
lv_disp_t * lv_disp_init()
{
    /*Linux frame buffer device init*/
    sdl_init();


    // Display
    static lv_disp_draw_buf_t draw_buf;
    static lv_color_t buf1[SDL_HOR_RES * SDL_VER_RES];

    lv_disp_draw_buf_init(&draw_buf, buf1, NULL,
                          sizeof(buf1));

    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);

    disp_drv.hor_res = SDL_HOR_RES;
    disp_drv.ver_res = SDL_VER_RES;
    disp_drv.flush_cb = sdl_display_flush;
    disp_drv.draw_buf = &draw_buf;

    return lv_disp_drv_register(&disp_drv);
}

lv_indev_t * lv_touch_init()
{
     // Input
    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);

    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = sdl_mouse_read;

    return lv_indev_drv_register(&indev_drv);
}

#else
lv_disp_t * lv_disp_init(uint32_t rotated=false)
{
    /*Linux frame buffer device init*/
    sunxifb_init(rotated);

    /*A buffer for LittlevGL to draw the screen's content*/
    static uint32_t width, height;
    sunxifb_get_sizes(&width, &height);

    static lv_color_t *buf;
    buf = (lv_color_t*) sunxifb_alloc(width * height * sizeof(lv_color_t),
            (char *) "renise");

    if (buf == NULL) {
        sunxifb_exit();
        return nullptr;
    }

    /*Initialize a descriptor for the buffer*/
    static lv_disp_draw_buf_t disp_buf;
    lv_disp_draw_buf_init(&disp_buf, buf, NULL, width * height);

    /*Initialize and register a display driver*/
    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.draw_buf   = &disp_buf;
    disp_drv.flush_cb   = sunxifb_flush;
    disp_drv.hor_res    = width;
    disp_drv.ver_res    = height;
    disp_drv.rotated    = rotated;
#ifndef USE_SUNXIFB_G2D_ROTATE
    if (rotated != LV_DISP_ROT_NONE)
        disp_drv.sw_rotate = 1;
#endif
    return lv_disp_drv_register(&disp_drv);
}

lv_indev_t * lv_touch_init()
{
    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);                /*Basic initialization*/
    indev_drv.type =LV_INDEV_TYPE_POINTER;        /*See below.*/
    indev_drv.read_cb = evdev_read;               /*See below.*/
    /*Register the driver in LVGL and save the created input device object*/
    return lv_indev_drv_register(&indev_drv);
}

#endif



class MyUEeventListener: public UEventListener
{
    public:
    MyUEeventListener (){

    };
    ~MyUEeventListener(){};
    private:
    void handleEvent(const std::string& action,
                          const std::string& subsystem,
                          const std::string& devname,
                          const std::string& devtype,
                          const std::string& devpath)
    {

    }
};

static void my_theme_apply(lv_theme_t * theme, lv_obj_t * obj)
{
    LV_UNUSED(theme);

    if(lv_obj_check_type(obj, &lv_btn_class)) {
        lv_obj_add_style(obj, &style_btn, LV_PART_MAIN|LV_STATE_DEFAULT);
        lv_obj_add_style(obj, &style_btn_checked, LV_PART_MAIN|LV_STATE_CHECKED);
        lv_obj_add_style(obj, &style_btn_pressed, LV_PART_MAIN|LV_STATE_PRESSED);

    }

    if(lv_obj_check_type(obj, &lv_label_class)) {
        lv_obj_add_style(obj, &style_label, LV_PART_MAIN);
    }
}


lv_theme_t * my_theme_init(void)
{
    lv_style_init(&style_btn);
    lv_style_set_bg_color(&style_btn, lv_palette_main(LV_PALETTE_GREY));
    lv_style_set_bg_opa(&style_btn, LV_OPA_COVER);
    lv_style_set_radius(&style_btn, 4);
    lv_style_set_pad_all(&style_btn, 4);
    lv_style_set_border_color(&style_btn, lv_palette_main(LV_PALETTE_BLUE));
    lv_style_set_border_width(&style_btn, 2);
    lv_style_set_text_font(&style_btn, &lv_font_montserrat_12);
    
    lv_style_init(&style_btn_checked);
    lv_style_set_border_color(&style_btn_checked, lv_palette_main(LV_PALETTE_BLUE));
    
    lv_style_init(&style_btn_pressed);
    lv_style_set_bg_color(&style_btn_pressed, lv_palette_main(LV_PALETTE_YELLOW));

    lv_style_init(&style_label);
    lv_style_set_text_color(&style_label, lv_color_hex(0xFFFFFF));

    static lv_theme_t theme;
    lv_theme_set_apply_cb(&theme, my_theme_apply);

    return &theme;
}


int main(void)
{
    lv_init();
    lv_disp_t *disp = lv_disp_init();
    lv_indev_t *indev = lv_touch_init();

    MyUEeventListener listener;
    listener.start();

    // Inizializza i nostri eventi custom
    Gui::CustomEvents_init();

    ThreadEvt threadEvt;

    size_t cdInsertedEvt = threadEvt.createNew();
    size_t cdEjectedEvt = threadEvt.createNew();

    
    //lv_display_t *disp = lv_sdl_window_create(960, 240);
    //lv_indev_t *mouse = lv_sdl_mouse_create();
    //lv_indev_set_display(indev, disp);
    
    lv_theme_t * theme = my_theme_init();

    lv_disp_set_theme(
        lv_disp_get_default(),
        theme
    );

    lv_obj_set_style_bg_color(lv_scr_act(), lv_color_hex(0), LV_PART_MAIN);
    
    lv_obj_t *mainContainer = lv_obj_create(lv_scr_act());
    lv_obj_set_size(mainContainer,LV_PCT(100),LV_PCT(100));
    lv_obj_set_layout(mainContainer, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(mainContainer, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(mainContainer, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(mainContainer, 6, LV_PART_MAIN);
    lv_obj_set_style_pad_all(mainContainer, 6, LV_PART_MAIN);

    Gui::Column *leftContainer = new Gui::Column(mainContainer);
    Gui::Column *midContainer = new Gui::Column(mainContainer);
    Gui::Column *rightContainer = new Gui::Column(mainContainer);

#if 0
    
    Gui::Header header(mainContainer);
    header.setTitle("Main menu");
    lv_obj_t *pageContainer = lv_obj_create(mainContainer);
    lv_obj_set_size(pageContainer,LV_PCT(100),LV_SIZE_CONTENT);
    lv_obj_set_align(pageContainer,LV_ALIGN_CENTER);
    lv_obj_set_flex_grow(pageContainer,2);
    
    PageManager pageManager(pageContainer);

    Il modulo di routing applicativo intercetta gli eventi sull'Header
    lv_obj_add_event_cb(header.getObj(), [](lv_event_t *e) {
        PageManager *pm = static_cast<PageManager *>(lv_event_get_user_data(e));
        printf("-> EVENTO RICEVUTO: Naviga in Home\n");
        pm->show(0,PageManager::Transition::Fade,500);
    }, (lv_event_code_t)Gui::EVENT_HEADER_HOME, &pageManager);

    lv_obj_add_event_cb(header.getObj(), [](lv_event_t *e) {
        PageManager *pm = static_cast<PageManager *>(lv_event_get_user_data(e));
        printf("-> EVENTO RICEVUTO: Apri le Impostazioni\n");
        pm->show(1,PageManager::Transition::Fade,500);
    }, (lv_event_code_t)Gui::EVENT_HEADER_SETTINGS, &pageManager);
#endif
#if 0    
    // Il modulo software per il controllo dei toni intercetta gli eventi sui singoli cursori
    lv_obj_add_event_cb(tc.getBass().getObj(), [](lv_event_t *e) {
        lv_event_code_t code = lv_event_get_code(e);
        int val = (int)(intptr_t)lv_event_get_param(e); // Leggiamo il valore direttamente dall'evento
        if(code == (lv_event_code_t)Gui::EVENT_CURSOR_PLUS)       printf("-> EVENTO RICEVUTO: Bassi + (valore: %d)\n", val);
        else if(code == (lv_event_code_t)Gui::EVENT_CURSOR_MINUS) printf("-> EVENTO RICEVUTO: Bassi - (valore: %d)\n", val);
    }, LV_EVENT_ALL, nullptr); // Non serve più passare il puntatore all'oggetto!

    lv_obj_add_event_cb(tc.getMid().getObj(), [](lv_event_t *e) {
        lv_event_code_t code = lv_event_get_code(e);
        int val = (int)(intptr_t)lv_event_get_param(e);
        if(code == (lv_event_code_t)Gui::EVENT_CURSOR_PLUS)       printf("-> EVENTO RICEVUTO: Medi + (valore: %d)\n", val);
        else if(code == (lv_event_code_t)Gui::EVENT_CURSOR_MINUS) printf("-> EVENTO RICEVUTO: Medi - (valore: %d)\n", val);
    }, LV_EVENT_ALL, nullptr);

    lv_obj_add_event_cb(tc.getHigh().getObj(), [](lv_event_t *e) {
        lv_event_code_t code = lv_event_get_code(e);
        int val = (int)(intptr_t)lv_event_get_param(e);
        if(code == (lv_event_code_t)Gui::EVENT_CURSOR_PLUS)       printf("-> EVENTO RICEVUTO: Alti + (valore: %d)\n", val);
        else if(code == (lv_event_code_t)Gui::EVENT_CURSOR_MINUS) printf("-> EVENTO RICEVUTO: Alti - (valore: %d)\n", val);
    }, LV_EVENT_ALL, nullptr);

#endif
    Gui::Panel * cdPanel = new Gui::Panel(leftContainer->getObj(),"lettore CD");
    Gui::Panel * btInPanel = new Gui::Panel(leftContainer->getObj(), "ingresso BT");
    Gui::Panel * toslinkInPanel = new Gui::Panel(leftContainer->getObj(),"ingresso TOSLINK");

    Gui::Panel * tcPanel = new Gui::Panel(midContainer->getObj(),"Audio");
    Gui::Panel * tosLinkOutPanel = new Gui::Panel(rightContainer->getObj(),"uscita TOSLINK");
    Gui::Panel * btOutPanel = new Gui::Panel(rightContainer->getObj(),"uscita BT");
    Gui::Panel * spkOutPanel = new Gui::Panel(rightContainer->getObj(),"Altoparlanti");


    leftContainer->setPage(0);
    midContainer->setPage(0);
    rightContainer->setPage(0);
    Gui::ToneControl tc(tcPanel->getObj());
    Gui::CDplayer cd(cdPanel->getObj());
    
    CDController cdc("/dev/sr1");
    

    struct cdAssembly
    {
        Gui::CDplayer &cd;
        CDController &cdc;
        cdAssembly(Gui::CDplayer &_cd, CDController &_cdc) : cd(_cd), cdc(_cdc) {}
    };
    cdAssembly assembly(cd, cdc);

    // Il modulo software del riproduttore musicale intercetta gli eventi sul CDPlayer
    lv_obj_add_event_cb(cd.getObj(), [](lv_event_t *e) {
        lv_event_code_t code = lv_event_get_code(e);
        CDController *_cdc  = static_cast<CDController *>(lv_event_get_user_data(e));

        
        if(code == (lv_event_code_t)Gui::EVENT_CD_PLAY){
            printf("-> EVENTO RICEVUTO: Azione PLAY\n");
            _cdc->play(); 
        }
        else if(code == (lv_event_code_t)Gui::EVENT_CD_PAUSE){
            printf("-> EVENTO RICEVUTO: Azione PAUSE\n");
            _cdc->pause();
        }
        else if(code == (lv_event_code_t)Gui::EVENT_CD_STOP){
            printf("-> EVENTO RICEVUTO: Azione STOP\n");
            _cdc->stopPlayback();  
        } 
        else if(code == (lv_event_code_t)Gui::EVENT_CD_PREV){
            printf("-> EVENTO RICEVUTO: Traccia Precedente\n");
            _cdc->previous();

        }
        else if(code == (lv_event_code_t)Gui::EVENT_CD_NEXT){
            printf("-> EVENTO RICEVUTO: Traccia Successiva\n");
            _cdc->next();
        }
        
    }, LV_EVENT_ALL, &cdc);

    lv_timer_create([](lv_timer_t *timer) {
    auto *_assembly =static_cast<cdAssembly *> (timer->user_data);
        CDController::State s = _assembly->cdc.state();
       /* printf("cdd status %d %d %d %d %s\n",
                static_cast<int>(s.status),
                s.track,
                s.absoluteSeconds,
                s.relativeSeconds,
                s.errorMessage.c_str()
                );*/
        switch (s.status)
        {
            case CDController::Status::NoReader:
                _assembly->cd.setStatus(Gui::CDplayer::Status::Error);
             //   if (_assembly->cdc.load())
             //   {
             //       std::vector <Gui::CDplayer::Tracks> tracks={{"",60},{"",120}};
              //      _assembly->cd.setTracks(tracks);
              //  }
                break;
            case CDController::Status::NoDisc:
                _assembly->cd.setStatus(Gui::CDplayer::Status::NoDisc);
              //  if (_assembly->cdc.load())
              //  {
              //      std::vector <Gui::CDplayer::Tracks> tracks={{"",60},{"",120}};
              //      _assembly->cd.setTracks(tracks);
              //  }
                break;
            case CDController::Status::Stopped:
                //_assembly->cd.setTrack("");
                _assembly->cd.setTime(s.relativeSeconds, s.totalSeconds);
                _assembly->cd.setStatus(Gui::CDplayer::Status::Stopped);
                break;
            case CDController::Status::Playing:
                //_assembly->cd.setTrack("Traccia " + std::to_string(s.track) + " / " + std::to_string(s.totalTracks));
                _assembly->cd.setTime(s.relativeSeconds, s.totalSeconds);
                _assembly->cd.setStatus(Gui::CDplayer::Status::Playing);

                break;
            case CDController::Status::Paused:
                //_assembly->cd.setError("pausa");
                _assembly->cd.setTime(s.relativeSeconds, s.totalSeconds);
                _assembly->cd.setStatus(Gui::CDplayer::Status::Paused);
                break;
            case CDController::Status::Error:
                _assembly->cd.setError(s.errorMessage.empty() ? "errore device" : s.errorMessage);
                _assembly->cd.setStatus(Gui::CDplayer::Status::Error);
                break;
        }
    }, 500, &assembly);
    //pageManager.add(cd.getObj());
    //pageManager.add(tc.getObj());
    //pageManager.show(0,PageManager::Transition::Fade,500);
    while (1) {
        lv_timer_handler();
        usleep(5000);   // oppure delay appropriato
    }

}


