/*
 * ============================================================
 *  ROBOT QUADRUPED - 4 KAKI x 2 SERVO  (8 Servo Total)
 *  Hardware : Arduino Uno + PCA9685 (I2C PWM Driver)
 *  Library  : Adafruit PWM Servo Driver Library
 *             Install via Library Manager: "Adafruit PWM Servo Driver"
 * ============================================================
 *
 *  WIRING RINGKAS:
 *   Arduino A4 (SDA) --> PCA9685 SDA
 *   Arduino A5 (SCL) --> PCA9685 SCL
 *   Arduino 5V       --> PCA9685 VCC
 *   Arduino GND      --> PCA9685 GND
 *   Regulator 5V     --> PCA9685 V+ (power servo)
 *   7.4V baterai     --> Input regulator
 *
 *  CHANNEL SERVO:
 *   CH0 = Kaki Kiri Depan   - BAHU
 *   CH1 = Kaki Kiri Depan   - LUTUT
 *   CH2 = Kaki Kanan Depan  - BAHU
 *   CH3 = Kaki Kanan Depan  - LUTUT
 *   CH4 = Kaki Kiri Belakang  - BAHU
 *   CH5 = Kaki Kiri Belakang  - LUTUT
 *   CH6 = Kaki Kanan Belakang - BAHU
 *   CH7 = Kaki Kanan Belakang - LUTUT
 *
 *  SERVO: SG90 / MG90S (4.8-6V, 180 derajat)
 * ============================================================
 */

#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

// ── Objek PCA9685 (alamat default 0x40)
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);

// ── Konstanta PWM untuk SG90/MG90S
#define SERVO_FREQ   50      // 50 Hz
#define SERVO_MIN   150      // ~0 derajat
#define SERVO_MAX   600      // ~180 derajat
#define SERVO_MID   375      // ~90 derajat (posisi tengah)

// ── Index channel servo
#define CH_KKD_BAHU   0   // Kaki Kiri Depan - Bahu
#define CH_KKD_LUTUT  1   // Kaki Kiri Depan - Lutut
#define CH_KRD_BAHU   2   // Kaki Kanan Depan - Bahu
#define CH_KRD_LUTUT  3   // Kaki Kanan Depan - Lutut
#define CH_KKB_BAHU   4   // Kaki Kiri Belakang - Bahu
#define CH_KKB_LUTUT  5   // Kaki Kiri Belakang - Lutut
#define CH_KRB_BAHU   6   // Kaki Kanan Belakang - Bahu
#define CH_KRB_LUTUT  7   // Kaki Kanan Belakang - Lutut

// ── Delay antar langkah (ms)
#define STEP_DELAY  200

// ── Konversi derajat ke nilai PWM
int derajatKePwm(int derajat) {
  derajat = constrain(derajat, 0, 180);
  return map(derajat, 0, 180, SERVO_MIN, SERVO_MAX);
}

// ── Gerakkan satu servo ke sudut tertentu
void setServo(int channel, int derajat) {
  pwm.setPWM(channel, 0, derajatKePwm(derajat));
}

// ── Gerakkan semua servo sekaligus (posisi awal/reset)
void posisiNetral() {
  // Bahu semua kaki: 90 derajat
  // Lutut semua kaki: 90 derajat
  for (int ch = 0; ch < 8; ch++) {
    setServo(ch, 90);
  }
  delay(500);
}

// ── Berdiri: bahu tegak, lutut sedikit menekuk
void berdiri() {
  setServo(CH_KKD_BAHU,  90);  setServo(CH_KKD_LUTUT, 70);
  setServo(CH_KRD_BAHU,  90);  setServo(CH_KRD_LUTUT, 70);
  setServo(CH_KKB_BAHU,  90);  setServo(CH_KKB_LUTUT, 70);
  setServo(CH_KRB_BAHU,  90);  setServo(CH_KRB_LUTUT, 70);
  delay(500);
}

/*
 *  POLA JALAN - TROT GAIT (diagonal)
 *  Kaki gerak bersamaan secara diagonal:
 *    Kelompok A: Kiri Depan + Kanan Belakang
 *    Kelompok B: Kanan Depan + Kiri Belakang
 *
 *  Fase per langkah:
 *    1. Angkat kaki kelompok A, geser ke depan
 *    2. Turunkan kaki kelompok A (injak)
 *    3. Angkat kaki kelompok B, geser ke depan
 *    4. Turunkan kaki kelompok B (injak)
 */

// Angkat satu kaki (lutut tekuk lebih dalam)
void angkatKaki(int ch_bahu, int ch_lutut, int arahBahu) {
  setServo(ch_lutut, 50);          // tekuk lutut (angkat)
  setServo(ch_bahu, arahBahu);     // geser bahu ke depan
  delay(STEP_DELAY);
}

// Turunkan satu kaki (lutut kembali ke posisi berdiri)
void turunKaki(int ch_lutut) {
  setServo(ch_lutut, 70);          // turunkan kaki
  delay(STEP_DELAY / 2);
}

// Dorong tubuh ke depan (bahu ke arah belakang)
void dorongKaki(int ch_bahu, int arahDorong) {
  setServo(ch_bahu, arahDorong);
  delay(STEP_DELAY);
}

// ── Satu siklus langkah maju (trot)
void langkahMaju() {
  // Fase 1: Angkat diagonal A (KKD + KRB), geser ke depan
  angkatKaki(CH_KKD_BAHU, CH_KKD_LUTUT, 110);  // KKD bahu maju
  angkatKaki(CH_KRB_BAHU, CH_KRB_LUTUT, 110);  // KRB bahu maju

  // Fase 2: Turunkan diagonal A
  turunKaki(CH_KKD_LUTUT);
  turunKaki(CH_KRB_LUTUT);

  // Fase 3: Angkat diagonal B (KRD + KKB), geser ke depan
  angkatKaki(CH_KRD_BAHU, CH_KRD_LUTUT, 70);   // KRD bahu maju
  angkatKaki(CH_KKB_BAHU, CH_KKB_LUTUT, 70);   // KKB bahu maju

  // Fase 4: Turunkan diagonal B
  turunKaki(CH_KRD_LUTUT);
  turunKaki(CH_KKB_LUTUT);
}

// ── Berputar ke kanan
void putarKanan() {
  // Kaki kiri maju, kaki kanan mundur
  setServo(CH_KKD_LUTUT, 50);   setServo(CH_KKD_BAHU, 110);
  setServo(CH_KKB_LUTUT, 50);   setServo(CH_KKB_BAHU, 110);
  delay(STEP_DELAY);

  setServo(CH_KKD_LUTUT, 70);
  setServo(CH_KKB_LUTUT, 70);
  delay(STEP_DELAY / 2);

  setServo(CH_KRD_LUTUT, 50);   setServo(CH_KRD_BAHU, 70);
  setServo(CH_KRB_LUTUT, 50);   setServo(CH_KRB_BAHU, 70);
  delay(STEP_DELAY);

  setServo(CH_KRD_LUTUT, 70);
  setServo(CH_KRB_LUTUT, 70);
  delay(STEP_DELAY / 2);
}

// ── Animasi duduk
void duduk() {
  setServo(CH_KKD_LUTUT, 45);
  setServo(CH_KRD_LUTUT, 45);
  setServo(CH_KKB_LUTUT, 110);
  setServo(CH_KRB_LUTUT, 110);
  delay(500);
}

// ── Lambaikan kaki depan (wave)
void waveKaki() {
  for (int i = 0; i < 3; i++) {
    setServo(CH_KKD_LUTUT, 40);
    setServo(CH_KKD_BAHU, 60);
    delay(300);
    setServo(CH_KKD_BAHU, 120);
    delay(300);
  }
  setServo(CH_KKD_LUTUT, 70);
  setServo(CH_KKD_BAHU, 90);
  delay(400);
}

// ============================================================
//  SETUP
// ============================================================
void setup() {
  Serial.begin(9600);
  Serial.println("=== Robot Quadruped Aktif ===");

  pwm.begin();
  pwm.setOscillatorFrequency(27000000);  // kalibrasi osilator PCA9685
  pwm.setPWMFreq(SERVO_FREQ);

  delay(100);

  Serial.println("Menuju posisi netral...");
  posisiNetral();
  delay(1000);

  Serial.println("Berdiri...");
  berdiri();
  delay(1500);

  Serial.println("Siap! Kirim perintah via Serial:");
  Serial.println("  w = maju    s = stop");
  Serial.println("  d = kanan   a = kiri");
  Serial.println("  z = duduk   x = wave");
}

// ============================================================
//  LOOP - Kontrol via Serial Monitor
// ============================================================
void loop() {
  if (Serial.available() > 0) {
    char cmd = Serial.read();

    switch (cmd) {
      case 'w':
        Serial.println(">> MAJU");
        for (int i = 0; i < 4; i++) langkahMaju();
        berdiri();
        break;

      case 'd':
        Serial.println(">> PUTAR KANAN");
        putarKanan();
        berdiri();
        break;

      case 'a':
        // Putar kiri = mirror kanan (swap kiri/kanan)
        Serial.println(">> PUTAR KIRI");
        // implementasi sederhana: balik logika putarKanan
        setServo(CH_KRD_LUTUT, 50);  setServo(CH_KRD_BAHU, 70);
        setServo(CH_KRB_LUTUT, 50);  setServo(CH_KRB_BAHU, 70);
        delay(STEP_DELAY);
        setServo(CH_KRD_LUTUT, 70);
        setServo(CH_KRB_LUTUT, 70);
        delay(STEP_DELAY / 2);
        setServo(CH_KKD_LUTUT, 50);  setServo(CH_KKD_BAHU, 110);
        setServo(CH_KKB_LUTUT, 50);  setServo(CH_KKB_BAHU, 110);
        delay(STEP_DELAY);
        setServo(CH_KKD_LUTUT, 70);
        setServo(CH_KKB_LUTUT, 70);
        delay(STEP_DELAY / 2);
        berdiri();
        break;

      case 's':
        Serial.println(">> STOP");
        berdiri();
        break;

      case 'z':
        Serial.println(">> DUDUK");
        duduk();
        break;

      case 'x':
        Serial.println(">> WAVE");
        waveKaki();
        break;

      default:
        break;
    }
  }
}
