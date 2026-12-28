

# Example Installation folder, aligned with the final release folder
# (QTNOID_RELEASE_EXAMPLES_PATH is computed once in the top-level
# CMakeLists.txt), e.g. QtNoid_2_2_0_Examples_Win/Bin
set(EXAMPLES_INSTALL_PATH
    "${QTNOID_RELEASE_EXAMPLES_PATH}/Bin"
    CACHE PATH "Common install folder for all Examples" FORCE
)

message(STATUS "Examples install path: ${EXAMPLES_INSTALL_PATH}")

add_subdirectory(CoreBasicUsage)
add_subdirectory(CommonBasicUsage)
add_subdirectory(CommonTextBasicUsage)
add_subdirectory(AppCoreBasicUsage)
add_subdirectory(AppParameterBasicUsage)
add_subdirectory(AppParametersPageBasicUsage)
add_subdirectory(AppParametersPageBenchmark)
add_subdirectory(JsonYamlToJsonTestSuite)
add_subdirectory(UiCommonConfigDlgRunner)
add_subdirectory(UiCommonFileCopyProgressDlgBasicUsage)
