#include "MainComponent.h"

MainComponent::MainComponent()
{
    // Apply Cyberpunk Theme
    juce::LookAndFeel::setDefaultLookAndFeel (&customLookAndFeel);

    // --- SETUP SCROLL VIEWPORT ---
    addAndMakeVisible (viewport);
    viewport.setViewedComponent (&container, false); // Container is owned by this class member
    viewport.setScrollBarsShown (true, false, true, false); // Vertical scrollbar

    // Visualizer (Add to Container)
    container.addAndMakeVisible(visualiser);

    // Setup Pitch Slider
    pitchSlider.setRange (0.5, 2.0, 0.01); // 0.5x to 2.0x speed
    pitchSlider.setValue (1.0);
    pitchSlider.setTextValueSuffix (" x");
    pitchSlider.addListener (this);
    container.addAndMakeVisible (pitchSlider);

    pitchLabel.setText ("Pitch Shift", juce::dontSendNotification);
    pitchLabel.attachToComponent (&pitchSlider, true);
    container.addAndMakeVisible (pitchLabel);
    
    // Setup Preset Combo Box
    presetComboBox.addItem ("Normal", 1);
    presetComboBox.addItem ("Demon (Deep & Rough)", 2);
    presetComboBox.addItem ("Chipmunk (High Speed)", 3);
    presetComboBox.addItem ("Monster (Slow & Low)", 4);
    presetComboBox.addItem ("Child (Higher Pitch)", 5);
    presetComboBox.addItem ("Robot (Metallic)", 6);
    // NEW FUNNY PRESETS
    presetComboBox.addItem ("Hyper Chipmunk (Helium)", 7);
    presetComboBox.addItem ("Drunk (Wobbly)", 8);
    presetComboBox.addItem ("Nervous (Fast Wobble)", 9);
    presetComboBox.addItem ("Fluctuation (Vibrato)", 10);
    presetComboBox.addItem ("Retro Gamer (8-Bit)", 11);
    
    presetComboBox.setSelectedId (1);
    
    presetComboBox.onChange = [this] {
        // Reset effects by default
        reverbEnabled = false;
        robotMode = false;
        lfoFreq = 0.0f; lfoDepth = 0.0f; // OFF
        bitcrushEnabled = false; // Disable Bitcrusher
        bitcrushToggle.setToggleState(false, juce::dontSendNotification);
        
        switch (presetComboBox.getSelectedId())
        {
            case 1: // Normal
                pitchSlider.setValue(1.0);
                currentGrainSize = 50.0f;
                break;
            case 2: // Demon
                pitchSlider.setValue(0.7);
                currentGrainSize = 80.0f; 
                reverbEnabled = true; // Cave effect
                reverbParams.roomSize = 0.8f;
                reverbParams.damping = 0.5f;
                reverbParams.wetLevel = 0.5f;
                reverbParams.dryLevel = 0.6f;
                reverb.setParameters(reverbParams);
                break;
            case 3: // Chipmunk
                pitchSlider.setValue(1.6);
                currentGrainSize = 30.0f; 
                break;
            case 4: // Monster
                pitchSlider.setValue(0.55);
                currentGrainSize = 100.0f;
                reverbEnabled = true; // Dungeon effect
                reverbParams.roomSize = 0.9f;
                reverbParams.damping = 0.1f;
                reverbParams.wetLevel = 0.6f;
                reverbParams.dryLevel = 0.5f;
                reverb.setParameters(reverbParams);
                break;
            case 5: // Child
                pitchSlider.setValue(1.3);
                currentGrainSize = 40.0f;
                break;
            case 6: // Robot
                pitchSlider.setValue(1.0);
                currentGrainSize = 50.0f;
                robotMode = true;
                break;
                
            // --- NEW PRESETS ---
            case 7: // Hyper Chipmunk
                pitchSlider.setValue(2.0); // Max pitch
                currentGrainSize = 25.0f;
                break;
                
            case 8: // Drunk (Slow large wobble)
                pitchSlider.setValue(0.85);
                currentGrainSize = 60.0f;
                lfoFreq = 1.0f;   // 1 Hz (Slow)
                lfoDepth = 0.15f; // Strong variation
                break;
                
            case 9: // Nervous (Fast wobble)
                pitchSlider.setValue(1.1);
                currentGrainSize = 40.0f;
                lfoFreq = 8.0f;   // 8 Hz (Fast shiver)
                lfoDepth = 0.05f; // Subtle variation
                break;
                
            case 10: // Fluctuation (Vibrato)
                pitchSlider.setValue(1.0);
                currentGrainSize = 50.0f;
                lfoFreq = 5.0f;   // 5 Hz (Classic Vibrato)
                lfoDepth = 0.08f; // Medium variation
                break;
                
            case 11: // Retro Gamer (8-Bit)
                pitchSlider.setValue(1.0);
                currentGrainSize = 10.0f; // Robotic
                bitcrushEnabled = true;
                bitcrushToggle.setToggleState(true, juce::dontSendNotification);
                downsampleSlider.setValue(8); // Downsample 8x
                bitDepthSlider.setValue(8);   // 8 bits (Less noisy than 6)
                break;
        }
    };
    container.addAndMakeVisible (presetComboBox);
    
    presetLabel.setText ("Voice Preset", juce::dontSendNotification);
    presetLabel.attachToComponent (&presetComboBox, true);
    container.addAndMakeVisible (presetLabel);

    // --- BITCRUSHER UI ---
    bitcrushToggle.setButtonText ("Enable Bitcrusher (Lo-Fi)");
    bitcrushToggle.onClick = [this] { bitcrushEnabled = bitcrushToggle.getToggleState(); };
    container.addAndMakeVisible (bitcrushToggle);
    
    downsampleSlider.setRange (1.0, 50.0, 1.0);
    downsampleSlider.setValue (1.0);
    downsampleSlider.setTextValueSuffix (" x");
    downsampleSlider.addListener (this);
    container.addAndMakeVisible (downsampleSlider);
    
    downsampleLabel.setText ("Downsample", juce::dontSendNotification);
    downsampleLabel.attachToComponent (&downsampleSlider, true);
    container.addAndMakeVisible (downsampleLabel);
    
    bitDepthSlider.setRange (2.0, 16.0, 1.0);
    bitDepthSlider.setValue (16.0);
    bitDepthSlider.setTextValueSuffix (" bits");
    bitDepthSlider.addListener (this);
    container.addAndMakeVisible (bitDepthSlider);
    
    bitDepthLabel.setText ("Bit Depth", juce::dontSendNotification);
    bitDepthLabel.attachToComponent (&bitDepthSlider, true);
    container.addAndMakeVisible (bitDepthLabel);

    // Setup Audio Device Selector
    // (deviceManager, minInputs, maxInputs, minOutputs, maxOutputs, showMidiInput, showMidiOutput, showChannels, showSampleRate)
    audioSetupComp.reset (new juce::AudioDeviceSelectorComponent (deviceManager,
                                                                   0, 256, 0, 256,
                                                                   false, false, true, false));
    container.addAndMakeVisible (audioSetupComp.get());
    
    // Setup Mute Toggle
    muteToggle.setButtonText ("Mute Output (Monitor)");
    muteToggle.setToggleState (false, juce::dontSendNotification);
    container.addAndMakeVisible (muteToggle);
    
    // Soundboard Init
    formatManager.registerBasicFormats();
    
    loadSoundButton.setButtonText ("Load Sound (MP3/WAV)");
    loadSoundButton.onClick = [this] { loadSoundFile(); };
    container.addAndMakeVisible (loadSoundButton);
    
    playSoundButton.setButtonText ("PLAY SOUND");
    playSoundButton.setColour (juce::TextButton::buttonColourId, juce::Colours::green);
    playSoundButton.onClick = [this] { transportSource.setPosition(0.0); transportSource.start(); };
    container.addAndMakeVisible (playSoundButton);

    // Set size of the window
    setSize (800, 950);


    // Request Audio Permissions and Start
    if (juce::RuntimePermissions::isRequired (juce::RuntimePermissions::recordAudio)
        && ! juce::RuntimePermissions::isGranted (juce::RuntimePermissions::recordAudio))
    {
        juce::RuntimePermissions::request (juce::RuntimePermissions::recordAudio,
                                           [&] (bool granted) { setAudioChannels (granted ? 2 : 0, 2); });
    }
    else
    {
        // Request 2 inputs, 2 outputs. 
        // We do not explicitly set buffer size here in setAudioChannels, 
        // but we can hint at it in the device manager setup if we were doing manual setup.
        // For AudioAppComponent, it tries to use default.
        // To lower latency, we often need to configure the device manager directly.
        setAudioChannels (2, 2); 
    }
    
    // Low Latency Tweak:
    // Try to set the audio device setup to use a smaller buffer size (e.g. 128 or 256 samples)
    juce::AudioDeviceManager::AudioDeviceSetup setup;
    deviceManager.getAudioDeviceSetup(setup);
    setup.bufferSize = 256; // Lower = less latency, but more risk of glitches
    deviceManager.setAudioDeviceSetup(setup, true);
}

MainComponent::~MainComponent()
{
    shutdownAudio();
}

//==============================================================================
void MainComponent::prepareToPlay (int samplesPerBlockExpected, double sampleRate)
{
    // Initialize delay buffer for 2 seconds of audio
    int bufferSize = (int)(sampleRate * 2.0);
    delayBuffer.setSize (2, bufferSize);
    delayBuffer.clear();
    
    writePosition = 0;
    readPosition = 0.0f;
    phasorA = 0.0f;
    phasorB = 0.5f;
    currentSampleRate = sampleRate;
    
    // Effects Init
    reverb.setSampleRate(sampleRate);
    reverbParams = reverb.getParameters(); // get inputs
    reverbEnabled = false;
    robotMode = false;
    robotPhase = 0.0f;
    
    transportSource.prepareToPlay (samplesPerBlockExpected, sampleRate);
}

void MainComponent::getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill)
{
    auto* device = deviceManager.getCurrentAudioDevice();
    auto activeInputChannels  = device->getActiveInputChannels();
    auto activeOutputChannels = device->getActiveOutputChannels();
    auto maxInputChannels  = activeInputChannels.getHighestBit() + 1;
    auto maxOutputChannels = activeOutputChannels.getHighestBit() + 1;

    // 0. INPUT MIXING (Soundboard -> Input Buffer)
    // We mix the file playback into the input buffer so it gets processed by the effects.
    if (transportSource.isPlaying())
    {
        // Render file audio to a temp buffer
        juce::AudioBuffer<float> tempBuffer (bufferToFill.buffer->getNumChannels(), bufferToFill.numSamples);
        tempBuffer.clear();
        juce::AudioSourceChannelInfo tempInfo (&tempBuffer, 0, bufferToFill.numSamples);
        
        transportSource.getNextAudioBlock (tempInfo);
        
        // Add to main buffer (Input)
        for (int ch = 0; ch < bufferToFill.buffer->getNumChannels(); ++ch)
        {
            if (ch < tempBuffer.getNumChannels())
            {
                bufferToFill.buffer->addFrom (ch, bufferToFill.startSample, tempBuffer, ch, 0, bufferToFill.numSamples);
            }
        }
    }

    // Simple Ring Buffer Pitch Shifter (Resampling)
    // Concept: Write at normal speed, Read at variable speed.
    // NOTE: This basic implementation changes pitch AND speed (chipmunk effect / monster effect).
    // For TURE pitch shifting without speed change, we need FFT/Phase Vocoder (much more complex).
    
    // 1. Write Input to Delay Buffer
    for (auto channel = 0; channel < maxInputChannels; ++channel)
    {
        if (channel >= bufferToFill.buffer->getNumChannels()) break;
        
        auto* inputData = bufferToFill.buffer->getReadPointer (channel, bufferToFill.startSample);
        auto* delayData = delayBuffer.getWritePointer (channel);
        auto delayLen = delayBuffer.getNumSamples();
        
        for (auto i = 0; i < bufferToFill.numSamples; ++i)
        {
            // Write to circular buffer
            int currentWritePos = (writePosition + i) % delayLen;
            delayData[currentWritePos] = inputData[i];
        }
    }
    
    // 1. INPUT HANDLING: Force Mono Mix
    // We sum all input channels to a single 'monoInput' value to ensure we capture the mic
    // regardless of whether it's on Ch 0 or Ch 1.
    auto* inL = (maxInputChannels > 0) ? bufferToFill.buffer->getReadPointer(0, bufferToFill.startSample) : nullptr;
    auto* inR = (maxInputChannels > 1) ? bufferToFill.buffer->getReadPointer(1, bufferToFill.startSample) : nullptr;
    
    // 2. PROCESS AND WRITE TO OUPUT
    // If Muted, just clear buffer and return (Monitoring Off)
    if (muteToggle.getToggleState())
    {
        bufferToFill.clearActiveBufferRegion();
        return;
    }

    for (auto i = 0; i < bufferToFill.numSamples; ++i)
    {
        // Get input sample (Mono Mix)
        float currentInput = 0.0f;
        if (inL != nullptr) currentInput += inL[i];
        if (inR != nullptr) currentInput += inR[i];
        if (inL && inR) currentInput *= 0.5f; // Average if stereo
        
        // Write to Ring Buffer
        delayBuffer.setSample(0, writePosition, currentInput);
        
        // 3. PITCH SHIFT ALGORITHM (Delay Line Modulation / Basic Granular)
        // To shift pitch without growing latency, we modulate the read position.
        // A Sawtooth LFO on the delay time creates a constant pitch shift (Doppler Effect).
        // We use TWO read pointers (A and B) and crossfade between them to hide the "snap" when the sawtooth resets.
        
        float pitchRatio = currentPitchRatio; // 0.5 to 2.0
        
        // --- LFO MODULATION (Fluctuation) ---
        if (lfoFreq > 0.0f)
        {
            float lfoValue = std::sin(lfoPhase * 6.28318530718f);
            pitchRatio += (lfoValue * lfoDepth);
            
            // Advance LFO
            lfoPhase += (lfoFreq / (float)currentSampleRate);
            if (lfoPhase >= 1.0f) lfoPhase -= 1.0f;
        }
        
        // Calculate Phase Increment for the LFOs
        // Frequency of grain recycling. Lower = smoother but more "tremolo". ~5-10Hz is usually okay.
        float grainFreq = 10.0f; 
        float phaseInc = grainFreq / (float)currentSampleRate;
        
        // Advance Phasors (0.0 to 1.0)
        phasorA += phaseInc; 
        if (phasorA >= 1.0f) phasorA -= 1.0f;
        
        phasorB = phasorA + 0.5f; // 180 degrees out of phase
        if (phasorB >= 1.0f) phasorB -= 1.0f;
        
        // Calculate Delay Times based on Phasor + Pitch
        // We want the delay to "scan" the buffer.
        // If pitch > 1, we read faster -> Delay decreases.
        // If pitch < 1, we read slower -> Delay increases.
        // The phasor creates a window of time we scan repeatedly.
        
        // Window Size in samples
        // Formant-like effect: Varying the window size changes the "texture" or timbre.
        // Small windows = robotic/choppy. Large windows = smooth/smeared.
        float windowSize = (currentGrainSize / 1000.0f) * (float)currentSampleRate;
        
        // Calculate read offsets
        // For simple pitch shifting: Offset changes speed. 
        // We use a relative factor: (1.0 - pitchRatio).
        // If pitch = 1.0, factor = 0.0 -> Constant delay.
        // If pitch = 2.0, factor = -1.0 -> Delay shrinks.
        float relativeSpeed = (1.0f - pitchRatio);
        
        // LFOs create the scanning ramp
        float delayA = phasorA * windowSize * relativeSpeed;
        float delayB = phasorB * windowSize * relativeSpeed;
        
        // Center the operation around a safe latency midpoint (e.g. 50ms)
        float baseLatency = windowSize; 
        
        // Actual Read Position = WritePos - (Base + ModulatedDelay)
        float readPosA = (float)writePosition - (baseLatency + delayA);
        float readPosB = (float)writePosition - (baseLatency + delayB);
        
        // Wrap read positions
        float bufSize = (float)delayBuffer.getNumSamples();
        while (readPosA < 0) readPosA += bufSize;
        while (readPosA >= bufSize) readPosA -= bufSize;
        while (readPosB < 0) readPosB += bufSize;
        while (readPosB >= bufSize) readPosB -= bufSize;
        
        // Read Samples (Linear Interpolation)
        auto readFromBuffer = [&](float pos) -> float {
            int i1 = (int)pos;
            int i2 = (i1 + 1) % (int)bufSize;
            float f = pos - i1;
            return delayBuffer.getSample(0, i1) * (1.0f - f) + delayBuffer.getSample(0, i2) * f;
        };
        
        float sampleA = readFromBuffer(readPosA);
        float sampleB = readFromBuffer(readPosB);
        
        // Crossfade Logic (Triangle Window)
        // When phasor is near 0.5, weight is 1.0. Near 0.0 or 1.0, weight is 0.0.
        // Use a simple restricted window for A and B.
        // Or simpler: Triangular window on phasor [0..1]
        
        auto getWindow = [](float phase) -> float {
            if (phase < 0.5f) return phase * 2.0f;
            return 2.0f - (phase * 2.0f);
        };
        
        float weightA = getWindow(phasorA);
        float weightB = getWindow(phasorB);
        
        // Normalize weights (so A+B = 1) - actually Triangle window A+B is always 1 if offset by 0.5
        float outputSample = (sampleA * weightA) + (sampleB * weightB);
        
        // --- BITCRUSHER (Lo-Fi) ---
        if (bitcrushEnabled)
        {
            // 1. Downsampling (Sample & Hold)
            static int sampleCounter = 0;
            static float heldSample = 0.0f;
            
            if (sampleCounter >= downsampleFactor)
            {
                heldSample = outputSample;
                sampleCounter = 0;
            }
            else
            {
                sampleCounter++;
                outputSample = heldSample; // Use old sample
            }
            
            // 2. Bit Reduction (Quantization)
            // Steps = 2^Bits. e.g. 4 bits = 16 steps.
            float steps = std::pow(2.0f, (float)bitDepth);
            outputSample = std::floor(outputSample * steps) / steps;
        }
        
        // --- EFFECTS CHAIN ---
        
        // 1. Robot Effect (Ring Modulator)
        if (robotMode)
        {
            float modulator = sinf(robotPhase * 2.0f * 3.14159f);
            outputSample *= modulator;
            
            // Advance Loop
            robotPhase += (robotFreq / (float)currentSampleRate);
            if (robotPhase >= 1.0f) robotPhase -= 1.0f;
        }
        
        // 4. WRITE OUTPUT (Stereo Copy)
        // Write result to BOTH output channels
        for (int ch = 0; ch < maxOutputChannels; ++ch)
        {
            if (ch < bufferToFill.buffer->getNumChannels())
            {
                *bufferToFill.buffer->getWritePointer(ch, bufferToFill.startSample + i) = outputSample;
            }
        }
        
        // 5. VISUALIZER
        // We push the output sample to the visualizer
        visualiser.pushBuffer(&outputSample, 1);
        
        // Advance Write Pointer
        writePosition++;
        if (writePosition >= delayBuffer.getNumSamples()) writePosition = 0;
    }
    
    // 2. Reverb Post-Processing (Block based)
    if (reverbEnabled)
    {
        // ... (Reverb code) ... we can leave this as is
        // Juce Reverb works on stereo buffers.
        // We can process the whole block at once.
        auto* left = bufferToFill.buffer->getWritePointer(0, bufferToFill.startSample);
        auto* right = (bufferToFill.buffer->getNumChannels() > 1) 
                      ? bufferToFill.buffer->getWritePointer(1, bufferToFill.startSample) 
                      : nullptr;
                      
        reverb.processStereo(left, right, bufferToFill.numSamples);
    }
    

}

void MainComponent::releaseResources()
{
    transportSource.releaseResources();
    delayBuffer.setSize (0, 0);
}

//==============================================================================
void MainComponent::paint (juce::Graphics& g)
{
    // Main Background (Behind Scroll)
    g.fillAll (juce::Colours::black);
}

void MainComponent::resized()
{
    // 1. Resized the Viewport to fill the Window
    viewport.setBounds (getLocalBounds());
    
    // 2. Set the ContentContainer size
    // Width: Viewport Width - Scrollbar Thickness (approx 15-20 usually, let's say 15)
    // Height: MAX (Viewport Height, 950) -> Takes minimum 950, or grows.
    
    int scrollBarW = viewport.getScrollBarThickness();
    int w = viewport.getWidth() - scrollBarW;
    int h = std::max(viewport.getHeight(), 950);
    
    container.setBounds(0, 0, w, h);
}

//==============================================================================
// ContentContainer Implementation
//==============================================================================

void MainComponent::ContentContainer::paint (juce::Graphics& g)
{
    // 1. Background (Solid Black)
    g.fillAll (juce::Colours::black);
    
    // 2. Retro Grid
    g.setColour (juce::Colour(0xff003300)); // Dark Green Grid
    for (int i = 0; i < getWidth(); i += 40)
        g.drawVerticalLine (i, 0.0f, (float)getHeight());
    for (int i = 0; i < getHeight(); i += 40)
        g.drawHorizontalLine (i, 0.0f, (float)getWidth());

    // 3. Header Text
    g.setFont (juce::Font ("Consolas", 35.0f, juce::Font::bold));
    g.setColour (juce::Colours::lime);
    g.drawText ("> VOICE_CHANGER_PRO.EXE", 0, 10, getWidth(), 40, juce::Justification::centred, true);
    
    g.setFont (16.0f);
    g.drawText ("[ SYSTEM STATUS : ONLINE ]", 0, 50, getWidth(), 20, juce::Justification::centred, true);
    
    // 4. Panel Borders
    auto drawRetroPanel = [&](juce::Rectangle<int> r, juce::String title)
    {
        g.setColour (juce::Colours::black);
        g.fillRect (r);
        
        g.setColour (juce::Colours::lime);
        g.drawRect (r, 2.0f);
        
        // Title Box
        g.fillRect (r.getX(), r.getY(), 200, 25);
        
        g.setColour (juce::Colours::black);
        g.setFont (juce::Font ("Consolas", 14.0f, juce::Font::bold));
        g.drawText (title, r.getX() + 5, r.getY(), 190, 25, juce::Justification::left, false);
    };
    
    // FlexBox Layout Logic (For Drawing Panels)
    juce::FlexBox masterBox;
    masterBox.flexDirection = juce::FlexBox::Direction::column;
    masterBox.alignItems = juce::FlexBox::AlignItems::stretch;
    
    auto bounds = getLocalBounds().reduced(20);
    bounds.removeFromTop(60); // Header
    
    juce::FlexItem headerItem(150.0f, 200.0f); 
    headerItem.flexGrow = 2.0f; headerItem.margin = 10;
    
    juce::FlexItem controlsItem(250.0f, 400.0f); // Increased height for more controls
    controlsItem.flexGrow = 4.0f; controlsItem.margin = 10;
    
    juce::FlexItem soundboardItem(100.0f, 80.0f);
    soundboardItem.flexGrow = 1.0f; soundboardItem.margin = 10;
    
    juce::FlexItem settingsItem(300.0f, 300.0f);
    settingsItem.flexGrow = 4.0f; settingsItem.margin = 10;
    
    masterBox.items.addArray ({ headerItem, controlsItem, soundboardItem, settingsItem });
    masterBox.performLayout (bounds);
    
    drawRetroPanel (masterBox.items[0].currentBounds.toNearestInt(), "VISUAL_DATA_STREAM");
    drawRetroPanel (masterBox.items[1].currentBounds.toNearestInt(), "MODULATION_CONTROLS");
    drawRetroPanel (masterBox.items[2].currentBounds.toNearestInt(), "SOUND_INJECTION");
    drawRetroPanel (masterBox.items[3].currentBounds.toNearestInt(), "SYSTEM_CONFIG");
}

void MainComponent::ContentContainer::resized()
{
    // Access controls via owner
    // Layout is EXACTLY the same logic as paint calculation
    
    juce::FlexBox masterBox;
    masterBox.flexDirection = juce::FlexBox::Direction::column;
    masterBox.alignItems = juce::FlexBox::AlignItems::stretch;
    
    auto bounds = getLocalBounds().reduced(20);
    bounds.removeFromTop(60); // Header
    
    juce::FlexItem headerItem(150.0f, 200.0f); 
    headerItem.flexGrow = 2.0f; headerItem.margin = 10;
    
    juce::FlexItem controlsItem(250.0f, 400.0f);
    controlsItem.flexGrow = 4.0f; controlsItem.margin = 10;
    
    juce::FlexItem soundboardItem(100.0f, 80.0f);
    soundboardItem.flexGrow = 1.0f; soundboardItem.margin = 10;
    
    juce::FlexItem settingsItem(300.0f, 300.0f);
    settingsItem.flexGrow = 4.0f; settingsItem.margin = 10;
    
    masterBox.items.addArray ({ headerItem, controlsItem, soundboardItem, settingsItem });
    masterBox.performLayout (bounds);
    
    // 1. Visualizer
    auto vizRect = masterBox.items[0].currentBounds.toNearestInt();
    owner.visualiser.setBounds (vizRect.reduced(4).withTrimmedTop(22));
    
    // 2. Controls
    auto ctrlRect = masterBox.items[1].currentBounds.toNearestInt();
    ctrlRect.removeFromTop(25);
    ctrlRect.reduce(20, 10);
    
    juce::FlexBox controlsBox;
    controlsBox.flexDirection = juce::FlexBox::Direction::column;
    controlsBox.items.add (juce::FlexItem(owner.pitchSlider).withFlex(1.0f).withMargin(5));
    controlsBox.items.add (juce::FlexItem(owner.presetComboBox).withHeight(30).withMargin(5));
    
    // Bitcrusher Row
    juce::FlexBox bitcrushBox;
    bitcrushBox.flexDirection = juce::FlexBox::Direction::row;
    bitcrushBox.items.add (juce::FlexItem(owner.bitcrushToggle).withFlex(1.0f).withMargin(5));
    controlsBox.items.add (juce::FlexItem(bitcrushBox).withHeight(30).withMargin(5));
    
    controlsBox.items.add (juce::FlexItem(owner.downsampleSlider).withFlex(1.0f).withMargin(5));
    controlsBox.items.add (juce::FlexItem(owner.bitDepthSlider).withFlex(1.0f).withMargin(5));
    
    controlsBox.items.add (juce::FlexItem(owner.muteToggle).withHeight(30).withMargin(5));
    controlsBox.performLayout (ctrlRect);
    
    // 3. Soundboard
    auto sbRect = masterBox.items[2].currentBounds.toNearestInt();
    sbRect.removeFromTop(25);
    sbRect.reduce(10, 5);
    
    juce::FlexBox sbBox;
    sbBox.flexDirection = juce::FlexBox::Direction::row;
    sbBox.items.add (juce::FlexItem(owner.loadSoundButton).withFlex(1.0f).withMargin(juce::FlexItem::Margin(0, 5, 0, 0)));
    sbBox.items.add (juce::FlexItem(owner.playSoundButton).withFlex(1.0f).withMargin(juce::FlexItem::Margin(0, 0, 0, 5)));
    sbBox.performLayout (sbRect);
    
    // 4. Audio Settings
    auto settRect = masterBox.items[3].currentBounds.toNearestInt();
    settRect.removeFromTop(25);
    settRect.reduce(10, 5);
    
    if (owner.audioSetupComp != nullptr)
        owner.audioSetupComp->setBounds (settRect);
}

void MainComponent::sliderValueChanged (juce::Slider* slider)
{
    if (slider == &pitchSlider)
        currentPitchRatio = (float) pitchSlider.getValue();
}

void MainComponent::loadSoundFile()
{
    fileChooser = std::make_unique<juce::FileChooser> ("Select a sound file to play...",
                                                       juce::File{},
                                                       "*.wav;*.mp3;*.ogg");

    auto chooserFlags = juce::FileBrowserComponent::openMode 
                      | juce::FileBrowserComponent::canSelectFiles;

    fileChooser->launchAsync (chooserFlags, [this] (const juce::FileChooser& fc)
    {
        auto file = fc.getResult();

        if (file != juce::File{})
        {
            auto* reader = formatManager.createReaderFor (file);

            if (reader != nullptr)
            {
                std::unique_ptr<juce::AudioFormatReaderSource> newSource (new juce::AudioFormatReaderSource (reader, true));
                transportSource.setSource (newSource.get(), 0, nullptr, reader->sampleRate);                             
                readerSource.reset (newSource.release());
                loadSoundButton.setButtonText ("Loaded: " + file.getFileName());
            }
        }
    });
}
