cmake_minimum_required(VERSION 3.12)
project(qrdecode)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(ZBAR REQUIRED zbar)
pkg_check_modules(OPENCV REQUIRED opencv4)

include_directories(${ZBAR_INCLUDE_DIRS} ${OPENCV_INCLUDE_DIRS})
link_directories(${ZBAR_LIBRARY_DIRS} ${OPENCV_LIBRARY_DIRS})

add_executable(qrdecode
    src/main.cpp
    src/decoder.cpp
)

target_link_libraries(qrdecode ${ZBAR_LIBRARIES} ${OPENCV_LIBRARIES})
