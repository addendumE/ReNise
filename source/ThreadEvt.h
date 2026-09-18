#pragma once
#include <vector>
#include <pthread.h>
#include <functional>
#include <map>

class ThreadEvt
{
public:
typedef std::function<void(size_t id, void * data)> eventCback;
    ThreadEvt();
    ~ThreadEvt();
    size_t createNew();

    void push (size_t id, void *data);
    void registerCback(size_t, eventCback);
    void process ();


private:
    struct Event
    {
        size_t id;
        void *data;
    };
    size_t id;
    pthread_mutex_t mutex;
    std::vector<Event> events;
    std::multimap <size_t, eventCback > cbacks;



};