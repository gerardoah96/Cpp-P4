#include <chrono>
#include <random>
#include <thread>
#include "TrafficLight.h"
#include "TrafficObject.h"

/* Implementation of class "MessageQueue" */

// template <typename T>
// T MessageQueue<T>::receive()
// {
//     // FP.5a : The method receive should use std::unique_lock and _condition.wait()
//     // to wait for and receive new messages and pull them from the queue using move semantics.
//     // The received object should then be returned by the receive function.
//     std::unique_lock<std::mutex> uLock(_mutex);
//     _cond.wait(uLock, [this]{ return !_queue.empty(); });
//     T msg = std::move(_queue.front());
//     _queue.pop_front();
//     return msg;
// }

// template <typename T>
// void MessageQueue<T>::send(T &&msg)
// {
//     std::lock_guard<std::mutex> lock(_mutex);
//     _queue.emplace_back(std::move(msg));
//     _cond.notify_one();
// }


/* Implementation of class "TrafficLight" */

TrafficLight::TrafficLight()
{
    _currentPhase = TrafficLightPhase::red;
}

void TrafficLight::waitForGreen()
{
    // FP.5b : add the implementation of the method waitForGreen, in which an infinite while-loop
    // runs and repeatedly calls the receive function on the message queue.
    // Once it receives TrafficLightPhase::green, the method returns.
    while (true)
    {
        TrafficLightPhase phase = _messages.receive();
        if (phase == TrafficLightPhase::green)
            return;
    }
}

TrafficLightPhase TrafficLight::getCurrentPhase()
{
    return _currentPhase;
}

void TrafficLight::simulate()
{
    // FP.2b : Finally, the private method cycleThroughPhases should be started in a thread when the public method simulate is called. To do this, use the thread queue in the base class.
    threads.emplace_back(std::thread(&TrafficLight::cycleThroughPhases, this));
}

// virtual function which is executed in a thread
void TrafficLight::cycleThroughPhases()
{
    // FP.2a : Implement the function with an infinite loop that measures the time between two loop cycles
    // and toggles the current phase of the traffic light between red and green and sends an update method
    // to the message queue using move semantics. The cycle duration should be a random value between 4 and 6 seconds.
    // Also, the while-loop should use std::this_thread::sleep_for to wait 1ms between two cycles.

    using namespace std::chrono;

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distMs(4000, 6000);

    int cycleDuration = distMs(gen);
    auto lastSwitch = steady_clock::now();

    while (true)
    {
        std::this_thread::sleep_for(milliseconds(1));

        auto elapsed = duration_cast<milliseconds>(steady_clock::now() - lastSwitch).count();
        if (elapsed >= cycleDuration)
        {
            _currentPhase = (_currentPhase == TrafficLightPhase::red)
                                ? TrafficLightPhase::green
                                : TrafficLightPhase::red;

            _messages.send(std::move(_currentPhase));

            lastSwitch = steady_clock::now();
            cycleDuration = distMs(gen);
        }
    }
}
