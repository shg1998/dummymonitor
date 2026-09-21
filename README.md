# ALVAND
<div align="center">
  <img src="assets/photo.jpg" alt="Project Logo" >
  <br>
</div>



# 🩺 Patient Vital Signs Monitor

> **A smart, real-time vital signs monitoring system for medical environments — powered by Qt, MySQL, and Raspberry Pi.**

The **Patient Vital Signs Monitor** continuously measures and displays a patient’s physiological parameters such as heart rate, oxygen saturation, respiration rate, and temperature.  
It is designed for **reliability**, **precision**, and **embedded operation** on **Linux-based systems** like the **Raspberry Pi**.

---

## 🌍 Overview

This project provides a **complete medical monitoring solution** capable of reading signals from biomedical sensors, processing the data in real time, and displaying it on an intuitive Qt-based interface.  

It is suitable for:

- Hospital and clinic bedside monitoring  
- Research and laboratory use  
- Embedded healthcare IoT devices  
- Educational projects in biomedical engineering  

---

## ⚙️ Technology Stack

| Layer | Technology | Description |
|-------|-------------|-------------|
| **Frontend/UI** | Qt 6 (QML + C++) | Modern and responsive real-time dashboard |
| **Backend Core** | C++ / Qt Multithreading | Handles data acquisition and sensor parsing |
| **Database** | MySQL | Securely stores historical and session data |
| **Platform** | Linux / Raspberry Pi OS | Embedded, reliable, and lightweight runtime |
| **Communication** | Serial / UART / TCP (optional MQTT) | Interfaces with medical sensors or server |
| **Deployment** | Systemd + bash + nginx (optional) | Robust service management and network hosting |

---

## 🧠 System Architecture


---

## 🚀 Features

✅ **Real-time Data Visualization**  
Displays patient vitals in real time with color-coded status indicators.

✅ **Reliable Data Logging**  
Automatically stores every reading in MySQL for historical tracking and later analysis.

✅ **Offline Mode**  
System continues operating even when network is unavailable — data is synced once reconnected.

✅ **Multi-Patient Support** *(optional)*  
Monitor multiple patients simultaneously on separate Raspberry Pi nodes.

✅ **Configurable Alerts & Thresholds**  
Each parameter can have custom thresholds for visual/audio alerts.

✅ **Cross-Platform**  
Runs smoothly on both desktop Linux and Raspberry Pi environments.

---

## 🧩 Directory Structure



---

## 💾 Database Design

**Table: `patients`**
| Column | Type | Description |
|---------|------|-------------|
| id | INT | Primary key |
| name | VARCHAR | Patient name |
| age | INT | Age |
| ward | VARCHAR | Room/ward identifier |

**Table: `vitals`**
| Column | Type | Description |
|---------|------|-------------|
| id | INT | Primary key |
| patient_id | INT | Foreign key (patients.id) |
| timestamp | DATETIME | Record time |
| heart_rate | FLOAT | BPM |
| spo2 | FLOAT | Oxygen saturation (%) |
| temperature | FLOAT | °C |
| respiration | FLOAT | Breaths per minute |

---

## 🛠 Installation & Setup

### 1️⃣ Prerequisites
- Ubuntu 20.04 or later (or Raspberry Pi OS)
- Qt 6.x or Qt 5.15+
- MySQL Server
- CMake or QMake
- git

### 2️⃣ Clone the Repository
```bash
git clone 



