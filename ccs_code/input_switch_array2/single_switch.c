#include "driverlib.h"
#include "device.h"

//
// Defines
//
#define SAMPLE_COUNT    100  // Number of times to sample the switches
#define NUM_SWITCHES    1   // Number of switches (e.g., GPIO0)

//
// Globals
//
uint16_t switchResults[SAMPLE_COUNT][NUM_SWITCHES];  // Array to store samples for each switch
uint32_t switchPins[NUM_SWITCHES]={0};

//
// Function Prototypes
//
void initSwitchGPIOs(void);

//
// Main
//
void main(void)
{
    uint16_t sampleIndex = 0;
    uint16_t switchIndex = 0;

    Device_init();
    Device_initGPIO();
    Interrupt_initModule();
    Interrupt_initVectorTable();

    initSwitchGPIOs();

    EINT;
    ERTM;

    while(1)
    {
        // Collect SAMPLE_COUNT samples
        //for(sampleIndex = 0; sampleIndex < SAMPLE_COUNT; sampleIndex++)
     //   {
            for(switchIndex = 0; switchIndex < NUM_SWITCHES; switchIndex++)
            {
                switchResults[sampleIndex][switchIndex] = GPIO_readPin(switchPins[0]);
            }

            DEVICE_DELAY_US(10000);  // Optional delay (10ms)
        }

        //
        // At this point, switchResults[][] contains 100 samples of 4 switches.
        //
        //ESTOP0;  // Software breakpoint to examine switchResults[]
    }
}

//
// Initialize switch GPIOs (input pins)
//
void initSwitchGPIOs(void)
{
    uint16_t i;

    for(i = 0; i < NUM_SWITCHES; i++)
    {
        GPIO_setPinConfig(GPIO_0_GPIO0 + switchPins[i]);  // Map GPIO0, GPIO1, etc.
        GPIO_setDirectionMode(switchPins[i], GPIO_DIR_MODE_IN);  // Input
        GPIO_setPadConfig(switchPins[i], GPIO_PIN_TYPE_PULLUP);  // Optional pull-up
        GPIO_setQualificationMode(switchPins[i], GPIO_QUAL_SYNC);  // Synchronous input
    }
}

