#pragma once
#include <atomic>
#include <thread>
#include <iostream>
#include <string>
#include <mutex>
#include <sstream>
class SensorTaskBase {
    protected : 
        int key_;
        std::atomic<bool> running_;
        std::thread thread_;
        std::atomic<int>* p_in_;
        std::atomic<int>* p_out_;
    public : 
        SensorTaskBase(int key) :key_(key) , running_(false),p_in_(nullptr),p_out_(nullptr) {};
        virtual ~SensorTaskBase() {   
            stop();
        }
        virtual void run()= 0 ;
        virtual void callback(int msg) = 0;
        virtual void stop() {
            running_ = false;
            if(thread_.joinable()) {
                thread_.join();
            }
        }
        virtual void start(std::atomic<int>*in,std::atomic<int>*out) {
            p_in_ = in;
            p_out_ = out;
            running_= true;
            thread_ = std:: thread(&SensorTaskBase::run , this); //开一个线程对这一个类执行run
        }
        int GetKey() {
            return key_;
        }
        bool isRunning() {
            return running_;
        }
    protected :
        void LogWrite(const std::string &kind,int val) {
            static std::mutex log_mutex;  // 使用静态局部变量
            std::lock_guard<std::mutex> lock(log_mutex);
            std::stringstream ss;
            ss << kind << "-" << GetKey() << ":" << val;
            std::cout << ss.str() << std::endl;
        }
};