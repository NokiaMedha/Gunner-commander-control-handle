//#############################################################################
//
// FILE:   can_switch_integration.c
//
// TITLE:  CAN Controlled Switches and Potentiometer Reading
//
//#############################################################################

#include "driverlib.h"
#include "device.h"

#define MSG_DATA_LENGTH    2
#define NUM_SWITCHES       4

volatile uint16_t rxMsgData[MSG_DATA_LENGTH];
volatile uint16_t txMsgData[MSG_DATA_LENGTH];
volatile uint32_t msgCount = 0;
volatile uint16_t potValue = 0;

// Define the GPIOs used as digital switches
const uint32_t switchGPIOs[NUM_SWITCHES] = {10, 11, 12, 13};

// Function prototypes
void initADC(void);
uint16_t readPotentiometer(void);
void updateSwitches(uint16_t data);
void initGPIOForSwitches(void);
void initCAN(void);

void main(void)
{
    Device_init();         // Initialize device clock and PLL
    Device_initGPIO();     // Initialize default GPIO states

    initGPIOForSwitches(); // Setup switch GPIOs
    initCAN();             // Setup CAN
    initADC();             // Setup ADC

    Interrupt_initModule();       // Setup PIE and CPU interrupts
    Interrupt_initVectorTable();  // Setup PIE vector table

    EINT;   // Enable Global Interrupt
    ERTM;   // Enable Realtime Interrupt

    for (;;)
    {
        if (CAN_readMessage(CANB_BASE, 2, (uint16_t *)rxMsgData))
        {
            msgCount++;

            // Update GPIOs based on received data
            updateSwitches(rxMsgData[0]);

            // Read the potentiometer
            potValue = readPotentiometer();

            // Send potentiometer reading back
            txMsgData[0] = potValue;
            txMsgData[1] = 0xA5A5;  // optional flag
            CAN_sendMessage(CANB_BASE, 1, MSG_DATA_LENGTH, (uint16_t *)txMsgData);
        }

        DEVICE_DELAY_US(100000); // delay ~100ms
    }
}

// Initialize GPIO pins as outputs for switches
void initGPIOForSwitches(void)
{
    int i;
    for (i = 0; i < NUM_SWITCHES; i++)
    {
        GPIO_setPadConfig(switchGPIOs[i], GPIO_PIN_TYPE_STD);
        GPIO_setDirectionMode(switchGPIOs[i], GPIO_DIR_MODE_OUT);
        GPIO_writePin(switchGPIOs[i], 0);
    }
}

// Set GPIO output states based on CAN data
void updateSwitches(uint16_t data)
{
    int i;
    for (i = 0; i < NUM_SWITCHES; i++)
    {
        GPIO_writePin(switchGPIOs[i], (data >> i) & 0x01);
    }
}

// Setup ADC to read potentiometer on ADCINA0
void initADC(void)
{
    ADC_enableConverter(ADCA_BASE);
    DEVICE_DELAY_US(1000); // Wait for ADC to power up

    ADC_setupSOC(ADCA_BASE, ADC_SOC_NUMBER0, ADC_TRIGGER_SW_ONLY,
                 ADC_CH_ADCIN0, 64);
    ADC_setInterruptSource(ADCA_BASE, ADC_INT_NUMBER1, ADC_SOC_NUMBER0);
    ADC_enableInterrupt(ADCA_BASE, ADC_INT_NUMBER1);
    ADC_clearInterruptStatus(ADCA_BASE, ADC_INT_NUMBER1);
}

// Trigger ADC conversion and return result
uint16_t readPotentiometer(void)
{
    ADC_forceSOC(ADCA_BASE, ADC_SOC_NUMBER0);

    while (!ADC_getInterruptStatus(ADCA_BASE, ADC_INT_NUMBER1)) {}
    ADC_clearInterruptStatus(ADCA_BASE, ADC_INT_NUMBER1);

    return ADC_readResult(ADCARESULT_BASE, ADC_SOC_NUMBER0);
}

// Initialize CANB peripheral
void initCAN(void)
{
    CAN_initModule(CANB_BASE);
    CAN_setBitRate(CANB_BASE, DEVICE_SYSCLK_FREQ, 500000, 20);

    // Configure TX message object (ID 0x100)
    CAN_setupMessageObject(CANB_BASE, 1, 0x100, CAN_MSG_FRAME_STD,
                           CAN_MSG_OBJ_TYPE_TX, 0, CAN_MSG_OBJ_NO_FLAGS,
                           MSG_DATA_LENGTH);

    // Configure RX message object (ID 0x200)
    CAN_setupMessageObject(CANB_BASE, 2, 0x200, CAN_MSG_FRAME_STD,
                           CAN_MSG_OBJ_TYPE_RX, 0, CAN_MSG_OBJ_NO_FLAGS,
                           MSG_DATA_LENGTH);

    CAN_startModule(CANB_BASE);
}
