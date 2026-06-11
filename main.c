//
// Included Files
//
#include "driverlib.h"
#include "device.h"
#include "board.h"
#include "math.h"

//
// Main
//

volatile float gain = 1.0f;

void main(void)
{
    // Device Initialization
    Device_init();


    //
    // Initializes PIE and clears PIE registers. Disables CPU interrupts.
    //
    Interrupt_initModule();
    //
    // Initializes the PIE vector table with pointers to the shell Interrupt
    // Service Routines (ISR).
    //
    Interrupt_initVectorTable();

    Board_init();

    //
    // Enable Global Interrupt (INTM) and realtime interrupt (DBGM)
    //
    EINT;
    ERTM;

    while(1)
    {
        DAC_setShadowValue(VCF_BASE, (uint16_t) (20));
        DAC_setShadowValue(VCA_BASE, (uint16_t) (20));
    }

}
