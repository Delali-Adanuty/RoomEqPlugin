/**
 * @file RoomCorrectionTest.cpp
 * @author Van-Dyck Adanuty
 */

#include <gtest/gtest.h>
#include "RoomCorrection/PluginProcessor.h"

TEST(ProcessorTest, ConvolverMathematicalVerification)
{
    // 1. Instantiate the bare-bones DSP engine
    AudioPluginAudioProcessor processor;

    // 2. Mock a typical audio interface environment (44.1kHz, 512 samples)
    processor.prepareToPlay (44100.0, 512);

    // 3. Create an empty stereo audio buffer
    juce::AudioBuffer<float> buffer (2, 512);
    buffer.clear();

    // 4. Inject the Dirac Impulse into sample index 0
    buffer.setSample (0, 0, 1.0f); // Left Channel
    buffer.setSample (1, 0, 1.0f); // Right Channel

    // 5. Fire the Audio Thread
    juce::MidiBuffer midi;
    processor.processBlock (buffer, midi);

    // 6. Verify the math
    // Because we fed it an impulse, the output at sample 0 MUST be the
    // very first floating-point value of your inverse filter.
    // At the absolute minimum, we verify the engine passed audio and didn't output zero.
    float leftOutput  = buffer.getSample (0, 0);
    float rightOutput = buffer.getSample (1, 0);

    EXPECT_NE (leftOutput,  0.0f) << "Convolver output is dead silence. Filter failed to load or process.";
    EXPECT_NE (rightOutput, 0.0f) << "Convolver output is dead silence. Filter failed to load or process.";

    // Clean up
    processor.releaseResources();
}