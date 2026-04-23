# Pac-Man for LPC1768 (LandTiger Board)

A professional implementation of the classic Pac-Man game developed for the **LPC1768 microcontroller (Cortex-M3)**. This project demonstrates real-time embedded systems programming, featuring low-level hardware interfacing for displays, timers, and input peripherals.

---

## 📸 Visuals

### Real Hardware (LandTiger Board)
![Pacman on Real Board](images/pacman_board.jpg)

### Emulator View (Keil uVision)
![Pacman on Emulator](images/pacman_emulator.jpg)

---

## 🚀 Key Features

- **Dynamic Labyrinth Rendering:** High-performance grid-based rendering on the Graphic LCD (GLCD).
- **Classic Gameplay Mechanics:** Includes pill consumption, power pills, and score tracking.
- **Real-Time HUD:** On-screen display for current Score, Remaining Time (Countdown), and Lives (Hearts).
- **Hardware Integration:**
  - **Joystick Control:** Precise movement using the on-board joystick (Up, Down, Left, Right).
  - **Timer-Driven Logic:** Uses the **Repetitive Interrupt Timer (RIT)** and standard timers for smooth animations and game state updates.
  - **Graphic LCD (GLCD):** Custom graphics routines for Pac-Man, labyrinth walls, and pills.
- **Power Management:** Implements power-down modes during idle cycles.

---

## 🛠 Tech Stack & Hardware

- **Microcontroller:** NXP LPC1768 (ARM Cortex-M3)
- **Development Environment:** Keil uVision 5
- **Languages:** C, ARM Assembly (Startup)
- **Peripheral Drivers:**
  - **GLCD:** 320x240 Color LCD via SPI/Parallel.
  - **RIT:** Used for periodic polling of joystick and movement updates.
  - **Timers:** Used for the game countdown and seed generation.
  - **Buttons/Joystick:** External interrupt and GPIO handling.

---

## 📂 Project Structure

```text
├── Source/
│   ├── sample.c           # Main entry point and game loop
│   ├── GLCD/              # Graphic LCD driver and font libraries
│   ├── timer/             # Timer and RIT configuration
│   ├── button_EXINT/      # Button interrupt handling
│   ├── TouchPanel/        # Touch panel drivers (if applicable)
│   └── CMSIS_core/        # ARM Cortex-M3 core files
├── images/                # Visual demonstrations
├── GAME_display.c/h       # Core game logic, rendering, and state management
├── joystick.h/c           # Joystick peripheral abstraction
└── RIT.h/c                # Repetitive Interrupt Timer configuration
```

---

## 🎮 How to Run

1. **Hardware Setup:** Connect your LandTiger LPC1768 board to your PC via a J-Link or ULINK debugger.
2. **Software Setup:** Open `sample.uvprojx` in **Keil uVision**.
3. **Build:** Click on `Build (F7)` to compile the project.
4. **Flash:** Click on `Download (F8)` to flash the code onto the board.
5. **Play:** Use the board's joystick to navigate Pac-Man through the labyrinth!

---

## 🕹 Controls

| Action | Control |
| :--- | :--- |
| **Move Up** | Joystick Up |
| **Move Down** | Joystick Down |
| **Move Left** | Joystick Left |
| **Move Right** | Joystick Right |
| **Pause/Resume** | (Optional) Buttons configured via EXINT |

---

## 📝 License

This project was developed as part of the **Computer Architectures** course. All rights reserved.
