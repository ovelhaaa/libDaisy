#include "daisy_weact.h"

using namespace daisy;

DaisyWeAct hw;

void AudioCallback(AudioHandle::InterleavingInputBuffer  in,
                   AudioHandle::InterleavingOutputBuffer out,
                   size_t                                size)
{
    // Pass-through Audio
    for(size_t i = 0; i < size; i += 2)
    {
        out[i]     = in[i];
        out[i + 1] = in[i + 1];
    }
}

int main(void)
{
    // Initialize Hardware
    hw.Init();

    // Start Audio
    hw.SetAudioBlockSize(4);
    hw.StartAudio(AudioCallback);

    // Blink LED
    bool state = false;
    while(1)
    {
        hw.SetLed(state);
        state = !state;
        hw.DelayMs(500);
    }
}
