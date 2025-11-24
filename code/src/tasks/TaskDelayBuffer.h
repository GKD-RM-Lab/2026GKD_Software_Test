#pragma once
#include "SensorTaskBase.h"
#include <chrono>

class TaskDelayBuffer : public SensorTaskBase {
    public:
        TaskDelayBuffer(int key);
        void run() override;
        void callback(int msg) override;
};