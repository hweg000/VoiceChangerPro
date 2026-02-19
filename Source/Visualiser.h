/*
  ==============================================================================

    Visualiser.h
    Real-time Audio Oscilloscope

  ==============================================================================
*/

#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_graphics/juce_graphics.h>

class AudioVisualiser : public juce::Component, public juce::Timer
{
public:
    AudioVisualiser()
    {
        startTimerHz (60); // Repaint at 60 FPS
    }
    
    void pushBuffer (const float* samples, int numSamples)
    {
        // Simple downsampling/decimation if needed, or just circular buffer
        for (int i = 0; i < numSamples; ++i)
        {
            sampleBuffer[writePos] = samples[i];
            writePos = (writePos + 1) % bufferSize;
        }
    }
    
    void timerCallback() override
    {
        repaint();
    }
    
    void paint (juce::Graphics& g) override
    {
        // 1. Background (Glass/Dark)
        g.fillAll (juce::Colour (0xff101010)); // Very dark grey
        
        // Grid Lines
        g.setColour (juce::Colours::cyan.withAlpha (0.1f));
        g.drawHorizontalLine (getHeight() / 2, 0, (float)getWidth());
        
        // 2. Waveform Path
        juce::Path wavePath;
        
        // We want to draw the *latest* N samples that fit on screen.
        // Let's draw the last 'getWidth()' samples roughly.
        // A simple oscilloscope trigger would be better, but a rolling view is fine for this V1.
        
        int samplesToDraw = getWidth(); 
        if (samplesToDraw > bufferSize) samplesToDraw = bufferSize;
        
        int readIndex = writePos - samplesToDraw;
        if (readIndex < 0) readIndex += bufferSize;
        
        wavePath.startNewSubPath (0, getHeight() / 2.0f);
        
        float scaleY = getHeight() / 2.5f; // Leave some headroom
        float centerY = getHeight() / 2.0f;
        
        for (int x = 0; x < samplesToDraw; ++x)
        {
            float sample = sampleBuffer[readIndex];
            sample *= 5.0f; // Keep sensitivity
            
            // Quantize sample to make it look 8-bit? 
            // sample = round(sample * 10.0f) / 10.0f; // Optional
            
            if (sample > 1.0f) sample = 1.0f;
            if (sample < -1.0f) sample = -1.0f;
            
            float y = centerY - (sample * scaleY);
            
            // Draw discrete steps (histogram style) or just lineTo
            // For true retro oscilloscope, just a bright line is fine.
            wavePath.lineTo ((float)x, y);
            
            readIndex++;
            if (readIndex >= bufferSize) readIndex = 0;
        }
        
        // Retro Style: Single Bright Green Line
        g.setColour (juce::Colours::lime);
        g.strokePath (wavePath, juce::PathStrokeType (2.0f)); // No curved joins

    }

private:
    static const int bufferSize = 2048; // Enough for a short history
    float sampleBuffer[bufferSize] = {0.0f};
    int writePos = 0;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AudioVisualiser)
};
