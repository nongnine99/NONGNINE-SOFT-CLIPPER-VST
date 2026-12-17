cmake_minimum_required(VERSION 3.22)

project(NONGNINE_CLIPPER VERSION 1.0.0)

include(FetchContent)

FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(JUCE)

juce_add_plugin(NONGNINE_CLIPPER
    COMPANY_NAME "NONGNINE"
    BUNDLE_ID "com.nongnine.clipper"
    PLUGIN_MANUFACTURER_CODE Nngn
    PLUGIN_CODE Ngc1
    FORMATS VST3 Standalone
    PRODUCT_NAME "NONGNINE CLIPPER"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
)

# Generate JUCE header (FIX C1083)
juce_generate_juce_header(NONGNINE_CLIPPER)

target_sources(NONGNINE_CLIPPER PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)

target_compile_features(NONGNINE_CLIPPER PRIVATE cxx_std_17)

target_compile_definitions(NONGNINE_CLIPPER PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(NONGNINE_CLIPPER PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
