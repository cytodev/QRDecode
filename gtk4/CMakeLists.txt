cmake_minimum_required(VERSION 3.10)
project(qrdecode-gtk)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK4 REQUIRED gtk4)
pkg_check_modules(ZBAR REQUIRED zbar)
pkg_check_modules(OPENCV REQUIRED opencv4)

include_directories(${GTK4_INCLUDE_DIRS} ${ZBAR_INCLUDE_DIRS} ${OPENCV_INCLUDE_DIRS})
link_directories(${GTK4_LIBRARY_DIRS} ${ZBAR_LIBRARY_DIRS} ${OPENCV_LIBRARY_DIRS})

add_executable(qrdecode-gtk
    src/main.cpp
    src/window.cpp
    src/decoder.cpp
)

target_link_libraries(qrdecode-gtk ${GTK4_LIBRARIES} ${ZBAR_LIBRARIES} ${OPENCV_LIBRARIES})

install(TARGETS qrdecode-gtk DESTINATION bin)
install(FILES qrdecode-gtk.desktop DESTINATION share/applications)
install(FILES icons/qrdecode.svg DESTINATION share/icons/hicolor/scalable/apps)
install(FILES icons/qrdecode-256.png DESTINATION share/icons/hicolor/256x256/apps RENAME qrdecode.png)
install(FILES icons/qrdecode-128.png DESTINATION share/icons/hicolor/128x128/apps RENAME qrdecode.png)
install(FILES icons/qrdecode-48.png DESTINATION share/icons/hicolor/48x48/apps RENAME qrdecode.png)
