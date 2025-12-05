# Pac-Man Game - Embedded Real-Time System

## Project Overview

Complete embedded Pac-Man game implementation on ARM Cortex-M3 (LPC1768) microcontroller. Real-time game engine with timer-based control, interrupt handling, and LCD graphics rendering in bare-metal C.

---

## Hardware Platform

### Microcontroller
- **MCU:** NXP LPC1768 (ARM Cortex-M3)
- **Clock:** 100 MHz (max)
- **Architecture:** ARMv7-M, 32-bit RISC
- **Memory:** 512KB Flash, 64KB RAM
- **Development Board:** Landtiger LPC1768

### Peripherals
- **Display:** GLCD (Graphical LCD) with 240x320 resolution
- **Input:** Joystick (ADC-based, 5-direction)
- **Buttons:** External interrupt buttons (EINT0, EINT1, EINT2)

---

## Software Architecture

### Real-Time Control System

#### Timer System (3 Timers)
1. **Timer 0:** Game tick (1 second) - score countdown
2. **Timer 1:** Game over detection (60 seconds timeout)
3. **Timer 2:** Power-up duration (3 seconds)

**Timer Configuration:**
- 25 MHz peripheral clock
- Match register-based interrupts
- Interrupt handlers: `TIMER0_IRQHandler`, `TIMER1_IRQHandler`, `TIMER2_IRQHandler`

#### RIT (Repetitive Interrupt Timer)
- **Purpose:** Continuous input polling and game loop
- **Period:** 50 ms (configurable: `0x004C4B40` = 5,000,000 cycles @ 100 MHz)
- **Handler:** `RIT_IRQHandler`
- **Functions:**
  - Joystick position reading
  - Pac-Man movement update
  - Collision detection

#### External Interrupts (EINT)
- **EINT0:** Pause/Resume game
- **EINT1:** Reset game
- **EINT2:** (Additional control)
- **Edge:** Falling edge triggered
- **Debouncing:** Implemented in interrupt handlers

---

## Game Logic Implementation

### Game State Machine

**States:**
- `INIT` (-1): Initialization
- `PLAY` (0): Active gameplay
- `PAUSE` (1): Game paused
- `GAME_OVER` (2): Game ended

**State Transitions:**
- EINT0 → Toggle PAUSE/PLAY
- EINT1 → INIT (reset)
- Life == 0 → GAME_OVER
- Time == 0 → GAME_OVER

### Map Representation

**Data Structure:**
```c
volatile int map[MAP_ROWS][MAP_COLS] = { ... };
```
- **Size:** 26 rows × 22 columns
- **Cell Types:**
  - `0`: WALL (Blue)
  - `1`: EMPTY (Black)
  - `2`: PILLS (Yellow, +10 points)
  - `3`: PACMAN (Yellow circle)
  - `5`: PORTAL (teleport edges)
  - `POWER_PILLS`: Power-up (+50 points, 3s duration)

**Map Features:**
- Portal system (left-right edge teleportation)
- Power pills at specific locations
- Pills distributed on EMPTY cells

### Movement System

**Input Handling:**
- Joystick ADC conversion (12-bit)
- Direction detection: UP, DOWN, LEFT, RIGHT
- Collision detection against WALL cells
- Portal teleportation on edge crossing

**Movement Logic:**
- Update `pacman_x`, `pacman_y` coordinates
- Check `map[y][x]` for collision
- Consume pills/power-pills on move
- Redraw previous cell (EMPTY) and new cell (PACMAN)

### Scoring System

- **Pills:** +10 points each
- **Power Pills:** +50 points each
- **Time Penalty:** -1 point per second (Timer 0)
- **Max Pills:** Configurable (`MAX_PILLS`)
- **Display:** Real-time score update on LCD

### Life System

- **Starting Lives:** 3 (configurable)
- **Loss Condition:** (Future implementation: ghost collision)
- **Display:** Heart icons on LCD (custom `DrawLife()` function)

---

## Graphics Rendering

### LCD Control (GLCD)

**Display Specifications:**
- **Resolution:** 240×320 pixels
- **Color:** 16-bit RGB565
- **Controller:** Custom GLCD driver

**Drawing Functions:**
```c
void LCD_DrawLine(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color);
void GUI_Text(uint16_t x, uint16_t y, uint8_t *str, uint16_t color, uint16_t bgcolor);
void LCD_Clear(uint16_t color);
```

### Custom Graphics

**Pac-Man Rendering:**
- Algorithm: Midpoint circle (Bresenham variant)
- Filled circle with horizontal line scan
- Radius: `CELL_SIZE/2 - 1`
- Color: Yellow (0xFFE0)

**Map Cell Drawing:**
- `CELL_SIZE`: 10×10 pixels
- `MAP_OFFSET_X`, `MAP_OFFSET_Y`: Screen centering
- **Wall:** Blue filled squares
- **Pills:** Yellow cross (±1 pixel)
- **Power Pills:** Yellow filled circle (radius 3)

**UI Elements:**
- Score display: Top-left corner
- Time display: Top-right corner
- Lives: Bottom-right corner (heart icons)

---

## Interrupt System

### Priority Configuration

```c
NVIC_SetPriority(RIT_IRQn, 1);      // Highest (game loop)
NVIC_SetPriority(TIMER0_IRQn, 2);   // Score countdown
NVIC_SetPriority(TIMER1_IRQn, 3);   // Game timeout
NVIC_SetPriority(EINT0_IRQn, 4);    // Pause button
NVIC_SetPriority(EINT1_IRQn, 4);    // Reset button
```

### Interrupt Handlers

**RIT_IRQHandler:**
- Joystick polling
- `RefreshPacman(direction)` call
- Clear RIT interrupt flag

**TIMER0_IRQHandler:**
- Decrement `score` (time penalty)
- Update score display
- Reset match register (1 second period)

**TIMER1_IRQHandler:**
- Check timeout (60 seconds)
- Trigger `GAME_OVER` state
- Disable timer

**EINT0_IRQHandler:**
- Toggle `GameStatus` (PAUSE ↔ PLAY)
- Debouncing logic
- Clear EINT0 interrupt flag

---

## Power Management

### Low-Power Mode

```c
LPC_SC->PCON |= 0x1;   // Enable power-down mode
LPC_SC->PCON &= ~(0x2); // Disable deep power-down
while (1) {
    __ASM("wfi");  // Wait For Interrupt
}
```

**Operation:**
- CPU enters sleep on `wfi` instruction
- Wakes up on any enabled interrupt (RIT, Timer, EINT)
- Reduces power consumption between interrupts

---

## Technical Achievements

✅ **Real-Time Embedded System:**
- Multi-timer interrupt coordination
- RIT-based continuous polling (50 ms period)
- Deterministic interrupt priorities

✅ **Bare-Metal C Programming:**
- Direct register manipulation (NVIC, Timer, RIT)
- No RTOS - manual state management
- Efficient memory usage (stack-based game state)

✅ **Hardware Interfacing:**
- Joystick ADC integration
- External interrupt handling (debouncing)
- LCD graphics rendering (custom pixel-level drawing)

✅ **Game Engine:**
- State machine implementation
- Collision detection
- Map-based pathfinding
- Real-time score/time management

---

## Skills Demonstrated

### Embedded C Programming
- **Low-Level I/O:** Direct peripheral register access
- **Interrupt Handling:** Priority management, ISR implementation
- **Volatile Variables:** Shared data between ISRs and main loop
- **Bit Manipulation:** Power control, flag clearing

### ARM Cortex-M3 Architecture
- **NVIC:** Interrupt controller configuration
- **Timer Peripherals:** Match register setup, clock prescaling
- **RIT:** Continuous interrupt generation
- **Power Modes:** WFI instruction, PCON register

### Real-Time Systems
- **Timing Constraints:** 50 ms game loop, 1s score update
- **Interrupt Coordination:** Multiple simultaneous timers
- **Determinism:** Predictable response times

### Graphics & Display
- **Pixel-Level Drawing:** Custom circle/line algorithms
- **Color Management:** RGB565 encoding
- **UI Design:** Real-time display updates

---

## Project Files Structure

**Located in:** `Projects/PackMan/`

### Main Files
- `Source/sample.c` - Main entry point, initialization
- `Source/game/game.c` - Game logic (375 lines)
- `Source/game/game.h` - Game constants and function prototypes

### Peripheral Drivers
- `Source/timer/timer.c` - Timer 0/1/2 initialization and handlers
- `Source/RIT/RIT.c` - RIT initialization and handler
- `Source/joystick/joystick.c` - ADC joystick reading
- `Source/button.c` - External interrupt (EINT) setup

### Display Drivers
- `Source/GLCD/GLCD.c` - Low-level LCD driver
- `Source/GLCD/AsciiLib.c` - Text rendering

### CMSIS
- `Source/CMSIS_core/` - ARM CMSIS headers
- `Source/system_LPC17xx.c` - System initialization
- `Source/startup_LPC17xx.s` - Startup assembly code

---

## Build System

**Toolchain:** Keil µVision (ARM compiler)
- **Project File:** `sample.uvprojx`
- **Target:** LPC1768 (ARM Cortex-M3)
- **Optimization:** Size optimization (-O1)

---

## Course Context

**Course:** Computer Architectures  
**Institution:** Politecnico di Torino  
**Academic Year:** 2024-2025  
**Development Environment:** Keil µVision, ARM Cortex-M3  
**Simulator:** Yes (ScaleFlag for emulator compatibility)
