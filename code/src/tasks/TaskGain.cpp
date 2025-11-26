#include "TaskGain.h"
#include <iostream>
#include <thread>
#include <chrono>

TaskGain::TaskGain(int key) : SensorTaskBase(key) ,k_(1) {
}
void TaskGain::run () {
//    std::cout<<"Gain-" <<key_ <<": Thread started" <<std::endl;
    while (running_) {
        if(p_in_ &&p_out_) {
            int input=p_in_->load();
            if(input!=0) {
                int current_gain=k_.load();
                int result=input * current_gain;
                if(p_out_->load() != 0) {
                    std::this_thread::sleep_for(std::chrono::milliseconds(1));
                    continue;  // 跳过本次处理
                }
                p_in_->store(0);
                p_out_->store(result);
                LogWrite("Gain",result);
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}
void TaskGain::callback(int msg) {
    k_.store(msg);
    if(p_in_) {
        p_in_->store(1);
    }
}
