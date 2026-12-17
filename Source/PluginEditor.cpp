
#include "PluginEditor.h"

NongnineClipperAudioProcessorEditor::NongnineClipperAudioProcessorEditor(
    NongnineClipperAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setSize(680, 430);

    styleKnob(drive);
    styleKnob(threshold);
    styleKnob(post);
    styleKnob(mix);

    auto add = [this](juce::Slider& s, juce::Label& l,
                      const juce::String& name)
    {
        addAndMakeVisible(s);

        l.setText(name, juce::dontSendNotification);
        l.setJustificationType(juce::Justification::centred);
        l.setColour(juce::Label::textColourId,
                    juce::Colour(0xfff4f0e8));
        l.setFont(juce::Font(juce::FontOptions(13.0f)));
        addAndMakeVisible(l);
    };

    add(drive, driveLabel, "DRIVE");
    add(threshold, thresholdLabel, "THRESHOLD");
    add(post, postLabel, "POST");
    add(mix, mixLabel, "MIX");

    driveAttachment = std::make_unique<Attachment>(
        processor.apvts, "drive", drive);

    thresholdAttachment = std::make_unique<Attachment>(
        processor.apvts, "threshold", threshold);

    postAttachment = std::make_unique<Attachment>(
        processor.apvts, "post", post);

    mixAttachment = std::make_unique<Attachment>(
        processor.apvts, "mix", mix);

    startTimerHz(30);
}

void NongnineClipperAudioProcessorEditor::styleKnob(juce::Slider& s)
{
    s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 82, 22);

    s.setColour(juce::Slider::rotarySliderFillColourId,
                juce::Colour(0xffff6038));
    s.setColour(juce::Slider::rotarySliderOutlineColourId,
                juce::Colour(0xff343434));
    s.setColour(juce::Slider::thumbColourId,
                juce::Colour(0xffd8ff4f));
    s.setColour(juce::Slider::textBoxTextColourId,
                juce::Colours::white);
    s.setColour(juce::Slider::textBoxBackgroundColourId,
                juce::Colour(0xff181818));
    s.setColour(juce::Slider::textBoxOutlineColourId,
                juce::Colour(0xff454545));
}

void NongnineClipperAudioProcessorEditor::timerCallback()
{
    wobble += 0.10f
        + processor.apvts.getRawParameterValue("drive")->load() * 0.018f;

    repaint();
}

void NongnineClipperAudioProcessorEditor::paint(juce::Graphics& g)
{
    using namespace juce;

    auto bounds = getLocalBounds().toFloat();

    g.fillAll(Colour(0xff090a09));

    g.setColour(Colour(0xff151715));
    g.fillRoundedRectangle(bounds.reduced(10.0f), 20.0f);

    // Header plate
    g.setColour(Colour(0xff202420));
    g.fillRoundedRectangle(22.0f, 20.0f, 636.0f, 112.0f, 14.0f);

    g.setColour(Colour(0xffd8ff4f));
    g.fillRoundedRectangle(22.0f, 20.0f, 6.0f, 112.0f, 3.0f);

    g.setColour(Colour(0xffff6038));
    g.setFont(Font(FontOptions(30.0f).withStyle("Bold")));
    g.drawText("NONGNINE", 42, 31, 300, 38, Justification::left);

    g.setColour(Colours::white);
    g.setFont(Font(FontOptions(14.0f).withStyle("Bold")));
    g.drawText("CLIPPER", 44, 70, 160, 22, Justification::left);

    g.setColour(Colour(0xff9a9f96));
    g.setFont(Font(FontOptions(10.5f).withStyle("Bold")));
    g.drawText("SOFT CLIP / SATURATION UNIT     •     V1.1",
               44, 98, 330, 16, Justification::left);

    // Animated mascot
    const float d =
        processor.apvts.getRawParameterValue("drive")->load();

    const float peak =
        processor.outputPeak.load(std::memory_order_relaxed);

    const float shake =
        std::sin(wobble * 2.2f) * (1.5f + d * 0.85f);

    const float cx = 570.0f;
    const float cy = 75.0f;

    const float squash =
        1.0f + 0.08f * std::sin(wobble * 3.0f);

    g.setColour(Colour(0xffd8ff4f));
    g.fillEllipse(cx - 37.0f + shake,
                  cy - 29.0f,
                  74.0f,
                  58.0f * squash);

    g.setColour(Colour(0xff101210));
    g.fillEllipse(cx - 21.0f + shake, cy - 11.0f, 13.0f, 19.0f);
    g.fillEllipse(cx + 8.0f + shake, cy - 11.0f, 13.0f, 19.0f);

    // Mouth drawn with JUCE Path instead of Graphics::drawArc
    Path mouth;

    const float mouthWidth = 25.0f;
    const float mouthHeight = 13.0f;
    const float mouthX = cx - 12.0f + shake;
    const float mouthY = cy + 5.0f;

    mouth.startNewSubPath(mouthX, mouthY);

    mouth.quadraticTo(
        mouthX + mouthWidth * 0.5f,
        mouthY + mouthHeight * (d > 8.0f ? 1.4f : 0.8f),
        mouthX + mouthWidth,
        mouthY
    );

    g.setColour(Colour(0xff101210));
    g.strokePath(
        mouth,
        PathStrokeType(3.0f,
                       PathStrokeType::curved,
                       PathStrokeType::rounded)
    );

    g.setColour(Colour(0xffff6038));
    g.setFont(Font(FontOptions(10.0f).withStyle("Bold")));

    g.drawText(
        d > 8.0f ? "BRO??!" : "HEHE",
        536, 111, 68, 14,
        Justification::centred
    );

    // Activity meter
    g.setColour(Colour(0xff090a09));
    g.fillRoundedRectangle(42.0f, 151.0f, 596.0f, 13.0f, 6.0f);

    const float meter = jlimit(0.0f, 1.0f, peak);

    g.setColour(
        meter > 0.96f
            ? Colour(0xffff6038)
            : Colour(0xffd8ff4f)
    );

    g.fillRoundedRectangle(
        42.0f, 151.0f,
        596.0f * meter, 13.0f,
        6.0f
    );

    g.setColour(Colour(0xff858b81));
    g.setFont(Font(FontOptions(9.5f).withStyle("Bold")));

    g.drawText("OUTPUT ACTIVITY",
               42, 168, 150, 14, Justification::left);

    g.drawText(
        meter > 0.96f ? "HOT! EASY..." : "SIGNAL LOOKING GOOD",
        450, 168, 188, 14, Justification::right
    );

    // Control panel
    g.setColour(Colour(0xff292d28));
    g.drawRoundedRectangle(28.0f, 192.0f, 624.0f, 178.0f, 13.0f, 1.0f);

    g.setColour(Colour(0xffd8ff4f));
    g.setFont(Font(FontOptions(11.0f).withStyle("Bold")));

    g.drawText("TWIST THE KNOBS",
               42, 382, 180, 16, Justification::left);

    g.setColour(Colour(0xff858b81));
    g.setFont(Font(FontOptions(10.0f)));

    g.drawText("TURN IT. CLIP IT. DON'T PANIC.",
               390, 382, 248, 16, Justification::right);
}

void NongnineClipperAudioProcessorEditor::resized()
{
    const int y = 207;
    const int w = 132;
    const int h = 145;
    const int gap = 18;
    const int start = 34;

    juce::Slider* sliders[] = {
        &drive, &threshold, &post, &mix
    };

    juce::Label* labels[] = {
        &driveLabel, &thresholdLabel, &postLabel, &mixLabel
    };

    for (int i = 0; i < 4; ++i)
    {
        const int x = start + i * (w + gap);

        labels[i]->setBounds(x, y, w, 22);
        sliders[i]->setBounds(x, y + 20, w, h);
    }
}
