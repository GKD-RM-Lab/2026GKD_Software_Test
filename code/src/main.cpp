#include <iostream>
#include <thread>
#include <chrono>

int main()
{
    std::cout<<"=== 启动 ==="<<std::endl;

    std::cout<<"启动测试线程"<<std::endl;
    std::thread test_thread ([](){
        for(int i=1;i<=3;i++) {
            std::cout<< "线程运行："<<i<<"/3"<<std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
    });

    test_thread.join();
    std::cout<<"基础测试完成"<<std::endl;
    
    return 0;
}
