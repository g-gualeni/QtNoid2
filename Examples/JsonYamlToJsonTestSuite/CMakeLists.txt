cmake_minimum_required(VERSION 3.21)
project(JsonYamlToJsonTestSuite LANGUAGES CXX)

include("${CMAKE_CURRENT_SOURCE_DIR}/../cmake/QtNoidExample.cmake")

find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets)

# =============================================================================
# Search for QtNoid Installed library
# =============================================================================
find_package(QtNoidCommon REQUIRED)
find_package(QtNoidJson REQUIRED)
find_package(QtNoidApp REQUIRED)
find_package(QtNoidUiCommon REQUIRED)


qt_standard_project_setup()

qt_add_executable(${PROJECT_NAME}
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    foldercombobox.cpp
    foldercombobox.h
    frmsavedataset.cpp
    frmsavedataset.h
    frmsavedataset.ui
    frmnewdataset.cpp
    frmnewdataset.h
    frmnewdataset.ui
    frmmanageprojectresources.cpp
    frmmanageprojectresources.h
    frmmanageprojectresources.ui
    dlgfilediff.cpp
    dlgfilediff.h
    testdatacollections.cpp
    testdatacollections.h
    copyprogressdialog.cpp
    copyprogressdialog.h
    frmdisplaymdfile.cpp
    frmdisplaymdfile.h
    frmdisplaymdfile.ui
    resources/JsonYamlToJsonTestSuite.qrc
)

# Get all files under /resources/TestData,
file(GLOB_RECURSE TESTDATA_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/resources/TestData/*"
)

qt6_add_resources(${PROJECT_NAME} "TestData"
    PREFIX "/TestData"
    BASE "${CMAKE_CURRENT_SOURCE_DIR}/resources/TestData"
    FILES ${TESTDATA_FILES}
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
        Qt::Core
        Qt::Widgets
        QtNoid::QtNoidCommon
        QtNoid::QtNoidApp
        QtNoid::QtNoidJson
        QtNoid::QtNoidUiCommon
)

qtnoid_install_example(${PROJECT_NAME} QtNoidCommon QtNoidApp QtNoidJson QtNoidUiCommon)


# =============================================================================
# Project Docs
# =============================================================================
set(PROJECT_DOCS
    doc/QtNoidJsonYamlToJsonTestSuite.md
)
add_custom_target(${PROJECT_NAME}Docs SOURCES ${PROJECT_DOCS})
