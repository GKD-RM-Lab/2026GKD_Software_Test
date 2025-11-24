cmake_minimum_required (VERSION 4.1.0)
project(SensorPipeline)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED, on)

# set(HOME C:\Users\Lenovo\Desktop\uzi\关于uzi\软件组\cpp_test)
# set(EXECUTABLE_OUTPUT_PATH , )

include_directories(.)

file(GLOB_RECURSE SOURCES "src/*.cpp")

add_executable(Sensor_Pipeline ${SOURCES})  #生成可执行程序

find_package(Threads REQUIRED)
target_link_libraries(Sensor_Pipeline Threads::Threads)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(Sensor_Pipeline PRIVATE -g)
endif()
