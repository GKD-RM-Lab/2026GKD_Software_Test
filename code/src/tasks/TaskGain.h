#pragma once 
#include "SensorTaskBase.h"
#include <atomic>
class TaskGain : public SensorTaskBase {
    private:
        std::atomic<int> k_;
    public:
        TaskGain(int key);
        void run() override;
        void callback(int msg) override;
        int GetGain() const {
            return k_.load();
        }
};