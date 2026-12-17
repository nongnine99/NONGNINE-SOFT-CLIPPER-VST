#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class NongnineClipperAudioProcessorEditor : public juce::AudioProcessorEditor,
                                            private juce::Timer
{
public:
    explicit NongnineClipperAudioProcessorEditor(NongnineClipperAudioProcessor&);
    ~NongnineClipperAudioProcessorEditor() override = default;
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void styleKnob(juce::Slider&);
    NongnineClipperAudioProcessor& processor;
    juce::Slider drive, threshold, post, mix;
    juce::Label driveLabel, thresholdLabel, postLabel, mixLabel;
    using Attachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<Attachment> driveAttachment, thresholdAttachment, postAttachment, mixAttachment;
    float wobble = 0.0f;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(NongnineClipperAudioProcessorEditor)
};
