cmake_minimum_required(VERSION 3.19)

project(GrainEngine
    VERSION 0.1.0
    DESCRIPTION "Granular Synthesis VST3 Plugin inspired by The Mangle"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# VST3 SDK path - adjust this to your SDK location
set(SMTG_VST3_SDK_PATH "${CMAKE_CURRENT_SOURCE_DIR}/vst3sdk" CACHE PATH "Path to VST3 SDK")

if(NOT EXISTS "${SMTG_VST3_SDK_PATH}/CMakeLists.txt")
    message(FATAL_ERROR
        "VST3 SDK not found at ${SMTG_VST3_SDK_PATH}\n"
        "Please either:\n"
        "  1. Clone the SDK: git clone --recursive https://github.com/steinbergmedia/vst3sdk.git\n"
        "  2. Or set SMTG_VST3_SDK_PATH to your existing SDK location"
    )
endif()

# Add VST3 SDK
add_subdirectory(${SMTG_VST3_SDK_PATH} ${CMAKE_BINARY_DIR}/vst3sdk)

# Plugin sources
set(GRAIN_ENGINE_SOURCES
    src/grainengine_processor.cpp
    src/grainengine_controller.cpp
    src/grainengine_entry.cpp
    src/grainengine_cids.h
    src/grainengine_processor.h
    src/grainengine_controller.h
    src/version.h
)

# Granular synthesis engine sources
set(GRAIN_DSP_SOURCES
    src/dsp/grain.h
    src/dsp/grain.cpp
    src/dsp/grain_cloud.h
    src/dsp/grain_cloud.cpp
    src/dsp/sample_buffer.h
    src/dsp/sample_buffer.cpp
    src/dsp/envelope.h
    src/dsp/envelope.cpp
)

# Create the VST3 plugin
smtg_add_vst3plugin(GrainEngine
    ${GRAIN_ENGINE_SOURCES}
    ${GRAIN_DSP_SOURCES}
)

target_include_directories(GrainEngine PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(GrainEngine PRIVATE
    sdk
)

# Set plugin properties
smtg_target_set_bundle(GrainEngine
    BUNDLE_IDENTIFIER "com.grainengine.vst3"
    COMPANY_NAME "GrainEngine"
)

# Optional: Enable VSTGUI support (uncomment when ready for GUI development)
# target_link_libraries(GrainEngine PRIVATE vstgui_support)

# Installation
if(SMTG_MAC)
    set(SMTG_PLUGIN_TARGET_PATH "$ENV{HOME}/Library/Audio/Plug-Ins/VST3")
elseif(SMTG_WIN)
    set(SMTG_PLUGIN_TARGET_PATH "$ENV{PROGRAMFILES}/Common Files/VST3")
elseif(SMTG_LINUX)
    set(SMTG_PLUGIN_TARGET_PATH "$ENV{HOME}/.vst3")
endif()

# Copy plugin to VST3 folder after build (optional, for development)
# add_custom_command(TARGET GrainEngine POST_BUILD
#     COMMAND ${CMAKE_COMMAND} -E copy_directory
#     "$<TARGET_FILE_DIR:GrainEngine>/../.."
#     "${SMTG_PLUGIN_TARGET_PATH}/GrainEngine.vst3"
# )
