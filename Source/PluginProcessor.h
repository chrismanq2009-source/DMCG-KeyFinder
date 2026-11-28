
#pragma once

#include <JuceHeader.h>

class DMCGKeyFinderAudioProcessor : public juce::AudioProcessor
{
public:
    DMCGKeyFinderAudioProcessor();

    ~DMCGKeyFinderAudioProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;

    void releaseResources() override;

    bool isBusesLayoutSupported(
        const BusesLayout& layouts) const override;

    void processBlock(
        juce::AudioBuffer<float>&,
        juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;

    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;

    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& name) override;

    void getStateInformation(
        juce::MemoryBlock& destData) override;

    void setStateInformation(
        const void* data, int sizeInBytes) override;

    juce::String getDetectedKey() const;
    juce::String getDetectedScale() const;
    double getDetectedBPM() const;

private:
    void analyzeAudio();

    juce::AudioBuffer<float> analysisBuffer;

    juce::CriticalSection analysisLock;

    double currentSampleRate = 44100.0;

    juce::String detectedKey = "--";
    juce::String detectedScale = "--";

    double detectedBPM = 0.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(
        DMCGKeyFinderAudioProcessor
    )
};
