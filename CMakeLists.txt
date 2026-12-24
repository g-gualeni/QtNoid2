cmake_minimum_required(VERSION 3.21)

set(CMAKE_OSX_DEPLOYMENT_TARGET "14.4" CACHE STRING "Minimum macOS version")

project(QtNoid
    VERSION 2.3.0
    DESCRIPTION "${PROJECT_NAME} - Modular Qt Library version 2"
    LANGUAGES CXX
)
set(LEGAL_COPYRIGHT "(C) 2025-2027 Gianbattista Gualeni")

# =============================================================================
# Build Options
# =============================================================================
option(BUILD_CORE "Build QtNoidCore library" ON)
option(BUILD_COMMON "Build QtNoidCommon library" ON)
option(BUILD_APP "Build QtNoidApp library" ON)
option(BUILD_UICOMMON "Build QtNoidUiCommon library" ON)
option(BUILD_JSON "Build QtNoidJson library" ON)
option(BUILD_TESTS "Build tests" ON)

option(BUILD_EXAMPLES "Build examples" OFF)
option(BUILD_SPIKES "Add the Spikes folder to the project" ON)

option(INSTALL_EXAMPLES "Installs and deploy examples after release build" OFF)
option(INSTALL_EXTLIBS_TO_RELEASE "Copy the installed library into the Releases/<version>_Lib_<OS> folder" OFF)





# =============================================================================
# Installation Configuration
# =============================================================================
# You can overwrite the command line
set(LIB_INSTALL_PATH "${CMAKE_SOURCE_DIR}/../ExtLibs/QtNoid2")
if(NOT DEFINED CMAKE_INSTALL_PREFIX OR CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    set(CMAKE_INSTALL_PREFIX "${LIB_INSTALL_PATH}" CACHE PATH "Installation directory" FORCE)
endif()


# =============================================================================
# Compiler Configuration
# =============================================================================
# Imposta lo standard C++
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)



find_package(Qt6 REQUIRED COMPONENTS
    Core
    Widgets
)

# =============================================================================
# Release Folder Naming
# =============================================================================
# Outer folder keeps the full build identity (Qt version/toolchain/arch),
# e.g. QtNoid_2_2_0_Win_Qt_6_12_1_llvm_mingw_64_bit - this is needed to keep
# artifacts from different Qt kits/toolchains from clobbering each other
# during development. Inside it, Lib/ and Examples/ are simple, stable
# subfolder names for the final artifacts.
set(_qtnoid_version "${PROJECT_VERSION_MAJOR}_${PROJECT_VERSION_MINOR}_${PROJECT_VERSION_PATCH}")

if(WIN32)
    set(_os_label "Win")
elseif(APPLE)
    set(_os_label "macOS")
elseif(UNIX)
    set(_os_label "Linux")
else()
    set(_os_label "${CMAKE_SYSTEM_NAME}")
endif()

string(REPLACE "." "_" _qt_version "${Qt6_VERSION}")

if(CMAKE_CXX_COMPILER MATCHES "llvm-mingw")
    set(_toolchain_label "llvm_mingw")
elseif(MINGW)
    set(_toolchain_label "mingw")
elseif(MSVC)
    set(_toolchain_label "msvc")
elseif(APPLE)
    set(_toolchain_label "clang")
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    set(_toolchain_label "gcc")
else()
    set(_toolchain_label "${CMAKE_CXX_COMPILER_ID}")
endif()

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(_arch_label "64_bit")
else()
    set(_arch_label "32_bit")
endif()

set(QTNOID_RELEASE_BASE_PATH "${CMAKE_SOURCE_DIR}/Releases/QtNoid_${_qtnoid_version}_${_os_label}_Qt_${_qt_version}_${_toolchain_label}_${_arch_label}")
set(QTNOID_RELEASE_LIB_PATH "${QTNOID_RELEASE_BASE_PATH}/QtNoid_${_qtnoid_version}_Lib_${_os_label}")
set(QTNOID_RELEASE_EXAMPLES_PATH "${QTNOID_RELEASE_BASE_PATH}/QtNoid_${_qtnoid_version}_Examples_${_os_label}")

message(STATUS "QtNoid release base folder: ${QTNOID_RELEASE_BASE_PATH}")
message(STATUS "QtNoid library release folder: ${QTNOID_RELEASE_LIB_PATH}")
message(STATUS "QtNoid examples release folder: ${QTNOID_RELEASE_EXAMPLES_PATH}")

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

# =============================================================================
# Add Subdirectories
# =============================================================================
if(BUILD_CORE)
    add_subdirectory(QtNoidCore)
endif()

if(BUILD_COMMON)
    add_subdirectory(QtNoidCommon)
endif()

if(BUILD_APP)
    add_subdirectory(QtNoidApp)
endif()

if(BUILD_UICOMMON)
    add_subdirectory(QtNoidUiCommon)
endif()

if(BUILD_JSON)
    add_subdirectory(QtNoidJson)
endif()

if(BUILD_EXAMPLES)
    add_subdirectory(Examples)
endif()

if(BUILD_SPIKES)
    add_subdirectory(spikes/TestOpenFolder)
endif()

# =============================================================================
# Copy the installed library into the release folder
# =============================================================================
if(INSTALL_EXTLIBS_TO_RELEASE)
    install(CODE "
        message(STATUS \"Copying installed library from ${CMAKE_INSTALL_PREFIX} to ${QTNOID_RELEASE_LIB_PATH}/QtNoid2\")
        file(COPY \"${CMAKE_INSTALL_PREFIX}\" DESTINATION \"${QTNOID_RELEASE_LIB_PATH}\")
    ")
endif()

# =============================================================================
# Package Configuration
# =============================================================================
include(CMakePackageConfigHelpers)


# =============================================================================
# Project Docs
# =============================================================================
set(PROJECT_DOCS
    ReleaseNotes.txt
    README.md
    DEVELOPMENT.md
    BUILD-INSTRUCTIONS.md
    CLOC-REPORT.md
    CLOC-Report.bat
    LICENSE
    UserStories/QtNoid2.odp
    UserStories/QtNoidCore_UserStories.odp
    UserStories/QtNoidCommon_UserStories.odp
    UserStories/QtNoidApp_UserStories.odp
)
add_custom_target(${PROJECT_NAME}Docs SOURCES ${PROJECT_DOCS})

