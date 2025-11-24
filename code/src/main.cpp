#include <iostream>
#include <thread>
#include <chrono>
#include <memory>
#include "SensorPipeline.h"
#include "tasks/TaskFilter.h"
#include "tasks/TaskGain.h"

int main()
{
    std::cout<< "============Test============"<<std::endl;

    SensorPipeline pipeline;
    pipe.start();
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    return 0;
}
