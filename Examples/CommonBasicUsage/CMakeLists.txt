cmake_minimum_required(VERSION 3.21)
project(CommonBasicUsage LANGUAGES CXX)

include("${CMAKE_CURRENT_SOURCE_DIR}/../cmake/QtNoidExample.cmake")

find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets)

# =============================================================================
# Search for QtNoid Installed library
# =============================================================================
find_package(QtNoidCommon REQUIRED)
find_package(QtNoidApp REQUIRED)
find_package(QtNoidUiCommon REQUIRED)


qt_standard_project_setup()

qt_add_executable(${PROJECT_NAME}
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        Qt::Widgets
        QtNoid::QtNoidCommon
        QtNoid::QtNoidApp
        QtNoid::QtNoidUiCommon
)

qtnoid_install_example(${PROJECT_NAME} QtNoidCommon QtNoidApp QtNoidUiCommon)


# =============================================================================
# Project Docs
# =============================================================================
set(PROJECT_DOCS
    doc/QtNoidCommonBasicUsage.md
)
add_custom_target(${PROJECT_NAME}Docs SOURCES ${PROJECT_DOCS})
