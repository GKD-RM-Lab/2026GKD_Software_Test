#pragma once
#include <vector>
#include <deque>
#include <memory>
#include <atomic>
#include <thread>
#include <mutex>
#include <iostream>
#include <string>
#include "tasks/SensorTaskBase.h"
#include "tasks/TaskFilter.h"
#include "tasks/TaskGain.h"
#include "tasks/TaskDelayBuffer.h"
class SensorPipeline {
    private:
        std::vector<std::unique_ptr<SensorTaskBase>> tasks_;  //任务
        std::deque<std::atomic<int>> buffers_;  //流水线
        std::atomic<int> out_{0} ;   //输出
        std::thread output_monitor_thread_; //监控输出
        std::thread input_handler_thread_; //处理输入
        std::atomic<bool> running_{false}; //运行标志
        std::mutex task_mutex_;  //锁 防止多个修改
        void ShowHelp();
        void HandleAddCommand(const std::string& command);
        void HandleCallbackCommand(const std::string& command);
    public :
        SensorPipeline();
        ~SensorPipeline() ;
        void start();
        void stop();
        void addTask(std::unique_ptr<SensorTaskBase>task);
        void removeLastTask();  // 删除最后一个任务
        void triggerCallback(int key,int msg) ;//触发任务回调函数
        void monitorOutput();
        void HandleInput();
        bool isRunning() const {
            return running_;
        }
        size_t getTaskCount() const {
            return tasks_.size();
        }
        void ShowStatus();
};