#include "TaskFilter.h"
TaskFilter::TaskFilter(int key) :SensorTaskBase(key) {}
void TaskFilter::run(){
    while(running_) {
        if(p_in_ && p_out_) {
            int input = p_in_->load();
            if(input!=0) {
             //   std::cout<<input<<std::endl;
                int output=input+1;
                if(p_out_->load() != 0) {
                    std::this_thread::sleep_for(std::chrono::milliseconds(1));
                    continue;  // 跳过本次处理
                }
                p_in_->store(0);
                p_out_->store(output);
                LogWrite("Filter",output);
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}
void TaskFilter::callback(int msg) {
   if(p_in_)
        p_in_->store(msg);
}