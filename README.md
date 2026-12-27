# STM32 Servo Motor Current Monitoring and Protection System

## 📌 Project Overview

This project implements a servo motor current monitoring and overload protection system using the STM32F411CEU6 BlackPill microcontroller and the INA226 current sensor.

The project is a migration of an Arduino-based servo current limiting system to the STM32 platform using custom-developed C++ libraries for servo motor control and INA226 current monitoring.

The system continuously monitors the current consumption of the servo motors and prevents further commanded movement when the current exceeds the configured threshold.

## 📁 Arduino Reference Code

The original Arduino `.ino` file has also been included in this repository for reference.

This project was initially developed using Arduino and later migrated to the STM32F411CEU6 BlackPill platform using custom-developed C++ libraries for the INA226 current sensor and servo motor control.

The Arduino reference code is provided to help users:

- Understand the original implementation.
- Compare Arduino and STM32 firmware.
- Understand the migration process.
- Learn the current monitoring and overload protection logic.
- Develop similar embedded systems.

## 🔄 Project Development Stages

### Stage 1 – Arduino Implementation
- INA226 current sensor interfacing.
- Servo motor control.
- Current limit monitoring.
- Overload detection.
- Smooth servo movement.

### Stage 2 – STM32 Implementation
- Migration to STM32F411CEU6 BlackPill.
- Custom INA226 C++ library development.
- Custom Servo C++ library development.
- Hardware timer-based PWM generation.
- I2C communication using STM32 HAL.
- UART serial communication.
- Non-blocking servo movement using `HAL_GetTick()`.

The original Arduino implementation serves as a reference for the STM32 firmware development.

## 🚀 Key Features

- Custom-developed INA226 current sensor library.
- Custom-developed Servo motor control library.
- PWM-based control of two servo motors.
- Real-time current monitoring.
- Overcurrent detection and movement protection.
- Smooth and gradual servo angle transitions.
- Non-blocking servo movement using HAL_GetTick().
- UART-based serial communication.
- Serial command processing.
- Real-time system status monitoring.
- Arduino-to-STM32 firmware migration.

## 🛠️ Hardware Requirements

| Component | Quantity |
|-----------|----------|
| STM32F411CEU6 BlackPill | 1 |
| INA226 Current Sensor | 1 |
| Servo Motor | 2 |
| External DC Power Supply | 1 |
| USB-to-UART Converter | 1 |
| Connecting Wires | As required |

## 💻 Software Requirements

- STM32CubeMX
- STM32CubeIDE / VS Code
- CMake
- Ninja Build System
- GNU Arm Embedded Toolchain
- STM32 HAL Drivers
- Serial Monitor

## ⚙️ Communication Protocols

| Protocol | Application |
|----------|-------------|
| I2C | INA226 current sensor communication |
| PWM | Servo motor position control |
| UART | Serial monitoring and command input |

## 📂 Project Structure

```text
SERVO_CURRENT_SENSOR/
│
├── Core/
│   ├── Inc/
│   │   ├── main.h
│   │   ├── servo.h
│   │   └── INA226.h
│   │
│   └── Src/
│       ├── main.cpp
│       ├── servo.cpp
│       └── INA226.cpp
│
├── Drivers/
│
├── cmake/
│   └── stm32cubemx/
│       └── CMakeLists.txt
│
├── CMakeLists.txt
├── CMakePresets.json
└── README.md
```

## 📚 Custom Libraries

### 1. INA226 Current Sensor Library

A custom C++ library developed for the STM32 HAL framework to interface with the INA226 current and power monitoring sensor.

**Features:**

- I2C communication.
- Sensor initialization.
- Shunt resistance configuration.
- Current calibration.
- Current measurement.
- Bus voltage measurement.
- Averaging configuration.
- Operating mode configuration.

### 2. Servo Motor Library

A custom C++ library developed for controlling servo motors using STM32 hardware timers and PWM signals.

**Features:**

- PWM initialization.
- Servo angle control.
- PWM pulse-width configuration.
- Multiple servo motor support.
- Hardware timer integration.
- Reusable C++ class structure.

## 🔄 System Architecture

```text
          +---------------------+
          |    Serial Monitor   |
          +----------+----------+
                     |
                    UART
                     |
          +----------v----------+
          |  STM32F411 BlackPill|
          |                     |
          |  Current Monitoring |
          |  Overload Detection |
          |  Servo Control      |
          +----+-----------+----+
               |           |
              I2C         PWM
               |           |
       +-------v----+  +---v-----------+
       |   INA226   |  | Servo Motors  |
       |   Sensor   |  |   1 and 2     |
       +------------+  +---------------+
```

## 🔁 Working Principle

1. Initialize the STM32 peripherals.
2. Initialize the custom INA226 and Servo libraries.
3. Configure the current measurement parameters.
4. Receive the target servo angle through UART.
5. Continuously monitor the current consumption.
6. Compare the measured current with the configured current limit.
7. Gradually move the servo toward the target angle when the current is within the safe limit.
8. Prevent further commanded movement when an overload is detected.
9. Display the current, servo angle and system status through the Serial Monitor.

## 🛡️ Overcurrent Protection Logic

```text
Start
  |
Initialize Peripherals
  |
Initialize INA226 and Servos
  |
Read Current <-------------------+
  |                               |
  v                               |
Current > Limit?                  |
  |                               |
  +--- YES ---> Set Overload      |
  |             Prevent Movement  |
  |             Report Overload   |
  |                   |           |
  +--- NO ---> Allow Movement    |
                      |           |
              Update Servo Angle  |
                      |           |
              UART Monitoring ----+
```

## 🎯 Smooth Servo Movement

The servo motor moves gradually toward the target angle instead of directly jumping to the requested position.

Example configuration:

```cpp
int currentAngle = 40;
int targetAngle = 40;

const int stepSize = 2;
const uint32_t stepDelay = 100;

uint32_t lastStep = 0;
bool overload = false;
```

The system uses `HAL_GetTick()` instead of Arduino's `millis()` function for non-blocking timing.

### Advantages

- Smooth servo movement.
- Continuous current monitoring.
- Reduced blocking of the main loop.
- Improved responsiveness to overload conditions.
- Simultaneous UART command processing.

## 📟 Serial Monitor Commands

| Command | Function |
|---------|----------|
| `90` | Set target servo angle to 90° |
| `45` | Set target servo angle to 45° |
| `0` | Set target servo angle to 0° |

## 📊 Example Serial Monitor Output

```text
UART initialized successfully
INA226 initialized successfully
Servo initialized successfully

Current: 0.125 A
Current: 0.210 A
Current: 0.315 A
Servo Angle: 42
Servo Angle: 44

WARNING: Current limit exceeded!
Overload detected. Servo movement paused.
```

## 🔌 Pin Configuration

| Peripheral | STM32 Pin |
|------------|-----------|
| INA226 SCL | PB6 |
| INA226 SDA | PB7 |
| Servo PWM | TIM3 PWM channels |
| UART TX | PA9 |
| UART RX | PA10 |

*Verify the pin assignments according to the STM32CubeMX configuration.*

## ⚡ Electrical Safety

- Use an external power supply suitable for the servo motors.
- Connect the STM32 and servo power supply grounds together.
- Do not power the servo motors directly from the STM32 GPIO pins.
- Ensure the INA226 shunt resistor and current rating are suitable for the load.
- Configure the current limit according to the servo motor specifications.

**Note:** Pausing servo movement does not necessarily eliminate motor current. A stalled servo may continue drawing excessive current while holding its position. Hardware power cutoff can provide additional protection.

## 🧠 Arduino to STM32 Migration

| Arduino | STM32 HAL |
|---------|-----------|
| `millis()` | `HAL_GetTick()` |
| `delay()` | `HAL_Delay()` |
| `Serial.print()` | `HAL_UART_Transmit()` |
| `Wire` | `HAL_I2C` |
| `Servo.h` | Custom Servo Library |
| `INA226.h` | Custom INA226 Library |
| `Servo.write()` | Custom PWM Control Method |

## 🔮 Future Improvements

- Hardware-based servo power cutoff.
- Individual current monitoring for each servo.
- Configurable current limits through UART.
- Automatic overload recovery.
- Overcurrent event logging.
- Interrupt-based UART communication.
- PID-based current regulation.
- CAN bus communication.
- Multi-servo protection system.
- Real-time current visualization.

## 🎓 Learning Outcomes

- Embedded C++ programming.
- STM32 HAL driver development.
- Custom embedded library development.
- Hardware timer and PWM configuration.
- I2C sensor interfacing.
- UART transmission and reception.
- Non-blocking firmware architecture.
- Current sensing and overload protection.
- CMake-based embedded firmware development.
- Hardware and software integration.

## 🌍 Applications

- Robotic arm protection.
- Servo motor overload monitoring.
- Robotic exoskeleton systems.
- Embedded motor protection.
- Industrial automation.
- Mechatronics systems.
- Robotic joint current monitoring.

## 👨‍💻 Author

Developed as part of my embedded systems, robotics, and firmware development projects.

---

⭐ If you find this project useful, consider giving it a star.
