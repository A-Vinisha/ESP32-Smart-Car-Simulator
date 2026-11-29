# ESP32 Smart Car Simulator 🚗

A smart car control prototype built on the ESP32 and simulated in Wokwi, developed as a first-semester embedded systems project.

[▶ Open the live simulation](https://wokwi.com/projects/450110275244489729)

## Preview

![Demo](images/demo.png)

https://github.com/user-attachments/assets/76df41ea-21dd-4d66-9431-09f30afc6664

## Overview

This project models the core comfort and safety controls of a modern car using an ESP32 microcontroller. Everything runs in the Wokwi simulator, so no physical hardware is needed to try it.

## Features

| Feature | Description |
|---|---|
|  Headlight control | Switch the headlights on and off |
|  Door control | Lock and unlock the doors |
|  Mood lighting | Interior ambient lighting control |
|  Child lock | Restricts rear door operation for safety |

## Tech Stack

- **Microcontroller:** ESP32
- **Language:** Embedded C/C++ (Arduino framework)
- **Simulator:** Wokwi
- **IDE:** Arduino IDE

## Getting Started

### Run in the browser (easiest)

1. Open the [Wokwi project](https://wokwi.com/projects/450110275244489729).
2. Click the green **Start Simulation** button.
3. Interact with the on-screen controls to test each feature.

### Run locally

1. Clone the repository:
   ```bash
   git clone <your-repo-url>
   cd <repo-folder>
   ```
2. Open `sketch.ino` in the Arduino IDE (with ESP32 board support installed), or load the folder in the Wokwi extension for VS Code.
3. Use `diagram.json` to recreate the circuit in Wokwi.

## Project Structure

```text
├── sketch.ino      # Main firmware
├── diagram.json    # Wokwi circuit layout
├── README.md
└── images/         # Screenshots and demo assets
```

## Future Improvements

- [ ] Bluetooth control
- [ ] Automatic headlights (light sensor)
- [ ] Ultrasonic parking assist
- [ ] IoT dashboard integration

## Team

- **A Vinisha**
- **Kaviyaa R P**
