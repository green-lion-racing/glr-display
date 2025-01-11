# glr-2024e-display-steering-wheel

Display unit for the car. Main connection is over CanBus.

Integrated into the steering wheel. Buttons of the steering wheel are connected to this unit.

Uses STMicroelectronics STM32F469I-DISCO board.

Supports flashing of the STM32F469I-DISCO board directly from TouchGFX Designer using GCC and STM32CubeProgrammer.
Flashing the board requires STM32CubeProgrammer which can be downloaded from the ST webpage. 

Performance testing can be done using the GPIO pins designated with the following signals: VSYNC_FREQ  - Pin PA2(D5), RENDER_TIME - Pin PA6(D6), FRAME_RATE  - Pin PA1(D3), MCU_ACTIVE  - Pin PG12(D4)