/*
  ==============================================================================

    StyleSheet.h
    Pixel Art / Retro LookAndFeel for Voice Changer Pro

  ==============================================================================
*/

#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_graphics/juce_graphics.h>

class PixelLookAndFeel : public juce::LookAndFeel_V4
{
public:
    PixelLookAndFeel()
    {
        // --- RETRO PALETTE ---
        const auto black      = juce::Colour (0xff000000);
        const auto darkGrey   = juce::Colour (0xff202020); 
        const auto brightGreen= juce::Colour (0xff00ff00); // Terminal Green
        const auto rawWhite   = juce::Colour (0xffffffff);
        
        // Window
        setColour (juce::ResizableWindow::backgroundColourId, black);
        
        // Sliders
        setColour (juce::Slider::thumbColourId, brightGreen);
        setColour (juce::Slider::rotarySliderFillColourId, brightGreen);
        setColour (juce::Slider::rotarySliderOutlineColourId, darkGrey);
        setColour (juce::Slider::textBoxTextColourId, brightGreen);
        setColour (juce::Slider::textBoxOutlineColourId, darkGrey);
        setColour (juce::Slider::textBoxBackgroundColourId, black); // High contrast text box
        
        // ComboBox & Menus
        setColour (juce::ComboBox::backgroundColourId, black);
        setColour (juce::ComboBox::outlineColourId, brightGreen);
        setColour (juce::ComboBox::arrowColourId, brightGreen);
        setColour (juce::ComboBox::textColourId, brightGreen);
        
        setColour (juce::PopupMenu::backgroundColourId, black);
        setColour (juce::PopupMenu::highlightedBackgroundColourId, brightGreen);
        setColour (juce::PopupMenu::highlightedTextColourId, black); // Inverted on hover
        setColour (juce::PopupMenu::textColourId, brightGreen);
        
        // Buttons
        setColour (juce::TextButton::buttonColourId, black);
        setColour (juce::TextButton::buttonOnColourId, brightGreen);
        setColour (juce::TextButton::textColourOffId, brightGreen); 
        setColour (juce::TextButton::textColourOnId, black);
        
        // Text
        setColour (juce::Label::textColourId, brightGreen);
        setColour (juce::ToggleButton::textColourId, brightGreen);
        setColour (juce::ToggleButton::tickColourId, brightGreen);
        
        // Set Default Font
        setDefaultSansSerifTypefaceName("Consolas");
    }
    
    // --- PIXEL DRAWING ---
    
    // No rounded corners allowed!
    
    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height, float sliderPos,
                           const float rotaryStartAngle, const float rotaryEndAngle, juce::Slider& slider) override
    {
        auto bounds = juce::Rectangle<int> (x, y, width, height).toFloat();
        auto radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) / 2.0f;
        auto center = bounds.getCentre();
        auto toAngle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
        
        // Background Square instead of circle
        g.setColour (findColour (juce::Slider::rotarySliderOutlineColourId));
        g.drawRect (center.x - radius, center.y - radius, radius * 2, radius * 2, 2.0f);
        
        // "Fill" Square (Progress bar style but radial? No, let's do a classic filled arc but aliased)
        // Actually, let's do a "Pointer" made of a line.
        
        g.setColour (findColour (juce::Slider::thumbColourId));
        juce::Path p;
        p.addRectangle (-2.0f, -radius, 4.0f, radius + 2.0f);
        p.applyTransform (juce::AffineTransform::rotation (toAngle).translated (center));
        g.fillPath (p);
        
        // Center Box
        g.fillRect (center.x - 5.0f, center.y - 5.0f, 10.0f, 10.0f);
    }
    
    void drawButtonBackground (juce::Graphics& g, juce::Button& button, const juce::Colour& backgroundColour,
                               bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override
    {
        auto bounds = button.getLocalBounds().toFloat();
        auto baseColour = backgroundColour;
        
        if (shouldDrawButtonAsDown)
            baseColour = findColour (juce::TextButton::buttonOnColourId);
        else if (shouldDrawButtonAsHighlighted)
            baseColour = findColour (juce::TextButton::buttonOnColourId).withAlpha(0.2f);
            
        g.setColour (baseColour);
        g.fillRect (bounds);
        
        // Thick Pixel Border
        g.setColour (findColour (juce::TextButton::textColourOffId));
        g.drawRect (bounds, 2.0f); // Hard edges
    }
    
    void drawToggleButton (juce::Graphics& g, juce::ToggleButton& button,
                           bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override
    {
        auto fontSize = juce::jmin (15.0f, (float) button.getHeight() * 0.75f);
        auto tickWidth = fontSize * 1.1f;
        
        // Draw Text
        g.setColour (button.findColour (juce::ToggleButton::textColourId));
        g.setFont (fontSize);
        
        g.drawFittedText (button.getButtonText(),
                          button.getLocalBounds().withTrimmedLeft (juce::roundToInt (tickWidth) + 10)
                                                 .withTrimmedRight (2),
                          juce::Justification::centredLeft, 10);
                          
        // Draw Pixel Checkbox
        auto tickBounds = juce::Rectangle<float> (0, (button.getHeight() - tickWidth) * 0.5f, tickWidth, tickWidth);
        
        g.setColour (findColour (juce::ToggleButton::tickColourId));
        g.drawRect (tickBounds, 2.0f); // Box
        
        if (button.getToggleState())
        {
            // Filled Box inside
            g.fillRect (tickBounds.reduced (4.0f));
        }
    }
    
    void drawComboBox (juce::Graphics& g, int width, int height, bool isButtonDown,
                       int buttonX, int buttonY, int buttonW, int buttonH,
                       juce::ComboBox& box) override
    {
        auto cornerSize = 0.0f; // Square
        juce::Rectangle<int> boxBounds (0, 0, width, height);

        g.setColour (box.findColour (juce::ComboBox::backgroundColourId));
        g.fillRect (boxBounds.toFloat());

        g.setColour (box.findColour (juce::ComboBox::outlineColourId));
        g.drawRect (boxBounds.toFloat(), 2.0f);

        // Arrow is a triangle block
        juce::Path p;
        p.addTriangle (buttonX + buttonW * 0.5f, buttonY + buttonH * 0.7f,
                       buttonX + buttonW * 0.7f, buttonY + buttonH * 0.3f,
                       buttonX + buttonW * 0.3f, buttonY + buttonH * 0.3f);
                       
        g.setColour (box.findColour (juce::ComboBox::arrowColourId));
        g.fillPath (p);
    }
    
    // Override to ensure ComboBox menu is also squared
    void drawPopupMenuBackground (juce::Graphics& g, int width, int height) override
    {
        g.setColour (findColour (juce::PopupMenu::backgroundColourId));
        g.fillRect (0, 0, width, height);
        
        g.setColour (findColour (juce::ComboBox::outlineColourId));
        g.drawRect (0.0f, 0.0f, (float)width, (float)height, 2.0f);
    }
};
