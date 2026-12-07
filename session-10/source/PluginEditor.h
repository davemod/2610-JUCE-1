#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
class ShapeComponent : public juce::Component
{
public:
    ShapeComponent (juce::Colour backgroundColour);

    // The "= 0" marks paintShape() as pure virtual and makes ShapeComponent abstract.
    // An abstract class can serve as a base class, but you cannot create an instance
    // of it directly. Each concrete shape must provide or inherit a paintShape() override.
    virtual void paintShape (Graphics& g) = 0;

    // This virtual function has a default implementation that does nothing.
    // A derived class can use it as written or override it to provide its own behaviour.
    virtual void normalVirtualFunction () {}

private:
    void paint (Graphics& g) override;
    juce::Colour backgroundColour;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ShapeComponent)
};

class ExampleComponent : public ShapeComponent
{
public:
    using ShapeComponent::ShapeComponent;

    void paintShape (juce::Graphics&) override {}
};

class HelloJuceAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit HelloJuceAudioProcessorEditor(HelloJuceAudioProcessor&);
    void paint(juce::Graphics&) override;
    void resized () override;

private:
    juce::OwnedArray<ShapeComponent> shapes;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HelloJuceAudioProcessorEditor)
};
