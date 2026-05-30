# 🤖 Robot Hexapod

<div align="center">

![Robot Hexapod](https://img.shields.io/badge/Robot-Hexapod-blue?style=for-the-badge&logo=arduino)
![Platform](https://img.shields.io/badge/Platform-Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![Servo](https://img.shields.io/badge/Servo-8x%20SG90-orange?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Active-brightgreen?style=for-the-badge)
![License](https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge)

**Robot berkaki empat (Quadruped) berbasis Arduino dengan 8 servo mini**  
*Dirancang dengan SolidWorks · Dikendalikan via Serial · Open Source*

</div>

---

## 📋 Daftar Isi

- [Tentang Proyek](#-tentang-proyek)
- [Tampilan Robot](#-tampilan-robot)
- [Fitur](#-fitur)
- [Hardware yang Digunakan](#-hardware-yang-digunakan)
- [Wiring / Skema Elektronik](#-wiring--skema-elektronik)
- [Struktur Folder](#-struktur-folder)
- [Instalasi & Setup](#-instalasi--setup)
- [Cara Penggunaan](#-cara-penggunaan)
- [Gait / Pola Jalan](#-gait--pola-jalan)
- [Kalibrasi Servo](#-kalibrasi-servo)
- [Pengembangan Selanjutnya](#-pengembangan-selanjutnya)
- [Kontributor](#-kontributor)
- [Lisensi](#-lisensi)

---

## 🦾 Tentang Proyek

Robot Hexapod (Quadruped) ini adalah robot berkaki empat yang dirancang menggunakan **SolidWorks** dan dibangun dengan komponen yang mudah didapat. Setiap kaki memiliki **2 derajat kebebasan (DOF)** — sendi bahu dan lutut — sehingga total terdapat **8 servo** yang dikontrol oleh **Arduino Uno** melalui driver PWM **PCA9685**.

Proyek ini bertujuan sebagai platform pembelajaran robotika, inverse kinematics, dan kontrol gerak multi-kaki yang dapat dikembangkan lebih lanjut.

> 💡 **Desain mekanik dibuat di SolidWorks** dan dapat di download di link ini https://grabcad.com/library/hexapod-7.

---


## 📸 Tampilan Robot

<div align="center">

<img src="Gambar_detail.png" alt="Mini Quadruped Robot" width="1000">

**Mini Quadruped Robot (4-Leg Version)**  
*Designed in SolidWorks by UCOKPLC*

</div>

---

## ✨ Fitur

| Fitur | Keterangan |
|-------|-----------|
| 🚶 **Berjalan Maju** | Trot gait diagonal — 4 langkah per siklus |
| ↩️ **Berputar** | Putar kanan & kiri di tempat |
| 🪑 **Duduk** | Animasi duduk otomatis |
| 👋 **Wave** | Lambaikan kaki depan kiri |
| 🛑 **Stop** | Kembali ke posisi berdiri |
| 🔌 **Serial Control** | Kendali via Serial Monitor Arduino IDE |
| ⚙️ **PCA9685** | 16-channel PWM driver via I2C |
| 🔋 **Power Split** | Logika 5V terpisah dari power servo |

---

## 🔧 Hardware yang Digunakan

```
┌─────────────────────────────────────────────────┐
│  KOMPONEN UTAMA                                  │
├──────────────────────┬──────────┬────────────────┤
│ Komponen             │ Jumlah   │ Keterangan     │
├──────────────────────┼──────────┼────────────────┤
│ Arduino Uno R3       │ 1        │ Mikrokontroler │
│ PCA9685              │ 1        │ 16ch PWM I2C   │
│ Servo SG90 / MG90S   │ 8        │ 4.8-6V, 180°  │
│ Regulator LM2596 5V  │ 1        │ Step-down DC   │
│ Baterai LiPo 7.4V    │ 1        │ atau 6×AA      │
│ Frame robot (3D/CNC) │ 1 set    │ Desain custom  │
└──────────────────────┴──────────┴────────────────┘
```

**Spesifikasi Servo SG90 / MG90S:**
- Tegangan operasi: 4.8 – 6.0 V
- Torsi: ~1.8 kg/cm (SG90) / ~2.2 kg/cm (MG90S)
- Sudut putar: 0° – 180°
- Kecepatan: 0.1 s/60° @ 4.8V

---

## 🔌 Wiring / Skema Elektronik

### Koneksi I2C (Arduino ↔ PCA9685)

```
Arduino Uno          PCA9685
-----------          -------
A4 (SDA)  ────────→  SDA
A5 (SCL)  ────────→  SCL
5V        ────────→  VCC
GND       ────────→  GND
```

### Power Servo (Terpisah dari logika)

```
Baterai 7.4V ──→ Regulator 5V ──→ PCA9685 V+ ──→ Semua Servo (VCC)
Baterai GND  ──────────────────────────────────→ GND bersama
```

> ⚠️ **PENTING:** Jangan ambil power servo dari Arduino 5V. Arus servo bisa mencapai 1.5A per unit × 8 = 12A. Gunakan regulator atau BEC terpisah!

### Pin Servo di PCA9685

| Channel | Kaki          | Sendi |
|---------|---------------|-------|
| CH0     | Kiri Depan    | Bahu  |
| CH1     | Kiri Depan    | Lutut |
| CH2     | Kanan Depan   | Bahu  |
| CH3     | Kanan Depan   | Lutut |
| CH4     | Kiri Belakang | Bahu  |
| CH5     | Kiri Belakang | Lutut |
| CH6     | Kanan Belakang| Bahu  |
| CH7     | Kanan Belakang| Lutut |

### Kabel Servo (3 Pin)

```
🟤 Signal (PWM) ──→ Pin CHx PCA9685
🔴 VCC          ──→ 5V dari regulator
⚫ GND          ──→ GND bersama
```

---

## 📁 Struktur Folder

```
Robot-Hexapod/
│
├── 📂 Program/
│   └── quadruped_robot.ino      # Kode Arduino utama
│
├── 📂 wiring/
│   ├── schematic.png            # Skema wiring lengkap

│
└── 📄 README.md                 # Dokumentasi ini
```

---

## ⚙️ Instalasi & Setup

### 1. Persiapan Library Arduino

Buka Arduino IDE → **Sketch** → **Include Library** → **Manage Libraries**

Cari dan install:
```
✅ Adafruit PWM Servo Driver Library
✅ Wire (sudah built-in)
```

### 2. Clone Repository

```bash
git clone https://github.com/username/Robot-Hexapod.git
cd Robot-Hexapod
```

### 3. Upload Program

1. Buka file `Program/quadruped_robot.ino` di Arduino IDE
2. Pilih board: **Tools → Board → Arduino Uno**
3. Pilih port: **Tools → Port → COM_X** (sesuai PC kamu)
4. Klik **Upload** (Ctrl+U)

### 4. Verifikasi Koneksi I2C (Opsional)

Gunakan sketch `I2C Scanner` untuk memastikan PCA9685 terdeteksi di alamat `0x40`:

```cpp
#include <Wire.h>
void setup() {
  Wire.begin();
  Serial.begin(9600);
}
void loop() {
  Wire.beginTransmission(0x40);
  if (Wire.endTransmission() == 0) Serial.println("PCA9685 found at 0x40!");
  delay(2000);
}
```

---

## 🎮 Cara Penggunaan

Buka **Serial Monitor** (Ctrl+Shift+M) dengan baud rate **9600**.

Ketik perintah berikut:

| Perintah | Aksi | Keterangan |
|----------|------|-----------|
| `w` | ▶️ Maju | 4 siklus langkah trot |
| `s` | ⏹️ Stop | Kembali posisi berdiri |
| `d` | ↩️ Putar Kanan | Belok ke kanan |
| `a` | ↪️ Putar Kiri | Belok ke kiri |
| `z` | 🪑 Duduk | Posisi duduk |
| `x` | 👋 Wave | Lambaikan kaki |

---

## 🦿 Gait / Pola Jalan

Robot menggunakan **Trot Gait (Diagonal)** — pola paling stabil untuk robot berkaki 4:

```
Siklus Trot:

  Fase 1: Angkat diagonal A         Fase 2: Injak diagonal A
  ┌──────────────────┐               ┌──────────────────┐
  │  [↑]      [ ]   │               │  [↓]      [ ]   │
  │  KKD      KRD   │               │  KKD      KRD   │
  │  KKB      KRB   │               │  KKB      KRB   │
  │  [ ]      [↑]   │               │  [ ]      [↓]   │
  └──────────────────┘               └──────────────────┘

  ↑ = kaki di udara    ↓ = kaki menyentuh tanah

  Fase 3: Angkat diagonal B         Fase 4: Injak diagonal B
  ┌──────────────────┐               ┌──────────────────┐
  │  [ ]      [↑]   │               │  [ ]      [↓]   │
  │  KKD      KRD   │               │  KKD      KRD   │
  │  KKB      KRB   │               │  KKB      KRB   │
  │  [↑]      [ ]   │               │  [↓]      [ ]   │
  └──────────────────┘               └──────────────────┘

  KKD = Kaki Kiri Depan    KRD = Kaki Kanan Depan
  KKB = Kaki Kiri Belakang KRB = Kaki Kanan Belakang
```

---

## 🎯 Kalibrasi Servo

Jika servo bergetar atau sudut tidak akurat, sesuaikan konstanta berikut di `quadruped_robot.ino`:

```cpp
#define SERVO_MIN   150   // Naikkan jika 0° terlalu jauh
#define SERVO_MAX   600   // Turunkan jika 180° terlalu jauh
#define SERVO_MID   375   // Posisi tengah (90°)
```

**Cara kalibrasi manual:**
1. Set semua servo ke 90° dengan `posisiNetral()`
2. Ukur sudut aktual dengan busur derajat
3. Sesuaikan `SERVO_MIN` / `SERVO_MAX` hingga akurat
4. Uji ulang gerakan

> 💡 Nilai default sudah cocok untuk SG90. Jika menggunakan servo lain, perlu dikalibrasi ulang.

---

## 🚀 Pengembangan Selanjutnya

- [ ] Tambah sensor ultrasonik HC-SR04 untuk obstacle avoidance
- [ ] Kendali via Bluetooth (HC-05) atau WiFi (ESP8266)
- [ ] Implementasi Inverse Kinematics (IK) untuk gerakan lebih natural
- [ ] Mode otomatis / jalan sendiri
- [ ] Penambahan kamera FPV
- [ ] Optimasi gait dengan algoritma CPG (Central Pattern Generator)
- [ ] Versi PCB custom menggantikan breadboard

---

## 👤 Kontributor

| Nama | Peran |
|------|-------|
| **Alfredo** | Desain mekanik, elektronik, pemrograman |

Kontribusi sangat disambut! Silakan buat **Pull Request** atau buka **Issue** untuk saran dan perbaikan.

---

## 📄 Lisensi

Proyek ini dilisensikan di bawah **MIT License** — bebas digunakan, dimodifikasi, dan didistribusikan dengan menyertakan kredit.

```
MIT License © 2026 Alfredo
```

---

<div align="center">

Dibuat dengan ❤️ oleh **Ucok**  
⭐ *Jika proyek ini bermanfaat, jangan lupa beri bintang!* ⭐

</div>