## 2026-11-27

- Create a new class derived from `juce::Component`.
- Fill the entire component background in `paint()`.
- Create four instances as members of `HelloJuceAudioProcessorEditor`.
- Advanced task — use a different colour for each instance.
- Add all four instances in the editor constructor using `addAndMakeVisible()` once per instance.
- Define `HelloJuceAudioProcessorEditor::resized()`.
- Position and size each instance with `instance.setBounds(x, y, width, height)` inside `resized()`.
