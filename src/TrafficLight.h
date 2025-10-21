#ifndef TRAFFICLIGHT_H
#define TRAFFICLIGHT_H

#include <deque>
#include <mutex>
#include <condition_variable>
#include "TrafficObject.h"

class Vehicle;

enum class TrafficLightPhase { red, green };

template <typename T>
class MessageQueue
{
public:
    T receive()
    {
        std::unique_lock<std::mutex> uLock(_mutex);
        _cond.wait(uLock, [this]{ return !_queue.empty(); });
        T msg = std::move(_queue.front());
        _queue.pop_front();
        return msg;
    }

    void send(T &&msg)
    {
        std::lock_guard<std::mutex> lock(_mutex);
        _queue.emplace_back(std::move(msg));
        _cond.notify_one();
    }

private:
    std::deque<T>           _queue;
    std::mutex              _mutex;
    std::condition_variable _cond;
};

class TrafficLight : public TrafficObject
{
public:
    TrafficLight();

    void waitForGreen();
    void simulate();
    TrafficLightPhase getCurrentPhase();

private:
    void cycleThroughPhases();

    TrafficLightPhase _currentPhase;
    MessageQueue<TrafficLightPhase> _messages;
};

#endif
