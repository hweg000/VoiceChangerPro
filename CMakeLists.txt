cmake_minimum_required(VERSION 3.15)

project(AudioChanger VERSION 0.0.1)

# Import JUCE
include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        8.0.0
)
FetchContent_MakeAvailable(JUCE)

# Create the Audio Application
juce_add_gui_app(AudioChanger
    PRODUCT_NAME "Voice Changer Pro"
    VERSION 0.0.1
    JUCER_HEADER_GENERATION_ENABLED ON
)

# Add source files
target_sources(AudioChanger PRIVATE
    Source/Main.cpp
    Source/MainComponent.h
    Source/MainComponent.cpp
)

# Link necessary modules
target_compile_definitions(AudioChanger PRIVATE
    JUCE_WEB_BROWSER=0  # Disable web browser module to speed up build
    JUCE_USE_CURL=0
)

target_link_libraries(AudioChanger PRIVATE
    juce::juce_audio_utils
    juce::juce_audio_formats
    juce::juce_gui_basics
    juce::juce_graphics
    juce::juce_core
    juce::juce_data_structures
    juce::juce_events
)

# Enable C++17 or later
target_compile_features(AudioChanger PRIVATE cxx_std_17)
