# LoRa Bell Ringer 🔔

A LoRa-triggered physical bell using an Arduino Nano ESP32 and a DC motor. When the word **"yes"** is received over LoRa radio, the motor spins briefly to hit the bell.
---

## Overview

This sketch listens for incoming serial messages from the Meshtastic network. When the received message contains the word `yes` (case-insensitive), it fires a DC motor for 1.5 seconds via an L298N motor driver — enough to swing a striker and ring a physical bell.

---

## Hardware Required

Arduino Nano ESP32 
Heltec LoRa V3
L298N Motor Driver 
DC Motor 
Physical Bell 

---

## Wiring Summary

### Heltec LoRa Module (UART1)
| Heltec Pin | Arduino Pin |
|---|---|
| TX → RX | D4 |
| RX ← TX | D5 |

### L298N Motor Driver (Motor B)
| L298N Pin | Arduino Pin |
|---|---|
| IN3 | D6 |
| IN4 | D7 |
| ENB | D9 *(PWM)* |

> **Note:** ENB must be connected to a PWM-capable pin to allow speed control via `analogWrite()`.

---


## How It Works

1. The Heltec LoRa module receives a message and forwards it to the Arduino over UART1.
2. The Arduino reads the incoming string and checks whether it contains `"yes"` (case-insensitive).
3. If matched, the L298N drives the DC motor forward at full speed for **1.5 seconds**, striking the bell.
4. The motor stops and the device returns to listening.

Any message that does not contain `"yes"` is logged to Serial and ignored.

---



## Configuration

### Motor Speed
Adjust the `analogWrite` value (0–255) to control how hard the motor strikes:
```cpp
analogWrite(MOTOR_ENB, 255);  // 255 = full speed
```

### Strike Duration
Change the `delay` value (in milliseconds) to control how long the motor runs:
```cpp
delay(1500);  // 1.5 seconds
```

### Trigger Word
To change the word that rings the bell, update this line:
```cpp
if (msgLower.indexOf("yes") >= 0) {
```

