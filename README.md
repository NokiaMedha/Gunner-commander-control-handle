# Embedded Control System using TMS320F28379D

## 📌 Overview

This project demonstrates a real-time embedded system built using the Texas Instruments TMS320F28379D microcontroller. It focuses on acquiring analog and digital inputs, processing the data, and transmitting it through serial communication.

The implementation highlights core embedded system concepts such as ADC (Analog-to-Digital Conversion), GPIO handling, timer-based execution, and UART (SCI) communication.

---

## ⚙️ Features

* 📥 Analog signal acquisition using ADC
* 🔘 Digital input monitoring using GPIO
* ⏱️ Timer-based periodic data processing
* 🔄 Real-time system execution using interrupts
* 📡 Serial communication via UART (SCI)
* ✔️ Data integrity handling (basic structured transmission)

---

## 🧠 Key Concepts

* Embedded C Programming
* Interrupt Service Routines (ISR)
* Real-Time Systems
* Peripheral Configuration (ADC, GPIO, SCI)
* Data Acquisition and Processing

---

## 🛠️ Hardware Used

* TMS320F28379D Microcontroller (TI C2000 Series)
* Input devices (switches / potentiometers)
* Serial communication interface

---

## 💻 Software Used

* Code Composer Studio (CCS)
* Embedded C

---

## 🔄 System Workflow

1. Initialize system peripherals (ADC, GPIO, SCI, Timer)
2. Read analog inputs via ADC
3. Read digital inputs via GPIO
4. Process and scale input data
5. Package data for transmission
6. Send data via serial communication
7. Repeat continuously using timer interrupts
---
## 📊 Block Diagram

![Block Diagram](blockdiagram/projblkdia.jpg)
![Block Diagram](blockdiagram/software block.png)

## 🖼️Setup

![Output](images/handle.png)
![Output](images/rcws.png)
![Output](images/tms.png)

## 📊 Applications

* Embedded control systems
* Data acquisition systems
* Industrial monitoring
* Robotics and automation

---

## 🚀 Future Improvements

* Integration of CAN communication
* Wireless data transmission (Bluetooth / WiFi)
* Advanced calibration algorithms
* Data logging and visualization
* GUI-based monitoring system

---

