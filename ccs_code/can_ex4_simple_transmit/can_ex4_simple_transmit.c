//#############################################################################
//
// FILE:   can_ex4_simple_transmit.c
//
// TITLE:   CAN simple External Transmit Example
//
//! \addtogroup driver_example_list
//! <h1> CAN-A External Transmit </h1>
//!
//! This example initializes CAN module A for external communication.
//! CAN-A module is setup to transmit data for "n" number of times,
//! where "n" is the value of TXCOUNT. Another CAN node configured for the
//! same bit-rate is needed to provide the ACK. No interrupts are used.
//!
//! \b Hardware \b Required \n
//!  - A C2000 board with CAN transceiver and another CAN node configured
//!    for the same bit-rate to provide the ACK.
//!
//! \b Watch \b Variables \n
//!  - TXCOUNT - Adjust to set the number of messages to be transmitted
//!  - txMsgCount - A counter for the number of messages sent
//!  - txMsgData - An array with the data being sent
//!
//
//#############################################################################
//
// $Release Date:  $
// $Copyright:
// Copyright (C) 2013-2022 Texas Instruments Incorporated - http://www.ti.com/
//
// Redistribution and use in source and binary forms, with or without 
// modification, are permitted provided that the following conditions 
// are met:
// 
//   Redistributions of source code must retain the above copyright 
//   notice, this list of conditions and the following disclaimer.
// 
//   Redistributions in binary form must reproduce the above copyright
//   notice, this list of conditions and the following disclaimer in the 
//   documentation and/or other materials provided with the   
//   distribution.
// 
//   Neither the name of Texas Instruments Incorporated nor the names of
//   its contributors may be used to endorse or promote products derived
//   from this software without specific prior written permission.
// 
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS 
// "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT 
// LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
// A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT 
// OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, 
// SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT 
// LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
// DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
// THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT 
// (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE 
// OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
// $
//#############################################################################

//
// Included Files
////
//#include "driverlib.h"
//#include "device.h"
//
////
//// Defines
////
//#define TXCOUNT  100000
//#define MSG_DATA_LENGTH    8
//#define TX_MSG_OBJ_ID      1
//
////
//// Globals
////
//volatile unsigned long i;
//volatile uint32_t txMsgCount = 0;
//uint16_t txMsgData[8];
//
////
//// Main
////
//void main(void)
//{
//    //
//    // Initialize device clock and peripherals
//    //
//    Device_init();
//
//    //
//    // Initialize GPIO and configure GPIO pins for CANTX/CANRX
//    // on module A
//    //
//    Device_initGPIO();
//    GPIO_setPinConfig(DEVICE_GPIO_CFG_CANRXA);
//    GPIO_setPinConfig(DEVICE_GPIO_CFG_CANTXA);
//
//    //
//    // Initialize the CAN controllers
//    //
//    CAN_initModule(CANA_BASE);
//
//    //
//    // Set up the CAN bus bit rate to 500kHz for each module
//    // Refer to the Driver Library User Guide for information on how to set
//    // tighter timing control. Additionally, consult the device data sheet
//    // for more information about the CAN module clocking.
//    //
//    CAN_setBitRate(CANA_BASE, DEVICE_SYSCLK_FREQ, 500000, 16);
//
//    //
//    // Initialize the transmit message object used for sending CAN messages.
//    // Message Object Parameters:
//    //      CAN Module: A
//    //      Message Object ID Number: 1
//    //      Message Identifier: 0x95555555
//    //      Message Frame: Extended
//    //      Message Type: Transmit
//    //      Message ID Mask: 0x0
//    //      Message Object Flags: None
//    //      Message Data Length: 4 Bytes
//    //
//    CAN_setupMessageObject(CANA_BASE, TX_MSG_OBJ_ID, 0x95555555,
//                           CAN_MSG_FRAME_EXT, CAN_MSG_OBJ_TYPE_TX, 0,
//                           CAN_MSG_OBJ_NO_FLAGS, MSG_DATA_LENGTH);
//
//    //
//    // Initialize the transmit message object data buffer to be sent
//    //
//    txMsgData[0] = 0x01;
//    txMsgData[1] = 0x23;
//    txMsgData[2] = 0x45;
//    txMsgData[3] = 0x67;
//    txMsgData[4] = 0x89;
//    txMsgData[5] = 0xAB;
//    txMsgData[6] = 0xCD;
//    txMsgData[7] = 0xEF;
//
//    //
//    // Start CAN module A operations
//    //
//    CAN_startModule(CANA_BASE);
//
//    //
//    // Transmit messages from CAN-A
//    //
//    while(1)
//    //
//    // Comment for infinite transmissions
//    //
//    //for(i = 0; i < TXCOUNT; i++)
//    //
//	{
//        CAN_sendMessage(CANA_BASE, TX_MSG_OBJ_ID, MSG_DATA_LENGTH, txMsgData);
//
//        //
//        // Poll TxOk bit in CAN_ES register to check completion of transmission
//        //
//        while(((HWREGH(CANA_BASE + CAN_O_ES) & CAN_ES_TXOK)) !=  CAN_ES_TXOK)
//		{
//		}
//    }
//    //
//    // Stop application
//    //
//    asm("   ESTOP0");
//}

//
// End of File
//



// can transmit
//#include "driverlib.h"
//#include "device.h"
//
//// === Switch & ADC Configuration ===
//#define NUM_SWITCHES     3
//#define SWITCH_PIN_0     67     // GPIO67 (INPUT)
//#define SWITCH_PIN_1     24     // GPIO24 (INPUT)
//#define SAMPLE_COUNT     100
//
//#define ADC_BASE         ADCA_BASE
//#define ADC_CHANNEL      ADC_CH_ADCIN0     // Connect potentiometer to A0
//#define ADC_SOC_NUM      ADC_SOC_NUMBER0
//
//// === CAN Configuration ===
//#define MSG_DATA_LENGTH  3       // 2 switches + 1 ADC
//#define TX_MSG_OBJ_ID    1
//#define TX_MSG_ID        0x123   // Standard CAN ID
//#define USE_EXTENDED_ID  false
//
//// === Globals ===
//uint32_t switchPins[NUM_SWITCHES - 1] = {SWITCH_PIN_0, SWITCH_PIN_1};
//uint16_t switchResults[SAMPLE_COUNT][NUM_SWITCHES];
//uint16_t txMsgData[MSG_DATA_LENGTH];
//volatile uint32_t txMsgCount = 0;
//uint16_t i;
//
//// === Function Prototypes ===
//void initSwitchGPIOs(void);
//void initADC(void);
//uint16_t readPotentiometer(void);
//void initCAN(void);
//
//void main(void)
//{
//    uint16_t sampleIndex = 0;
//
//    // === Initialization ===
//    Device_init();
//    Device_initGPIO();
//    Interrupt_initModule();
//    Interrupt_initVectorTable();
//
//    initSwitchGPIOs();
//    initADC();
//    initCAN();
//
//    EINT;
//    ERTM;
//
//    while (1)
//    {
//        for (sampleIndex = 0; sampleIndex < SAMPLE_COUNT; sampleIndex++)
//        {
//            // Read 2 switches
//            for (i = 0; i < 2; i++)
//            {
//                switchResults[sampleIndex][i] = GPIO_readPin(switchPins[i]);
//            }
//
//            // Read ADC (potentiometer)
//            switchResults[sampleIndex][2] = readPotentiometer();
//
//            // Prepare CAN data
//            txMsgData[0] = switchResults[sampleIndex][0];  // Switch 1
//            txMsgData[1] = switchResults[sampleIndex][1];  // Switch 2
//            txMsgData[2] = switchResults[sampleIndex][2];  // ADC
//
//            // Transmit over CAN-A
//            CAN_sendMessage(CANA_BASE, TX_MSG_OBJ_ID, MSG_DATA_LENGTH, txMsgData);
//            txMsgCount++;
//
//            // Wait for transmission to complete
//            while (!(HWREGH(CANA_BASE + CAN_O_ES) & CAN_ES_TXOK)) {}
//            HWREGH(CANA_BASE + CAN_O_ES) &= ~CAN_ES_TXOK;  // Clear TxOK
//
//            DEVICE_DELAY_US(100000);  // 100 ms delay between samples
//        }
//
//        DEVICE_DELAY_US(10000);  // 10 ms between bursts
//    }
//}
//
//// === Initialize GPIO for switches ===
//void initSwitchGPIOs(void)
//{
//    GPIO_setPadConfig(SWITCH_PIN_0, GPIO_PIN_TYPE_INVERT);
//    GPIO_setDirectionMode(SWITCH_PIN_0, GPIO_DIR_MODE_IN);
//
//    GPIO_setPadConfig(SWITCH_PIN_1, GPIO_PIN_TYPE_INVERT);
//    GPIO_setDirectionMode(SWITCH_PIN_1, GPIO_DIR_MODE_IN);
//}
//
//// === Initialize ADC ===
//void initADC(void)
//{
//    SysCtl_enablePeripheral(SYSCTL_PERIPH_CLK_ADCA);
//
//    ADC_disableConverter(ADC_BASE);
//    ADC_setPrescaler(ADC_BASE, ADC_CLK_DIV_4_0);
//    ADC_setMode(ADC_BASE, ADC_RESOLUTION_12BIT, ADC_MODE_SINGLE_ENDED);
//    ADC_setInterruptPulseMode(ADC_BASE, ADC_PULSE_END_OF_CONV);
//
//    ADC_setupSOC(ADC_BASE, ADC_SOC_NUM, ADC_TRIGGER_SW_ONLY, ADC_CHANNEL, 14);
//    ADC_enableInterrupt(ADC_BASE, ADC_INT_NUMBER1);
//    ADC_clearInterruptStatus(ADC_BASE, ADC_INT_NUMBER1);
//
//    ADC_enableConverter(ADC_BASE);
//    DEVICE_DELAY_US(1000);
//}
//
//// === Read Potentiometer (ADC Value) ===
//uint16_t readPotentiometer(void)
//{
//    ADC_forceSOC(ADC_BASE, ADC_SOC_NUM);
//    while (!ADC_getInterruptStatus(ADC_BASE, ADC_INT_NUMBER1)) {}
//    ADC_clearInterruptStatus(ADC_BASE, ADC_INT_NUMBER1);
//    return ADC_readResult(ADCARESULT_BASE, ADC_SOC_NUM);
//}
//
//// === Initialize CAN-A Module ===
//void initCAN(void)
//{
//    // CAN-A GPIO Config
//    GPIO_setPinConfig(DEVICE_GPIO_CFG_CANRXA);
//    GPIO_setPinConfig(DEVICE_GPIO_CFG_CANTXA);
//
//    // CAN-A Init
//    CAN_initModule(CANA_BASE);
//    CAN_setBitRate(CANA_BASE, DEVICE_SYSCLK_FREQ, 500000, 16);
//
//    CAN_setupMessageObject(
//        CANA_BASE,
//        TX_MSG_OBJ_ID,
//        TX_MSG_ID,
//        USE_EXTENDED_ID ? CAN_MSG_FRAME_EXT : CAN_MSG_FRAME_STD,
//        CAN_MSG_OBJ_TYPE_TX,
//        0,
//        CAN_MSG_OBJ_NO_FLAGS,
//        MSG_DATA_LENGTH
//    );
//
//    CAN_startModule(CANA_BASE);
//}



//loop
#include "driverlib.h"
#include "device.h"

#define TX_MSG_OBJ_ID    1
#define RX_MSG_OBJ_ID    2
#define MSG_ID           0x95555555
#define MSG_DATA_LENGTH  8

uint16_t txData[MSG_DATA_LENGTH] = {0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF};
uint16_t rxData[MSG_DATA_LENGTH];
volatile bool rxFlag = false;

__interrupt void canAISR(void);

void main(void)
{
    Device_init();
    Device_initGPIO();

    // Configure CANA pins
    GPIO_setPinConfig(DEVICE_GPIO_CFG_CANRXA);
    GPIO_setPinConfig(DEVICE_GPIO_CFG_CANTXA);

    Interrupt_initModule();
    Interrupt_initVectorTable();

    // Register ISR
    Interrupt_register(INT_CANA0, canAISR);

    // Init CANA
    CAN_initModule(CANA_BASE);

    // Set CAN bit rate to 500 kbps
    CAN_setBitRate(CANA_BASE, DEVICE_SYSCLK_FREQ, 500000, 16);

    // Enable loopback test mode
    CAN_enableTestMode(CANA_BASE, CAN_TEST_EXL);

    // Configure TX message object
    CAN_setupMessageObject(CANA_BASE, TX_MSG_OBJ_ID, MSG_ID,
                           CAN_MSG_FRAME_EXT, CAN_MSG_OBJ_TYPE_TX, 0,
                           CAN_MSG_OBJ_NO_FLAGS, MSG_DATA_LENGTH);

    // Configure RX message object to receive the same ID
    CAN_setupMessageObject(CANA_BASE, RX_MSG_OBJ_ID, MSG_ID,
                           CAN_MSG_FRAME_EXT, CAN_MSG_OBJ_TYPE_RX, 0,
                           CAN_MSG_OBJ_RX_INT_ENABLE, MSG_DATA_LENGTH);

    // Enable CANA interrupts
    CAN_enableInterrupt(CANA_BASE, CAN_INT_IE0);
    CAN_clearInterruptStatus(CANA_BASE, RX_MSG_OBJ_ID);

    Interrupt_enable(INT_CANA0);
    EINT;
    ERTM;

    CAN_startModule(CANA_BASE);

    while (1)
    {
        rxFlag = false;
        CAN_sendMessage(CANA_BASE, TX_MSG_OBJ_ID, MSG_DATA_LENGTH, txData);

        // Wait for message to be received
        while (!rxFlag);

        // Now rxData[] contains received message
        // You can debug or view rxData[] in memory window
        DEVICE_DELAY_US(500000);  // 500ms delay between messages
    }
}

__interrupt void canAISR(void)
{
    uint32_t status = CAN_getInterruptCause(CANA_BASE);

    if (status == RX_MSG_OBJ_ID)
    {
        CAN_readMessage(CANA_BASE, RX_MSG_OBJ_ID, rxData);
        rxFlag = true;
    }

    CAN_clearInterruptStatus(CANA_BASE, status);
    Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP9);
}

