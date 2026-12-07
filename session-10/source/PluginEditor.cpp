#include "PluginEditor.h"

HelloJuceAudioProcessorEditor::HelloJuceAudioProcessorEditor(HelloJuceAudioProcessor& processor)
    : AudioProcessorEditor(processor)
{
    DBG ("HEEEEY");
    
    addAndMakeVisible (shapes.add (new ExampleComponent (juce::Colours::red)));
    addAndMakeVisible (shapes.add (new ExampleComponent (juce::Colours::blue)));
    addAndMakeVisible (shapes.add (new ExampleComponent (juce::Colours::green)));
    // addAndMakeVisible (shapes.add (new ExampleComponent (juce::Colours::yellow)));
    
    setSize(400, 240);
}

void HelloJuceAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::darkslategrey);
    g.setColour(juce::Colours::white);
    g.setFont(juce::FontOptions(32.0f));
    g.drawText("Hello JUCE", getLocalBounds(), juce::Justification::centred);
}

void HelloJuceAudioProcessorEditor::resized ()
{
    int numColumns = 2;
    int numRows = (int)ceil(shapes.size () / (float)numColumns);

    auto bounds = getLocalBounds ();
    
    auto wShape = bounds.getWidth () / numColumns;
    auto hShape = bounds.getHeight () / numRows;

    int shapeIndex = 0;
    
    for (int x = 0; x < numColumns; x++)
    {
        auto columnBounds = bounds.removeFromLeft (wShape);

        for (int y = 0; y < numRows; y++)
        {
            // ShapeComponent *
            auto shape = shapes[shapeIndex++];

            if (shape == nullptr)
                continue; // 

            auto sBounds = columnBounds.removeFromTop (hShape);

            shape->setBounds (sBounds);
        }
    }
}

ShapeComponent::ShapeComponent (juce::Colour backgroundColour_)
:
backgroundColour (backgroundColour_)
{
    
}

void ShapeComponent::paint (juce::Graphics& g)
{
    paintShape (g);
}

