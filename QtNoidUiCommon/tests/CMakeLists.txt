cmake_minimum_required(VERSION 3.20)


project(QtNoidUiCommonTests)

# =============================================================================
# Find Required Packages
# =============================================================================
find_package(Qt6 REQUIRED COMPONENTS Test Core Gui)

# set(CMAKE_AUTOMOC ON)


function(create_qt_test test_name)
    add_executable(${test_name}
        ${test_name}.cpp
    )

    target_link_libraries(${test_name}
        Qt6::Test
        Qt6::Core
        Qt6::Gui
        QtNoidCommon
        QtNoidApp
        QtNoidUiCommon
    )

    add_test(NAME ${test_name} COMMAND ${test_name})

    message(STATUS "Created test: ${test_name}")
endfunction()

# =============================================================================
# Tesing QtNoid::UiCommon::Core
# =============================================================================
create_qt_test(test_uicommon_core)

# =============================================================================
# Tesing QtNoid::UiCommon::RecentFiles
# =============================================================================
create_qt_test(test_uicommon_recentfiles)

# =============================================================================
# Tesing QtNoid::UiCommon::FileCopyProgressDlg
# =============================================================================
create_qt_test(test_uicommon_filecopyprogressdlg)

# =============================================================================
# Tesing QtNoid::UiCommon::EmbeddedMdHelpDlg
# =============================================================================
create_qt_test(test_uicommon_embeddedmdhelpdlg)
qt_add_resources(test_uicommon_embeddedmdhelpdlg "TestHelp"
    PREFIX "/TestHelp"
    BASE "${CMAKE_CURRENT_SOURCE_DIR}/resources/Help"
    FILES
        resources/Help/Guide.md
        resources/Help/Other.md
        resources/Help/Image.png
)





