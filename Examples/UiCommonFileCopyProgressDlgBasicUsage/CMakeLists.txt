cmake_minimum_required(VERSION 3.21)
project(UiCommonFileCopyProgressDlgBasicUsage LANGUAGES CXX)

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

set_target_properties(UiCommonFileCopyProgressDlgBasicUsage PROPERTIES AUTORCC ON)

target_sources(UiCommonFileCopyProgressDlgBasicUsage
    PRIVATE
        resources/UiCommonFileCopyProgressDlgBasicUsage.qrc
)

# Get all files under /resources/Help (User Guide and its images)
file(GLOB_RECURSE HELP_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/resources/Help/*"
)

qt6_add_resources(${PROJECT_NAME} "Help"
    PREFIX "/Help"
    BASE "${CMAKE_CURRENT_SOURCE_DIR}/resources/Help"
    FILES ${HELP_FILES}
)

target_compile_definitions(${PROJECT_NAME}
    PRIVATE
        SOURCE_FILES_PATH="${CMAKE_CURRENT_SOURCE_DIR}"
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
    doc/QtNoidUiCommonFileCopyProgressDlgBasicUsage.md
)
add_custom_target(${PROJECT_NAME}Docs SOURCES ${PROJECT_DOCS})
