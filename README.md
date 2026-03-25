# Automated Wheelchair System

This project is an Arduino-based **automated wheelchair assistance system** designed to help users safely navigate inclined surfaces such as ramps. It uses sensors and motor control to automatically adjust movement depending on terrain conditions, ensuring safety and ease of use.

---

## Project Overview

The system integrates:

- **Load Cell (HX711)** → measures user weight  
- **MPU6050 (Accelerometer/Gyroscope)** → detects tilt and slope  
- **Stepper Motors** → controls wheelchair movement  
- **LCD Display (20x4 I2C)** → shows real-time system status  
- **Buttons** → allows user interaction  

The wheelchair automatically:
- checks if the weight is within safe limits  
- detects slope (ascending/descending)  
- adjusts movement direction accordingly  

---

## Features

### ⚖️ Weight Detection
- Uses **HX711 load cell module**
- Ensures safe weight threshold before operation
- Prevents system from running if weight exceeds limit (e.g., >70kg)

---

### 📐 Tilt Detection
- Uses **MPU6050 sensor**
- Detects slope using acceleration values
- Determines:
  - ascending  
  - descending  
  - flat surface  

---

### 🔄 Automated Movement Control
- Controls two stepper motors
- Supports:
  - forward movement  
  - backward movement  
- Automatically adjusts movement based on terrain  

---

### 📺 LCD User Interface
- Displays:
  - system status  
  - weight readings  
  - tilt angle  
  - movement direction  

---

### 🔘 User Controls
- **Start Button** → begins operation  
- **Reset Button** → resets system  

---

### 🔔 Alerts and Indicators
- LED indicator  
- Buzzer for warnings and feedback  

---

## System Workflow

### 1. Idle State
- Displays:
  - "Press Start Button"
  - current weight reading  

---

### 2. Safety Check
- If weight exceeds threshold:
  - system shows **INVALID WEIGHT**
  - operation is blocked  

---

### 3. Backward / Ascending Phase
- Wheelchair moves backward  
- Continuously checks tilt using MPU6050  

If slope is detected:
- switches to **ascending mode**  

---

### 4. Stabilization Phase
- Once flat surface is detected:
  - continues movement for a few seconds  
  - prepares for next phase  

---

### 5. Forward / Descending Phase
- Wheelchair moves forward  
- Detects descending slope  

If slope is detected:
- switches to **descending mode**  

---

### 6. Completion
- System returns to idle state  
- Ready for next operation  

---

## Pin Configuration

| Component            | Arduino Pin |
|---------------------|------------|
| Stepper 1 STEP      | 35         |
| Stepper 1 DIR       | 36         |
| Stepper 1 ENABLE    | 34         |
| Stepper 2 STEP      | 2          |
| Stepper 2 DIR       | 3          |
| Stepper 2 ENABLE    | 4          |
| HX711 DT            | 6          |
| HX711 SCK           | 7          |
| Start Button        | 8          |
| Reset Button        | 9          |
| Buzzer              | 40         |
| LED                 | 41         |

---

## Hardware Components

- Arduino (Mega or compatible recommended)  
- 2x Stepper Motors  
- Stepper Motor Drivers  
- HX711 Load Cell Module  
- Load Cell Sensor  
- MPU6050 Accelerometer/Gyroscope  
- 20x4 LCD with I2C  
- Push Buttons (Start, Reset)  
- Buzzer  
- LED  

---

## Movement Logic

### Tilt Detection
- The system checks acceleration on the X-axis:
  - If tilt exceeds threshold → slope detected  
- Used to determine:
  - ascending  
  - descending transitions  

---

### Motor Control

#### Forward Movement
- Stepper motors rotate forward  

#### Backward Movement
- Stepper motors rotate in reverse  

Both motors operate simultaneously for synchronized movement.

---

## Safety Features

- Weight validation before movement  
- Tilt-based automatic adjustment  
- Prevents unsafe operation  
- Visual (LED) and audio (buzzer) alerts  

---

## Notes

- Uses **Chrono library** for non-blocking timing  
- MPU6050 configured with:
  - ±2G accelerometer range  
  - 21Hz filter bandwidth  
- Load cell requires calibration (`set_scale`)  
- Stepper speed controlled via microsecond delay  

---

## Limitations

- Threshold-based tilt detection (no PID control)  
- Requires calibration of sensors  
- No obstacle detection system  
- No remote or IoT integration  

---

## Summary

This project demonstrates an **automated wheelchair assistance system** that combines:

- sensor-based safety (weight + tilt)  
- motor control (stepper motors)  
- real-time feedback (LCD, buzzer, LED)  

It is suitable for:

- assistive mobility systems  
- smart wheelchair prototypes  
- embedded robotics applications

## Wiring Diagram
![Wiring Diagram](images/wiring_diagram_page-0001.jpg)
