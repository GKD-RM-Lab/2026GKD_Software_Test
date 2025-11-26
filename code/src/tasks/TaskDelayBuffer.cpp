#include "TaskDelayBuffer.h"
#include <iostream>
#include <thread>
#include <chrono>

TaskDelayBuffer::TaskDelayBuffer(int key) : SensorTaskBase (key) {
}
void TaskDelayBuffer::run() {
    while(running_) {
        if(p_in_&&p_out_) {
            int input=p_in_->load();
            if(input!=0) {
                int temp = input;
                if(p_out_->load() != 0) {
                    std::this_thread::sleep_for(std::chrono::milliseconds(1));
                    continue;  // 跳过本次处理
                }
                p_out_->store(temp);
                LogWrite("Dalay",temp);
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
                int delayed_value = temp+1;
                if(p_out_->load() != 0) {
                    std::this_thread::sleep_for(std::chrono::milliseconds(1));
                    continue;  // 跳过本次处理
                }
                p_out_->store(delayed_value);
                p_in_->store(0);
                LogWrite("Dalay",delayed_value);
            }
            
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

void TaskDelayBuffer::callback(int msg) {
    if(p_in_) {
        p_in_->store(msg);
    }
}