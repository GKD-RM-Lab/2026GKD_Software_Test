#include <iostream>
#include <thread>
#include <chrono>
#include <memory>
#include "SensorPipeline.h"
#include "tasks/TaskFilter.h"
#include "tasks/TaskGain.h"

int main()
{
    std::cout << "=============================" << std::endl;
    SensorPipeline pipeline;
    pipeline.start();
    while (pipeline.isRunning()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        // static auto last_status_time = std::chrono::steady_clock::now();
        // auto now = std::chrono::steady_clock::now();
        // if (std::chrono::duration_cast<std::chrono::seconds>(now - last_status_time).count() >= 30) {
        //     std::cout << "\n[自动状态检查]" << std::endl;
        //     pipeline.ShowStatus();
        //     last_status_time = now;
        // }
    }    
    std::this_thread::sleep_for(std::chrono::milliseconds(100)); 
    std::cout << "程序正常退出" << std::endl;
    return 0;
}
