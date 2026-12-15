# Common setup for all the examples, inside QtNoid or standalone.
# Include it after project()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

# Where QtNoid2 libraries are installed
set(QTNOID_INSTALL_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../ExtLibs/QtNoid2"
    CACHE PATH "Folder where QtNoid2 is installed")
list(APPEND CMAKE_PREFIX_PATH "${QTNOID_INSTALL_DIR}")


# Release only: does nothing unless INSTALL_EXAMPLES is ON in the main project
# Usage: qtnoid_install_example(<target> <QtNoid libs, transitive ones included>)
function(qtnoid_install_example target)
    if(NOT INSTALL_EXAMPLES)
        return()
    endif()

    install(TARGETS ${target}
        BUNDLE  DESTINATION "${EXAMPLES_INSTALL_PATH}"
        RUNTIME DESTINATION "${EXAMPLES_INSTALL_PATH}"
    )

    foreach(lib ${ARGN})
        if(APPLE)
            install(FILES $<TARGET_FILE:QtNoid::${lib}>
                DESTINATION "${EXAMPLES_INSTALL_PATH}/${target}.app/Contents/Frameworks"
                RENAME "lib${lib}.2.dylib")
        else()
            install(FILES $<TARGET_FILE:QtNoid::${lib}>
                DESTINATION "${EXAMPLES_INSTALL_PATH}")
        endif()
    endforeach()

    qt_generate_deploy_app_script(
        TARGET ${target}
        OUTPUT_SCRIPT deploy_script
        NO_UNSUPPORTED_PLATFORM_ERROR
    )
    install(CODE "set(QT_DEPLOY_PREFIX \"${EXAMPLES_INSTALL_PATH}\")")
    install(CODE "set(QT_DEPLOY_BIN_DIR \".\")")
    install(SCRIPT ${deploy_script})
endfunction()

