cmake_minimum_required(VERSION 3.21)
project(CoreBasicUsage LANGUAGES CXX)

include("${CMAKE_CURRENT_SOURCE_DIR}/../cmake/QtNoidExample.cmake")

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

# =============================================================================
# Search for QtNoid Installed library
# =============================================================================
find_package(QtNoidCore REQUIRED )
find_package(QtNoidApp REQUIRED )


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
        QtNoid::QtNoidCore
        QtNoid::QtNoidApp
)

qtnoid_install_example(${PROJECT_NAME} QtNoidCore QtNoidCommon QtNoidApp)


# =============================================================================
# Project Docs
# =============================================================================
set(PROJECT_DOCS
    doc/QtNoidCoreBasicUsage.md
)
add_custom_target(${PROJECT_NAME}Docs SOURCES ${PROJECT_DOCS})
