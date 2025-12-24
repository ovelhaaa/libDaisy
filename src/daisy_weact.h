#pragma once
#ifndef DSY_WEACT_H
#define DSY_WEACT_H

#include "daisy.h"

namespace daisy
{
/**
   @brief Support for WeAct Mini Core STM32H743VIT6 Board
   @ingroup boards
*/
class DaisyWeAct
{
  public:
    DaisyWeAct() {}
    ~DaisyWeAct() {}

    /**
    Initializes the board and the following peripherals:
    - Internal Flash/System Clock (480MHz)
    - SAI1 for Audio (PCM1808/PCM5102)
    - USB (Internal FS)
    - LED (PE3 - Shared with Audio RX)
    */
    void Init(bool boost = false);

    /**
    Deinitializes all peripherals.
    */
    void DeInit();

    /**
    Wait some ms before going on.
    \param del Delay time in ms.
    */
    void DelayMs(size_t del);

    /** Begins the audio for the builtin audio.
    */
    void StartAudio(AudioHandle::InterleavingAudioCallback cb);

    /** Begins the audio for the builtin audio.
    */
    void StartAudio(AudioHandle::AudioCallback cb);

    /** Changes to a new interleaved callback
     */
    void ChangeAudioCallback(AudioHandle::InterleavingAudioCallback cb);

    /** Changes to a new multichannel callback
     */
    void ChangeAudioCallback(AudioHandle::AudioCallback cb);

    /** Stops the audio if it is running. */
    void StopAudio();

    /** Updates the Audio Sample Rate, and reinitializes.
     ** Audio must be stopped for this to work.
     */
    void SetAudioSampleRate(SaiHandle::Config::SampleRate samplerate);

    /** Returns the audio sample rate in Hz as a floating point number.
     */
    float AudioSampleRate();

    /** Sets the number of samples processed per channel by the audio callback.
     */
    void SetAudioBlockSize(size_t blocksize);

    /** Returns the number of samples per channel in a block of audio. */
    size_t AudioBlockSize();

    /** Returns the rate in Hz that the Audio callback is called */
    float AudioCallbackRate() const;

    /** Sets the state of the built in LED (PE3)
     *  Note: PE3 is also SAI1_RX (Audio Input).
     *  If audio is active, this may have no effect or conflict.
     */
    void SetLed(bool state);

    /** Print formatted debug log message
     */
    template <typename... VA>
    static void Print(const char* format, VA... va)
    {
        Log::Print(format, va...);
    }

    /** Print formatted debug log message with automatic line termination
    */
    template <typename... VA>
    static void PrintLine(const char* format, VA... va)
    {
        Log::PrintLine(format, va...);
    }

    /** Start the logging session. Optionally wait for terminal connection before proceeding.
    */
    static void StartLog(bool wait_for_pc = false)
    {
        Log::StartLog(wait_for_pc);
    }

    AudioHandle        audio_handle;
    UsbHandle          usb_handle;
    GPIO               led;
    System             system;

  private:
    /** Local shorthand for debug log destination
    */
    using Log = Logger<LOGGER_INTERNAL>;

    void ConfigureAudio();
    float callback_rate_;

    SaiHandle sai_1_handle_;
};

/** weact namespace contains pinout constants
 */
namespace weact
{
    /** LED (Active Low) */
    constexpr Pin LED = Pin(PORTE, 3);

    /** Button (Active Low) */
    constexpr Pin KEY = Pin(PORTC, 13);

    /** Audio Pins (SAI1) */
    constexpr Pin SAI1_MCLK = Pin(PORTE, 2);
    constexpr Pin SAI1_SCK  = Pin(PORTE, 5);
    constexpr Pin SAI1_FS   = Pin(PORTE, 4);
    constexpr Pin SAI1_SD_A = Pin(PORTE, 6); /* TX */
    constexpr Pin SAI1_SD_B = Pin(PORTE, 3); /* RX - Shared with LED */

} // namespace weact

} // namespace daisy

#endif
