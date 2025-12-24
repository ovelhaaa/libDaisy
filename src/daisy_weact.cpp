#include "daisy_weact.h"

using namespace daisy;

// Public Initialization

void DaisyWeAct::Init(bool boost)
{
    System::Config syscfg;
    boost ? syscfg.Boost() : syscfg.Defaults();

    // Configure the built-in GPIOs.
    GPIO::Config &led_config       = led.GetConfig();

    led_config.pin  = weact::LED;
    led_config.mode = GPIO::Mode::OUTPUT;

    system.Init(syscfg);

    led.Init(led.GetConfig());

    ConfigureAudio();

    callback_rate_ = AudioSampleRate() / AudioBlockSize();

    // USB Init if needed (FS Internal)
    usb_handle.Init(UsbHandle::FS_INTERNAL);
}

void DaisyWeAct::DeInit()
{
    system.DeInit();
}

void DaisyWeAct::DelayMs(size_t del)
{
    system.Delay(del);
}

void DaisyWeAct::StartAudio(AudioHandle::InterleavingAudioCallback cb)
{
    audio_handle.Start(cb);
}

void DaisyWeAct::StartAudio(AudioHandle::AudioCallback cb)
{
    audio_handle.Start(cb);
}

void DaisyWeAct::ChangeAudioCallback(AudioHandle::InterleavingAudioCallback cb)
{
    audio_handle.ChangeCallback(cb);
}

void DaisyWeAct::ChangeAudioCallback(AudioHandle::AudioCallback cb)
{
    audio_handle.ChangeCallback(cb);
}

void DaisyWeAct::StopAudio()
{
    audio_handle.Stop();
}

void DaisyWeAct::SetAudioSampleRate(SaiHandle::Config::SampleRate samplerate)
{
    audio_handle.SetSampleRate(samplerate);
    callback_rate_ = AudioSampleRate() / AudioBlockSize();
}

float DaisyWeAct::AudioSampleRate()
{
    return audio_handle.GetSampleRate();
}

void DaisyWeAct::SetAudioBlockSize(size_t blocksize)
{
    audio_handle.SetBlockSize(blocksize);
    callback_rate_ = AudioSampleRate() / AudioBlockSize();
}

size_t DaisyWeAct::AudioBlockSize()
{
    return audio_handle.GetConfig().blocksize;
}

float DaisyWeAct::AudioCallbackRate() const
{
    return callback_rate_;
}

void DaisyWeAct::SetLed(bool state)
{
    // LED is Active Low on WeAct
    // Warning: PE3 is also SAI1_SD_B (Audio RX).
    // Toggling this while using Audio Input will cause interference.
    led.Write(!state);
}

// Private Implementation

void DaisyWeAct::ConfigureAudio()
{
    // SAI1 -- Peripheral
    // Configure
    SaiHandle::Config sai_config;
    sai_config.periph          = SaiHandle::Config::Peripheral::SAI_1;
    sai_config.sr              = SaiHandle::Config::SampleRate::SAI_48KHZ;
    sai_config.bit_depth       = SaiHandle::Config::BitDepth::SAI_24BIT;
    sai_config.a_sync          = SaiHandle::Config::Sync::MASTER;
    sai_config.b_sync          = SaiHandle::Config::Sync::SLAVE;

    sai_config.pin_config.fs   = weact::SAI1_FS;
    sai_config.pin_config.mclk = weact::SAI1_MCLK;
    sai_config.pin_config.sck  = weact::SAI1_SCK;

    // Data Line Directions
    sai_config.a_dir         = SaiHandle::Config::Direction::TRANSMIT;
    sai_config.pin_config.sa = weact::SAI1_SD_A;
    sai_config.b_dir         = SaiHandle::Config::Direction::RECEIVE;
    sai_config.pin_config.sb = weact::SAI1_SD_B;

    // Initialize SAI
    sai_1_handle_.Init(sai_config);

    // Audio Handle Init
    AudioHandle::Config audio_config;
    audio_config.blocksize  = 48;
    audio_config.samplerate = SaiHandle::Config::SampleRate::SAI_48KHZ;
    audio_config.postgain   = 1.f;
    audio_handle.Init(audio_config, sai_1_handle_);
}
