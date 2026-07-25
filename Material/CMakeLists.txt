cmake_minimum_required(VERSION 3.10)
project(AdvancedSwitchUltimate)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt5 COMPONENTS Core Widgets Multimedia REQUIRED)

add_executable(AdvancedSwitchUltimate 
    main.cpp 
    AdvancedSwitch.cpp 
    AdvancedSwitch.h
)

target_link_libraries(AdvancedSwitchUltimate 
    Qt5::Core 
    Qt5::Widgets
    Qt5::Multimedia
)

# Для Android вибрации (опционально)
if(ANDROID)
    find_package(Qt5 AndroidExtras REQUIRED)
    target_link_libraries(AdvancedSwitchUltimate Qt5::AndroidExtras)
endif()