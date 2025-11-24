#pragma once
#include "SensorTaskBase.h"

class TaskFilter : public SensorTaskBase {
    public :
        TaskFilter(int key) ;
        virtual void run() override ;
        virtual void callback(int msg) override ;
};