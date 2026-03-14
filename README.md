# Research and Development of Automatic Syringe Pump System for Drug Delivery

This project involves the design and implementation of a **high-precision automatic syringe pump system** based on **ESP32**.  
The system uses a **PID control algorithm** for accurate drug delivery, a **FreeRTOS multitasking architecture**, and a **real-time OLED user interface**.

---

# 🚀 Key Features

### Precision PID Control
Implements **position-based PID control** with a **10 ms sampling period** to ensure stable and accurate flow rates.

### Multitasking Architecture
Managed via **FreeRTOS**, with dedicated tasks for:

- Control logic  
- User interface updates  
- Button event detection  
- System state management  

### Real-Time Monitoring
The OLED display provides live monitoring of:

- **Setpoint (SP)** – Target flow rate  
- **Actual Flow (ACT)** – Measured flow rate  
- **Infused Volume (VOL)** – Total delivered volume  
- **Elapsed Time (TIME)** – Operation duration  

### Safety State Machine
Robust system state management with four operating modes:

- `RUN`
- `PAUSE`
- `STOP`
- `WITHDRAW`

### High-Resolution Feedback
Uses **quad-edge encoder decoding** with:

- **2632 pulses per revolution**

This enables **sub-microliter volume resolution**.

---

# 🛠️ Hardware Specifications

## ⚙️ Mechanical Parameters

The system is calibrated for a **1 ml syringe** and **M3 lead screw**.

| Parameter | Value |
|----------|------|
| Lead Screw Pitch | 0.5 mm |
| Cylinder Diameter | 4.6 mm |
| Piston Area | \( A = \frac{\pi D^2}{4} \approx 16.62 \, mm^2 \) |
| Volume per Revolution | \( V = A \times Pitch \approx 8.31 \, \mu L/rev \) |

---

## 🔌 Pinout Mapping

| Module | Signal | ESP32 GPIO |
|------|------|------|
| Buttons | Select | IO1 |
| | Left | IO2 |
| | Right | IO3 |
| Encoder | Phase A | IO6 |
| | Phase B | IO7 |
| Motor Driver | IN1 | IO18 |
| | IN2 | IO19 |
| | Sleep (SLP) | IO0 |
| OLED (I2C) | SDA | IO4 |
| | SCL | IO5 |

---

# 🕹️ System Logic & Control

## State Machine Navigation

### STOP
Idle system state.

- **Left / Right**: Adjust Target Flow Rate (Setpoint)
- **Select**: Start pumping → `RUN`

---

### RUN
Active drug delivery.

- **Select** → `PAUSE`

Other buttons are disabled to **prevent accidental flow rate changes**.

---

### PAUSE
Temporary suspension of infusion.

- **Left** → Resume `RUN`
- **Right** → `WITHDRAW` (piston retract)
- **Select** → `STOP` (reset progress)

---

## Control Parameters

| Parameter | Value |
|------|------|
| Sampling Period | 10 ms |
| Kp | 8.5 |
| Ki | 1.0 |
| Kd | 0.05 |

---

# 💻 Software Environment

| Component | Description |
|------|------|
| Framework | ESP-IDF v5.5 |
| RTOS | FreeRTOS |
| Motor Control | LEDC PWM |
| Encoder | GPIO Interrupt |
| Display | I2C SSD1306 OLED |

---

# 👤 Author

**Tuấn Kiệt Nguyễn**

Email:  
`kiettn04@gmail.com`

Affiliation:  
**University of Engineering and Technology (UET)**

---

# 📄 License

This project is released as **Open Source** under the **MIT License**.