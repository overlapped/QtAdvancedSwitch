cmake_minimum_required(VERSION 3.10)
project(AdvancedSwitchExample)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Измерение покрытия кода (gcov/lcov)
option(BUILD_COVERAGE "Включить измерение покрытия кода (gcov/lcov)" OFF)

if(BUILD_COVERAGE)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --coverage -g -O0")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} --coverage")
    message(STATUS "BUILD_COVERAGE включён — флаги --coverage добавлены")
endif()

find_package(Qt5 COMPONENTS Core Widgets Multimedia REQUIRED)

add_executable(AdvancedSwitchExample 
    main.cpp 
    AdvancedSwitch.cpp 
    AdvancedSwitch.h
    SwitchDragHandler.cpp
    SwitchDragHandler.hpp
)

target_link_libraries(AdvancedSwitchExample 
    Qt5::Core 
    Qt5::Widgets
    Qt5::Multimedia
)

# Для Android вибрации (опционально)
if(ANDROID)
    find_package(Qt5 AndroidExtras REQUIRED)
    target_link_libraries(AdvancedSwitchExample Qt5::AndroidExtras)
endif()

# Модульные тесты (Qt Test)
option(BUILD_TESTING "Собрать модульные тесты" ON)

if(BUILD_TESTING)
    enable_testing()

    # Тесты используют тот же major-релиз Qt, что и основное приложение.
    if(TARGET Qt6::Core)
        set(ADVANCED_SWITCH_QT_PACKAGE Qt6)
    else()
        set(ADVANCED_SWITCH_QT_PACKAGE Qt5)
    endif()

    find_package(${ADVANCED_SWITCH_QT_PACKAGE} COMPONENTS Test REQUIRED)

    add_executable(BasicSwitchTest
        tests/BasicSwitchTest.cpp
        AdvancedSwitch.cpp
        AdvancedSwitch.h
        SwitchDragHandler.cpp
        SwitchDragHandler.hpp
    )
    target_include_directories(BasicSwitchTest PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    target_link_libraries(BasicSwitchTest PRIVATE
        ${ADVANCED_SWITCH_QT_PACKAGE}::Core
        ${ADVANCED_SWITCH_QT_PACKAGE}::Widgets
        ${ADVANCED_SWITCH_QT_PACKAGE}::Multimedia
        ${ADVANCED_SWITCH_QT_PACKAGE}::Test
    )
    add_test(NAME BasicSwitchTest COMMAND BasicSwitchTest)
    set_tests_properties(BasicSwitchTest PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
    )

    add_executable(MaterialSwitchTest
        tests/MaterialSwitchTest.cpp
        Material/AdvancedSwitch.cpp
        Material/AdvancedSwitch.h
        MaterialColorConstants.hpp
    )
    target_include_directories(MaterialSwitchTest PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/Material
    )
    target_link_libraries(MaterialSwitchTest PRIVATE
        ${ADVANCED_SWITCH_QT_PACKAGE}::Core
        ${ADVANCED_SWITCH_QT_PACKAGE}::Widgets
        ${ADVANCED_SWITCH_QT_PACKAGE}::Multimedia
        ${ADVANCED_SWITCH_QT_PACKAGE}::Test
    )
    add_test(NAME MaterialSwitchTest COMMAND MaterialSwitchTest)
    set_tests_properties(MaterialSwitchTest PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
    )

    # Тесты делегата таблицы (использует AdvancedSwitch из Material/)
    add_executable(TableViewDelegateTest
        tests/TableViewDelegateTest.cpp
        TableView/AdvancedTableSwitchDelegate.cpp
        TableView/AdvancedTableSwitchDelegate.h
        Material/AdvancedSwitch.cpp
        Material/AdvancedSwitch.h
        MaterialColorConstants.hpp
    )
    target_include_directories(TableViewDelegateTest PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/Material
        ${CMAKE_CURRENT_SOURCE_DIR}/TableView
        ${CMAKE_CURRENT_SOURCE_DIR}
    )
    target_link_libraries(TableViewDelegateTest PRIVATE
        ${ADVANCED_SWITCH_QT_PACKAGE}::Core
        ${ADVANCED_SWITCH_QT_PACKAGE}::Widgets
        ${ADVANCED_SWITCH_QT_PACKAGE}::Multimedia
        ${ADVANCED_SWITCH_QT_PACKAGE}::Test
    )
    add_test(NAME TableViewDelegateTest COMMAND TableViewDelegateTest)
    set_tests_properties(TableViewDelegateTest PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
    )
endif()

# Документация (Doxygen)
find_package(Doxygen QUIET)

if(DOXYGEN_FOUND)
    set(ADVANCED_SWITCH_DOC_FILES
        ${CMAKE_CURRENT_SOURCE_DIR}/AdvancedSwitch.h
        ${CMAKE_CURRENT_SOURCE_DIR}/AdvancedSwitch.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/Material/AdvancedSwitch.h
        ${CMAKE_CURRENT_SOURCE_DIR}/Material/AdvancedSwitch.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/TableView/AdvancedTableSwitchDelegate.h
        ${CMAKE_CURRENT_SOURCE_DIR}/TableView/AdvancedTableSwitchDelegate.cpp
    )

    # CONFIG_FILE появился в doxygen_add_docs начиная с CMake 3.13.
    if(CMAKE_VERSION VERSION_GREATER_EQUAL 3.13)
        doxygen_add_docs(docs
            ${ADVANCED_SWITCH_DOC_FILES}
            CONFIG_FILE ${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile
            COMMENT "Генерация Doxygen-документации"
        )
    else()
        add_custom_target(docs
            COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile
            WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
            COMMENT "Генерация Doxygen-документации"
            VERBATIM
        )
    endif()
else()
    message(STATUS "Doxygen не найден — цель docs недоступна")
endif()