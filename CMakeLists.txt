cmake_minimum_required(VERSION 3.16)
project(UniversalMediaDownloader VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

set(APP_SOURCES main.cpp resources.qrc)

if(WIN32)
    list(APPEND APP_SOURCES app_icon.rc)
    qt_add_executable(UniversalMediaDownloader WIN32 ${APP_SOURCES})
    target_link_libraries(UniversalMediaDownloader PRIVATE Qt6::Widgets Qt6::Network winmm)
else()
    qt_add_executable(UniversalMediaDownloader ${APP_SOURCES})
    target_link_libraries(UniversalMediaDownloader PRIVATE Qt6::Widgets Qt6::Network)
endif()

include(GNUInstallDirs)

install(TARGETS UniversalMediaDownloader
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
