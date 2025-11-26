#include "SensorPipeline.h"
#include <sstream>
SensorPipeline::SensorPipeline() {
    std::cout<< "SensorPipeline: Constructor called" << std::endl;
}
SensorPipeline::~SensorPipeline() {
    stop();
}
void SensorPipeline::start(){
    if(running_) {
        std::cout<< "SensorPipeline: Already running" <<std::endl;
        return ;
    }    
    running_=true;
    output_monitor_thread_ = std::thread (&SensorPipeline::monitorOutput , this);
    input_handler_thread_=std::thread(&SensorPipeline::HandleInput , this);
    std::cout<< "SensorPipeline : Started successfully" <<std::endl;
}
void SensorPipeline::stop() {
 //   std::cout<<running_<<std::endl;
  //  if(!running_) return;
    running_=false;
    std::cout<<std::endl;
    {
     std::lock_guard<std::mutex> lock(task_mutex_) ;
        for(auto& task:tasks_) {
            task->stop();
        }
    }
    if(input_handler_thread_.joinable()) {
        input_handler_thread_.join();
    }
    if(output_monitor_thread_.joinable()) {
        output_monitor_thread_.join();
    }
    {
        std::lock_guard<std::mutex> lock(task_mutex_) ;
        tasks_.clear();
        buffers_.clear();
    }
}
void SensorPipeline::addTask(std::unique_ptr<SensorTaskBase> task) {
    std::lock_guard<std::mutex> lock(task_mutex_) ;
    if(!task) {
        std::cout<<"SensorPipeline: Cannot add null task" <<std::endl;
        return ;
    }
    int task_key=task->GetKey();
    for(const auto& existing_task :tasks_) {
        if(existing_task->GetKey() == task_key) {
            std::cout<<"SensorPipeline : Task with key" <<task_key <<"already exists" <<std::endl;
            return ;
        }
    }
    buffers_.emplace_back(0);
    std::atomic <int> *p_in = &buffers_.back();
    std::atomic <int> *p_out= nullptr;
    if(tasks_.empty()) {
        p_out = &out_;
    }
    else {
        p_out = &buffers_[buffers_.size()-2];
    }
    task->start(p_in,p_out);
    tasks_.push_back(std::move(task));
    
}
void SensorPipeline::monitorOutput() {
    std::cout<< "SensorPipeline: Output monitor thread started" <<std::endl;
    while(running_) {
        int value=out_.load();
        if(value!=0) {
            std::lock_guard<std::mutex> lock(task_mutex_);
            std::stringstream ss;
            ss << "=== OUTPUT:" << value << " ==="<<std::endl;
            std::cout << ss.str();
            out_.store(0);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}
void SensorPipeline::HandleInput() {
    std::cout<< "SensorPipeline: Input Handler thread started" <<std::endl;
    std::string command;
    while(running_) {
        if(!std::getline(std::cin,command)) {
            std::cout<<"no command!"<<std::endl;
            break;
        }
        if(command == "quit" ||command == "exit") {
            std::cout<< "Exiting...."<<std::endl;
            running_=false;
            break;
        }
        else if(command == "help") {
            ShowHelp();
        }
        else if(command.substr(0,4) == "add ") {
            HandleAddCommand(command);
        }
        else if(command == "pop") {
            removeLastTask ();
        }
        else if(command.substr(0,9) == "callback ") {
            HandleCallbackCommand(command);
        }
        else if(command == "status") {
            ShowStatus();
        }
        else if(!command.empty()) {
            std::cout <<"Unkown command: "<<command <<std::endl;
        }
    }
//    std::cout<<"SensorPipeline: Input handler thread stopped" <<std::endl;
}
void SensorPipeline::ShowHelp() {
    std::cout<<"add {key} {type}"<<std::endl;
    std::cout<<"pop"<<std::endl;
    std::cout<<"callback {key} {msg}"<<std::endl;
    std::cout<<"status"<<std::endl;
    std::cout<<"help"<<std::endl;
    std::cout<<"quit"<<std::endl;
}

void SensorPipeline::HandleAddCommand(const std::string& command) {
    std::istringstream iss(command.substr(4));
    int key;
    std::string type;
    iss>>key;
    iss>>type;
    if(iss.fail()) {
        std::cout<<"Invalid add command."<<std::endl;
        return ;
    }
    std::unique_ptr<SensorTaskBase> task;
    if(type == "filter") {
        task=std::make_unique<TaskFilter>(key);
    }
    else if(type == "gain") {
        task=std::make_unique<TaskGain>(key);
    }
     else if(type == "delay") {
        task=std::make_unique<TaskDelayBuffer>(key);
    }
    else {
        std::cout<<"Unkown task type"<<std::endl;
        return ;
    }
    addTask(std::move(task));
}
void SensorPipeline::HandleCallbackCommand(const std::string& command) {
    std::istringstream iss(command.substr(9));
    int key,msg;
    iss>>key>>msg;
    if(iss.fail()) {
        std::cout<<"Invalid callback command."<<std::endl;
        return;
    }
    triggerCallback(key,msg);
}
void SensorPipeline::ShowStatus() {
    std::lock_guard<std::mutex> lock(task_mutex_);
    std::cout << "\n=== Pipeline Status ===" << std::endl;
    std::cout << "Running: " << (running_ ? "Yes" : "No") << std::endl;
    std::cout << "Tasks: " << tasks_.size() << std::endl;
    std::cout << "Buffers: " << buffers_.size() << std::endl;
    if (!tasks_.empty()) {
        std::cout << "Task list (last -> first):" << std::endl;
        for (int i=tasks_.size()-1;i>=0;i--) {
            std::cout<<i<<std::endl;
            std::cout << "  [" << i << "] Key: " << tasks_[i]->GetKey() 
                      << ", Running: " << (tasks_[i]->isRunning() ? "Yes" : "No") << std::endl;
        }
    }
    std::cout<<"====================================\n"<<std::endl;
}
void SensorPipeline::triggerCallback(int key,int msg) {
    std::lock_guard<std::mutex> lock(task_mutex_);

    for(auto& task : tasks_) {
        if(task->GetKey() == key) {
            task->callback(msg);
            return ;
        }
    }
    std::cout<<"Not Found"<<std::endl;
}
void SensorPipeline::removeLastTask(){
    std::lock_guard<std::mutex> lock(task_mutex_);
    if(tasks_.empty()) {
        std::cout<<"SensorPipeline:No tasks to remove" <<std::endl;
        return ;
    }
    tasks_.back() ->stop();
    int removed_key = tasks_.back()->GetKey();
    tasks_.pop_back();
    if( !buffers_.empty()) {
        buffers_.pop_back();
    }
}