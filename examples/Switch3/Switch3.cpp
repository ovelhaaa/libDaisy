/** Example of setting up a three way (ON-OFF-ON) switch and reading it's position 
 *  
 *  This will use D29, and D30 on the two outside legs of the switch.
 *  The center leg should be grounded.
 * 
 *  When the toggle is in the left position, the onboard USER LED will be off
 *  When the toggle is in the center position, the onboard USER LED will blink slowly
 *  When the toggle is in the right position, the onboard USER LED will blink quickly
 */
#include "daisy_seed.h"

/** This prevents us from having to type "daisy::" in front of a lot of things. */
using namespace daisy;

/** Global Hardware access */
DaisySeed hw;

/** Global Toggle object */
Switch3 toggle;

int main(void)
{
    /** Initialize our hardware */
    hw.Init();

    /** Initialize our Toggle */
    toggle.Init(seed::D29, seed::D30);

    /** Infinite Loop */
    while(1)
    {
        /** Use modulo to toggle the LED at specific intervals.
         *  slow_blink: 1Hz (1000ms period)
         *  fast_blink: 2Hz (500ms period)
         */
        uint32_t now = System::GetNow();
        bool slow_blink = (now % 1000) < 500;
        bool fast_blink = (now % 500) < 250;

        /** Read the toggle position, and to the expected blink action */
        switch(toggle.Read())
        {
            case Switch3::POS_LEFT: hw.SetLed(false); break;
            case Switch3::POS_CENTER: hw.SetLed(slow_blink); break;
            case Switch3::POS_RIGHT: hw.SetLed(fast_blink); break;
        }
    }
}