cmake_minimum_required(VERSION 3.22)

project(Stratus VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Link the MSVC runtime statically so the plugin works on machines without
# the Visual C++ redistributable installed.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

option(STRATUS_BUILD_TESTS "Build the offline render test" OFF)
set(STRATUS_JUCE_DIR "" CACHE PATH "Path to a local JUCE checkout (leave empty to download it)")

if(STRATUS_JUCE_DIR)
    add_subdirectory(${STRATUS_JUCE_DIR} JUCE)
else()
    include(FetchContent)
    FetchContent_Declare(JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 8.0.17-security
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(JUCE)
endif()

set(STRATUS_SOURCES
    Source/Parameters.cpp
    Source/Wavetable.cpp
    Source/Voice.cpp
    Source/SynthEngine.cpp
    Source/Arpeggiator.cpp
    Source/Effects.cpp
    Source/Presets.cpp
    Source/PluginProcessor.cpp
    Source/LookAndFeel.cpp
    Source/Displays.cpp
    Source/PluginEditor.cpp)

set(STRATUS_DEFINITIONS
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0)

juce_add_plugin(Stratus
    COMPANY_NAME "Stratus Audio"
    PLUGIN_MANUFACTURER_CODE Strt
    PLUGIN_CODE Stra
    FORMATS VST3 Standalone
    PRODUCT_NAME "Stratus"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    VST3_CATEGORIES Instrument Synth
    COPY_PLUGIN_AFTER_BUILD FALSE)

target_sources(Stratus PRIVATE ${STRATUS_SOURCES})
target_compile_definitions(Stratus PUBLIC ${STRATUS_DEFINITIONS})
target_link_libraries(Stratus
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)

if(STRATUS_BUILD_TESTS)
    juce_add_console_app(StratusRenderTest PRODUCT_NAME "StratusRenderTest")
    target_sources(StratusRenderTest PRIVATE Tests/RenderTest.cpp ${STRATUS_SOURCES})
    target_include_directories(StratusRenderTest PRIVATE Source)
    target_compile_definitions(StratusRenderTest PRIVATE ${STRATUS_DEFINITIONS})
    target_link_libraries(StratusRenderTest
        PRIVATE
            juce::juce_audio_utils
            juce::juce_dsp
            juce::juce_recommended_config_flags)
endif()
