cmake_minimum_required(VERSION 3.19)

# Build universal binary for macOS (Intel + Apple Silicon)
set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "Build architectures for macOS")

project(GrainEngine
    VERSION 0.1.0
    DESCRIPTION "Granular Synthesis VST3 Plugin inspired by The Mangle"
    LANGUAGES CXX OBJCXX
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

# Disable SDK examples and unnecessary components for faster builds
set(SMTG_ENABLE_VSTGUI_SUPPORT ON CACHE BOOL "" FORCE)
set(SMTG_ENABLE_VST3_PLUGIN_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SMTG_ENABLE_VST3_HOSTING_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SMTG_RUN_VST_VALIDATOR OFF CACHE BOOL "" FORCE)

# Add VST3 SDK
add_subdirectory(${SMTG_VST3_SDK_PATH} ${CMAKE_BINARY_DIR}/vst3sdk)

# Platform-specific main entry point
if(APPLE)
    set(PLATFORM_MAIN ${SMTG_VST3_SDK_PATH}/public.sdk/source/main/macmain.cpp)
elseif(WIN32)
    set(PLATFORM_MAIN ${SMTG_VST3_SDK_PATH}/public.sdk/source/main/dllmain.cpp)
else()
    set(PLATFORM_MAIN ${SMTG_VST3_SDK_PATH}/public.sdk/source/main/linuxmain.cpp)
endif()

# Plugin sources
set(GRAIN_ENGINE_SOURCES
    src/grainengine_processor.cpp
    src/grainengine_controller.cpp
    src/grainengine_entry.cpp
    src/grainengine_cids.h
    src/grainengine_processor.h
    src/grainengine_controller.h
    src/version.h
    ${PLATFORM_MAIN}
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

# Add macOS export list for non-Xcode builds
if(SMTG_MAC AND NOT XCODE)
    set(EXPORT_LIST "${SMTG_VST3_SDK_PATH}/public.sdk/source/main/macexport.exp")
    target_link_options(GrainEngine PRIVATE
        -Wl,-exported_symbols_list,${EXPORT_LIST}
    )
endif()

# Set plugin properties
smtg_target_set_bundle(GrainEngine
    BUNDLE_IDENTIFIER "com.grainengine.vst3"
    COMPANY_NAME "GrainEngine"
)

# Set proper macOS bundle properties for VST3
if(SMTG_MAC)
    set_target_properties(GrainEngine PROPERTIES
        MACOSX_BUNDLE_EXECUTABLE_NAME "GrainEngine"
        MACOSX_BUNDLE_INFO_STRING "Grain Engine VST3 Plugin"
        MACOSX_BUNDLE_GUI_IDENTIFIER "com.grainengine.vst3"
        MACOSX_BUNDLE_BUNDLE_NAME "GrainEngine"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
        MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
        MACOSX_BUNDLE_COPYRIGHT "Copyright GrainEngine"
        MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/cmake/Info.plist.in"
    )
endif()

# VSTGUI support for custom UI
target_link_libraries(GrainEngine PRIVATE vstgui_support)

# Add UI resources
smtg_target_add_plugin_resources(GrainEngine
    RESOURCES
        resource/editor.uidesc
)

# Installation paths
if(SMTG_MAC)
    set(VST3_INSTALL_PATH "$ENV{HOME}/Library/Audio/Plug-Ins/VST3")
elseif(SMTG_WIN)
    set(VST3_INSTALL_PATH "$ENV{PROGRAMFILES}/Common Files/VST3")
elseif(SMTG_LINUX)
    set(VST3_INSTALL_PATH "$ENV{HOME}/.vst3")
endif()

# Install target: ninja install
# Remove existing symlink/folder first, then copy the bundle
install(CODE "
    file(REMOVE_RECURSE \"${VST3_INSTALL_PATH}/GrainEngine.vst3\")
    message(STATUS \"Installing GrainEngine.vst3 to ${VST3_INSTALL_PATH}\")
")
install(DIRECTORY "${CMAKE_BINARY_DIR}/VST3/${CMAKE_BUILD_TYPE}/GrainEngine.vst3"
    DESTINATION "${VST3_INSTALL_PATH}"
)
