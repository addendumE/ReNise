#include "ThreadEvt.h"

ThreadEvt::ThreadEvt():
    id(0)
{
    pthread_mutex_init(&mutex, NULL);

}

void ThreadEvt::push (size_t id, void *data)
{
    Event evt({id,data});
    pthread_mutex_lock(&mutex);
    events.push_back(evt);
    pthread_mutex_unlock(&mutex);

}

void ThreadEvt::process ()
{
    pthread_mutex_lock(&mutex);
    if (events.size())
    {
        std::vector <Event> toProcess = events;
        events.clear();
        pthread_mutex_unlock(&mutex);
        for (auto tp:toProcess)
        {
            auto toNotify = cbacks.equal_range(tp.id);
            for (auto it = toNotify.first; it != toNotify.second; ++it) {
                it->second(tp.id,tp.data);
            }
        }
    }
    else
    {
        pthread_mutex_unlock(&mutex);
    }
}

void ThreadEvt::registerCback(size_t _id , eventCback cb)
{
    cbacks.insert({_id,std::move(cb)});
}

size_t ThreadEvt::createNew()
{
    id++;
    return id;
}

ThreadEvt::~ThreadEvt()
{

}