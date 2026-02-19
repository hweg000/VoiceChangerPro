#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_graphics/juce_graphics.h>
#include "StyleSheet.h"
#include "Visualiser.h"

class MainComponent  : public juce::AudioAppComponent,
                       public juce::Slider::Listener
{
public:
    MainComponent();
    ~MainComponent() override;

    //==============================================================================
    void prepareToPlay (int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    //==============================================================================
    void paint (juce::Graphics& g) override;
    void resized() override;
    
    // Slider Listener
    void sliderValueChanged (juce::Slider* slider) override;

private:
    // UI Components
    juce::Slider pitchSlider;
    juce::Label pitchLabel;
    
    juce::ComboBox presetComboBox;
    juce::Label presetLabel;
    
    // Audio Settings
    std::unique_ptr<juce::AudioDeviceSelectorComponent> audioSetupComp;
    juce::ToggleButton muteToggle;
    
    // UI Style
    PixelLookAndFeel customLookAndFeel;
    
    // Audio State
    float currentPitchRatio = 1.0f;
    float currentGrainSize = 50.0f; // in ms
    
    // Soundboard
    juce::AudioFormatManager formatManager;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::AudioTransportSource transportSource;
    std::unique_ptr<juce::FileChooser> fileChooser;
    
    juce::TextButton loadSoundButton;
    juce::TextButton playSoundButton;
    
    // Visualizer
    AudioVisualiser visualiser;
    
    // Circular Buffer for simple pitch shifting (Ring Buffer)
    juce::AudioBuffer<float> delayBuffer;
    int writePosition = 0;
    float readPosition = 0.0f;
    
    // Granular / Doppler State
    float phasorA = 0.0f;
    float phasorB = 0.5f;
    double currentSampleRate = 44100.0;
    
    // Effects
    juce::Reverb reverb;
    juce::Reverb::Parameters reverbParams;
    bool reverbEnabled = false;
    
    bool robotMode = false;
    float robotPhase = 0.0f;
    float robotFreq = 50.0f; // Hz

    // LFO (Fluctuation) State
    float lfoPhase = 0.0f;
    float lfoFreq = 0.0f;  // Hz (0 = off)
    float lfoDepth = 0.0f; // intensity



    // Bitcrusher (Lo-Fi) State
    bool bitcrushEnabled = false;
    int bitDepth = 8;        // 1 to 16
    int downsampleFactor = 1; // 1 to 50
    
    // UI Controls for Effects
    juce::ToggleButton bitcrushToggle;
    juce::Slider downsampleSlider;
    juce::Label downsampleLabel;
    juce::Slider bitDepthSlider;
    juce::Label bitDepthLabel;

    // --- SCROLLING IMPLEMENTATION ---
    class ContentContainer : public juce::Component
    {
    public:
        ContentContainer(MainComponent& owner) : owner(owner) {}
        void paint(juce::Graphics& g) override;
        void resized() override;
    private:
        MainComponent& owner;
    };
    friend class ContentContainer;
    
    ContentContainer container { *this };
    juce::Viewport viewport;

    void loadSoundFile();
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};
