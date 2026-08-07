# RespiraSafe  
Real-Time Air Quality Assessment and Respiratory Risk Prediction System

RespiraSafe is an ESP32-based real-time environmental monitoring and respiratory risk prediction system that combines low-cost air-quality sensing, edge-level analytics, and an embedded web dashboard for immediate visualization and alerts. The system is designed for portable, location-specific respiratory health monitoring and academic or research-oriented deployments.

This project is supported by a **published Indian patent application**, and this repository contains the prototype firmware, system logic, and implementation details corresponding to the patented work.

Authors:

Kaushik R Haran:  Sensor Integration, UI Development, Repository Management

Soham Amit Khare: Model Development, Deployment and Testing on ESP32 board 

---

## Patent Information (Proof of Publication)

**Title:**  
A real-time air-quality assessment and respiratory-risk prediction system

**Indian Patent Application Number:**  
202541129724

**Applicant:**  
Vellore Institute of Technology (VIT)

**Application Type:**  
Ordinary Application

**Date of Filing:**  
21 December 2025

**Publication Date (U/S 11A):**  
02 January 2026

**Field of Invention:**  
Computer Science / Biomedical Engineering

**Status:**  
Published (Indian Patent Office)

The implementation in this repository corresponds to the disclosed system architecture and working principles described in the published patent.

---

## System Overview

RespiraSafe continuously measures environmental parameters and converts raw sensor signals into actionable respiratory risk levels using on-device processing on an ESP32 microcontroller.

### Core Features
- Real-time air-quality sensing using MQ135
- Temperature and humidity monitoring using DHT11
- Sensor calibration and noise filtering
- PM2.5 estimation using regression modeling
- Lightweight decision-tree-based risk classification
- Embedded web dashboard hosted on ESP32
- Wi-Fi–based local access without cloud dependency

---

## Hardware Architecture

### Components
- ESP32-WROOM-32
- MQ135 Gas Sensor
- DHT11 Temperature and Humidity Sensor
- Breadboard and jumper wires
- Laptop or mobile device for dashboard access

### Sensor Roles
- **MQ135:** Measures variation in air quality and harmful gas concentration
- **DHT11:** Provides temperature and humidity for contextual correction
- **ESP32:** Performs data acquisition, preprocessing, inference, and web hosting

The system is designed to be low-cost, portable, and scalable.

---

## Software Architecture

### ESP32 Firmware
- Developed using Arduino framework
- Runs entirely on the ESP32
- Hosts an HTTP web server
- Performs calibration, smoothing, estimation, and risk prediction

### Web Dashboard
- Served directly from ESP32 flash memory
- Auto-refreshes every 3 seconds
- Displays:
  - Temperature (°C)
  - Humidity (%)
  - Estimated PM2.5
  - Respiratory risk level (LOW / MODERATE / HIGH)

No external cloud services are required for basic operation.

---

## Data Processing Pipeline

1. **Sensor Warm-up and Calibration**
   - MQ135 warm-up for stable readings
   - Baseline calibration using multiple samples

2. **Signal Preprocessing**
   - Baseline subtraction
   - Exponential smoothing (low-pass filtering)

3. **PM2.5 Estimation**
   - Linear regression model derived from experimental calibration

4. **Respiratory Risk Prediction**
   - Threshold-based decision logic using PM2.5 and humidity

---

## Risk Classification Logic

Respiratory risk is classified into three levels:

| Risk Level | Description |
|-----------|------------|
| LOW | Clean or safe air conditions |
| MODERATE | Possible respiratory discomfort |
| HIGH | Elevated respiratory health risk |

The logic is intentionally lightweight to enable real-time execution on microcontroller hardware.

---

## Dashboard Interface

The embedded dashboard provides a minimal and readable interface:

- Dark-themed UI for clarity
- Color-coded risk indicators
- Accessible via browser using ESP32 local IP address

This enables immediate situational awareness without external dependencies.

---

## Experimental Validation

- Prototype validated in controlled indoor environments
- Stable sensor behavior observed after warm-up
- Real-time dashboard updates verified
- Risk-level transitions observed under varying air conditions

Physical hardware setup and live readings are documented in the project images.

---

## Applications

- Personal respiratory safety monitoring
- Smart campus or indoor air monitoring
- Academic research and demonstrations
- IoT and edge-computing education
- Early warning systems for pollution exposure

---

## Intellectual Property Notice

This repository is associated with a **published Indian patent application**.  
The contents are shared strictly for **academic, educational, and demonstration purposes**.

Any commercial use, deployment, or derivative intellectual property filings should respect the rights of the applicant.

---

## Author and Affiliation

Developed under academic research and innovation activities at  
**Vellore Institute of Technology (VIT)**

Project Name: **RespiraSafe**

