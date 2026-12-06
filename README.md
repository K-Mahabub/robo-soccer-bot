<h1 align="center">⚽ Robo Soccer Bot</h1>

<p align="center">
  <b>A fast RC soccer robot with its own PPM decoder and differential motor mixing — no ready-made controller.</b>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Arduino-00878F?style=for-the-badge&logo=arduino&logoColor=white" />
  <img src="https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" />
  <img src="https://img.shields.io/badge/RC-PPM%208ch-FF4500?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Competition-Robot-gold?style=for-the-badge" />
</p>

<p align="center">
  <img src="images/soccer-bot.jpg" width="65%" alt="Robo Soccer Bot" />
</p>

---

## 📖 About

A remote-controlled robot built for **robo-soccer** competitions. Instead of using an off-the-shelf mixer or flight controller, the Arduino **reads the radio receiver's PPM signal directly** with an interrupt, then mixes throttle and steering into left/right motor speeds for tank-style (differential) driving.

## ✨ Features

- ⚡ **Interrupt-based PPM decoding** of 8 radio channels on a single pin
- 🎮 **Throttle + steering mixing** for differential drive
- 🔁 **PWM speed control in both directions** (forward and reverse)
- 🏎️ Tuned driving response for quick turns around the ball

## 🧩 How it works

```mermaid
flowchart LR
    TX[🎮 RC transmitter] --> RX[Receiver<br/>PPM out]
    RX -- "PPM → D2 (interrupt)" --> A[Arduino<br/>decode 8 channels]
    A --> M[Mix throttle + steering]
    M -- PWM --> L[Left motor]
    M -- PWM --> R[Right motor]
```

The interrupt measures the time between PPM pulses. A long gap marks the start of a new frame; each pulse after that is the next channel's value (~1000–2000 µs).

## 🔌 Pin map

| Function | Pin |
|---|---|
| PPM input (receiver) | D2 (interrupt) |
| Left motor forward / backward | D11 / D10 |
| Right motor forward / backward | D9 / D6 |

## 📁 Project structure

```
robo-soccer-bot/
├── firmware/
│   ├── soccer_v1/soccer_v1.ino     # First version: PPM decoding + basic drive
│   ├── soccer_v2/soccer_v2.ino     # ⭐ Improved mixing and speed control
│   └── remote_channel_values.txt   # Measured channel values from the remote
└── images/
```

## 🚀 Getting started

1. Connect the receiver's **PPM output** to **D2** and its power to 5 V / GND.
2. Wire the motor driver inputs to D6, D9, D10, D11.
3. Open `firmware/soccer_v2/soccer_v2.ino` in the Arduino IDE and upload.
4. Open the Serial Monitor (9600 baud) to check channel values and adjust the `map()` ranges to your remote.

---

<p align="center">
  Made with ❤️ by <a href="https://github.com/K-Mahabub"><b>Mahabub Alam</b></a> ·
  <a href="https://mdmahabub.com">Portfolio</a> ·
  <a href="https://www.linkedin.com/in/mdmahabub-alam">LinkedIn</a>
</p>
