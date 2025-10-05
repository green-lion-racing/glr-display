/*
 * global.h
 *
 *  Created on: Jan 11, 2025
 *      Author: wallalex
 */

#ifndef APPLICATION_USER_GLOBAL_H_
#define APPLICATION_USER_GLOBAL_H_
// zum display testen //
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
// -------------------//
extern int globalSpeed;
extern int globalButton1;
extern int globalButton2;
extern int globalButton3;
extern int globalButton4;

// ------- CAN/GUI-Schnittstelle -------
// IDs wie im Sender
#define BASE_CAN_ID        0x0000B000u

// Anzahl an ADBMS Boards
#define AD6830_COUNT 8

// Zellen, und Temperaturen
#define DISPLAY_CELL_COUNT 12 * AD6830_COUNT
#define DISPLAY_TEMP_COUNT 10 * AD6830_COUNT

// Werte, die der RX-IRQ füllt und die GUI liest
extern volatile int     g_voltage_mV[DISPLAY_CELL_COUNT];
extern volatile int     g_temperature_dC[DISPLAY_TEMP_COUNT];
extern volatile uint8_t g_cell_dirty[DISPLAY_CELL_COUNT];

extern volatile uint8_t g_can_error;          // existiert schon
extern volatile uint8_t g_can_comm_err_mask;  // NEU: Bit i => Modul i Comm-Error
extern volatile uint8_t g_can_fault_err_mask; // NEU: Bit i => Modul i Fault

#ifdef __cplusplus
}
#endif


#endif /* APPLICATION_USER_GLOBAL_H_ */
