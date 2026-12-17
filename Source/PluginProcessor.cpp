#include "PluginProcessor.h"
#include "PluginEditor.h"

NongnineClipperAudioProcessor::NongnineClipperAudioProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout
NongnineClipperAudioProcessor::createParameterLayout()
{
    using namespace juce;
    std::vector<std::unique_ptr<RangedAudioParameter>> p;
    p.push_back(std::make_unique<AudioParameterFloat>("drive", "DRIVE",
        NormalisableRange<float>(1.0f, 12.0f, 0.01f, 0.5f), 2.0f));
    p.push_back(std::make_unique<AudioParameterFloat>("threshold", "THRESHOLD",
        NormalisableRange<float>(0.10f, 1.0f, 0.001f), 0.75f));
    p.push_back(std::make_unique<AudioParameterFloat>("post", "POST",
        NormalisableRange<float>(-18.0f, 12.0f, 0.01f), 0.0f));
    p.push_back(std::make_unique<AudioParameterFloat>("mix", "MIX",
        NormalisableRange<float>(0.0f, 100.0f, 0.1f), 100.0f));
    return { p.begin(), p.end() };
}

void NongnineClipperAudioProcessor::prepareToPlay(double, int) {}

bool NongnineClipperAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto in = layouts.getMainInputChannelSet();
    const auto out = layouts.getMainOutputChannelSet();
    return in == out && (in == juce::AudioChannelSet::mono() || in == juce::AudioChannelSet::stereo());
}

void NongnineClipperAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                                  juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int channels = getTotalNumInputChannels();
    const int samples = buffer.getNumSamples();

    const float drive = apvts.getRawParameterValue("drive")->load();
    const float threshold = apvts.getRawParameterValue("threshold")->load();
    const float post = juce::Decibels::decibelsToGain(apvts.getRawParameterValue("post")->load());
    const float mix = apvts.getRawParameterValue("mix")->load() * 0.01f;
    const float knee = threshold * 0.25f;
    const float linearEnd = threshold - knee;

    float blockPeak = 0.0f;
    for (int ch = 0; ch < channels; ++ch)
    {
        auto* data = buffer.getWritePointer(ch);
        for (int i = 0; i < samples; ++i)
        {
            const float dry = data[i];
            const float driven = dry * drive;
            const float a = std::abs(driven);
            float clipped = driven;

            if (a > linearEnd)
            {
                const float distance = a - linearEnd;
                const float shaped = threshold - knee * std::exp(-distance / knee);
                clipped = std::copysign(shaped, driven);
            }

            const float wet = clipped * post;
            data[i] = dry + (wet - dry) * mix;
            blockPeak = juce::jmax(blockPeak, std::abs(data[i]));
        }
    }

    outputPeak.store(blockPeak, std::memory_order_relaxed);

    for (int ch = channels; ch < getTotalNumOutputChannels(); ++ch)
        buffer.clear(ch, 0, samples);
}

juce::AudioProcessorEditor* NongnineClipperAudioProcessor::createEditor()
{
    return new NongnineClipperAudioProcessorEditor(*this);
}

void NongnineClipperAudioProcessor::getStateInformation(juce::MemoryBlock& dest)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, dest);
}

void NongnineClipperAudioProcessor::setStateInformation(const void* data, int size)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, size));
    if (xml && xml->hasTagName(apvts.state.getType()))
        apvts.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new NongnineClipperAudioProcessor();
}
