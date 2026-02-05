cmake_minimum_required(VERSION 3.12)
project(qrdecode)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

add_executable(qrdecode src/qrdecode.cpp)
target_link_libraries(qrdecode PRIVATE ${OpenCV_LIBS})
