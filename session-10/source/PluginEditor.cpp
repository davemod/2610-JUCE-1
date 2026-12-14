#include "PluginEditor.h"

HelloJuceAudioProcessorEditor::HelloJuceAudioProcessorEditor(HelloJuceAudioProcessor& processor)
    : AudioProcessorEditor(processor)
{
    DBG ("HEEEEY");
    
    addAndMakeVisible (shapes.add (new CircleComponent (juce::Colours::red)));
    addAndMakeVisible (shapes.add (new SquareComponent (juce::Colours::blue)));
    addAndMakeVisible (shapes.add (new CircleComponent (juce::Colours::green)));
    addAndMakeVisible (shapes.add (new SquareComponent (juce::Colours::yellow)));
    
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


// ===============================================================================
// ===============================================================================
ShapeComponent::ShapeComponent (juce::String name_, juce::Colour backgroundColour_)
:
name (name_),
backgroundColour (backgroundColour_)
{
    
}

void ShapeComponent::paint (juce::Graphics& g)
{
    paintShape (g);
}

void ShapeComponent::mouseDown (const juce::MouseEvent& e)
{
    DBG ("Clicked " + name);
    
    // fadeOut() hides this component immediately and fades a temporary copy.
    // The hidden shape cannot receive a second click to reach the fadeIn() branch.
    // A visible control in the editor could call fadeIn() to bring the shape back.
    if (getAlpha () >= 1.)
        animator.fadeOut (this, 500);
    else
        animator.fadeIn (this, 500);
}


// ===============================================================================
// ===============================================================================
CircleComponent::CircleComponent (juce::Colour backgroundColour)
:
ShapeComponent ("Circle", backgroundColour)
{

}

void CircleComponent::paintShape (juce::Graphics& g)
{
    /** Rectangle<float> */
    auto bounds = getLocalBounds ().toFloat ();
    
    /** int */
    auto size = juce::jmin (getWidth (), getHeight ());

    g.setColour (backgroundColour);
    
    g.fillEllipse (bounds.withSizeKeepingCentre (size, size).reduced (2));
    // g.drawEllipse (bounds.withSizeKeepingCentre (size, size).reduced ((2)), (1.f));
}

// ===============================================================================
// ===============================================================================
SquareComponent::SquareComponent (juce::Colour backgroundColour)
:
ShapeComponent ("Square", backgroundColour)
{
    
}

void SquareComponent::paintShape (juce::Graphics& g)
{
    /** Rectangle<float> */
    auto bounds = getLocalBounds ().toFloat ();
    
    /** int */
    auto size = juce::jmin (getWidth (), getHeight ());

    g.setColour (backgroundColour);
    
    // 
    g.fillRect (bounds.withSizeKeepingCentre (size, size).reduced (2));
}
