#pragma once

namespace engine
{
class Timer {
public:
    
    Timer(float delayTime) : currentTime(0), delay(delayTime)
    {
    }

    void update(float deltaTime) {
        if (currentTime > 0) {
            currentTime -= deltaTime;
        }
    }

    bool hasElapsed() const {
        return currentTime <= 0;
    }

    void reset() {
        currentTime = delay;
    }

    void reset(float newDelay) {
        delay = newDelay;
        currentTime = delay;
    }
private:
    float currentTime;
    float delay;
};

}