#pragma once
#include "../PluginProcessor.h"
#include "VFCSLookAndFeel.h"
#include "../DSP/Renderer.h"

// Antes / después de la última zona pintada con el efecto elegido
class ResultView : public juce::Component
{
public:
    explicit ResultView (VFCSProcessor& p) : processor (p) {}
    void paint (juce::Graphics&) override;
    int effect = 0;
private:
    VFCSProcessor& processor;
};

class VFCSWaveform : public juce::Component
{
public:
    explicit VFCSWaveform (VFCSProcessor& p) : processor (p) { setMouseCursor (juce::MouseCursor::CrosshairCursor); }
    void paint (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseMove (const juce::MouseEvent& e) override { hover = sampleAt (e.position.x); }
    void mouseExit (const juce::MouseEvent&) override { hover = -1; }
    void refreshWords();
    void mouseDoubleClick (const juce::MouseEvent&) override { zoomed = false; repaint(); }
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;

    int effect = 0; // único efecto seleccionado
private:
    juce::Range<int> view() const;
    int sampleAt (float x) const;
    float xFor (int sample) const;

    VFCSProcessor& processor;
    std::vector<juce::Range<float>> peaks;
    juce::Range<int> zoom, cached, drag;
    int cachedRevision = -1, anchor = 0, hover = -1, wordRevision = -1;
    std::vector<juce::Range<int>> words;
    bool zoomed = false;
};
