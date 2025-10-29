// #include "Arduino.h"
// #include "ADS1115-Driver.h"

// ADS1115 ads1115 = ADS1115(ADS1115_I2C_ADDR_GND);

// // ----- User settings -----
// #define Vref 4.096                        // ADS1115 PGA ±4.096 V
// // #define R1 990.5                          // Divider top (to ADS input)
// // #define R2 1980.0                         // Divider bottom (to GND)
// #define R1 1000.0                          // Divider top (to ADS input)
// #define R2 2000.0                         // Divider bottom (to GND)
// #define DR_16SPS                          // Keep your 16 SPS setting (stable, low noise)
// static const uint16_t CAL_SAMPLES = 300;  // samples to average for offset
// static const uint16_t CAL_DELAY_MS = 2;   // ms between calibration samples
// static const uint8_t SMA_N = 10;         // simple moving average window

// // ----- Globals -----
// float offset_mV = 2480.0;  // default (your old hard-coded value), replaced after calibration
// float smaBuf[SMA_N] = { 0 };
// uint8_t smaIdx = 0;
// uint8_t smaCount = 0;
// float smaSum = 0.0f;

// // ---------- Helpers ----------
// int16_t readRaw(uint8_t mux) {
// 	ads1115.setMultiplexer(mux);
// 	ads1115.startSingleConvertion();

// 	delayMicroseconds(25);                        // wake-up time
// 	while (ads1115.getOperationalStatus() == 0) { /* wait */
// 	}

// 	return (int16_t)ads1115.readRawValue();  // ADS1115 is signed
// }

// // Convert raw ADC -> millivolts at ADS pin
// // LSB = Vref / 32768; we output mV
// float adc_mV_from_raw(int16_t raw) {
// 	return (float)raw * (Vref * 1000.0f) / 32768.0f;  // mV at ADS input pin
// }

// // Undo the divider: sensor side mV (before R1/R2)
// float sensor_mV_from_adc_mV(float adc_mV) {
// 	return adc_mV * ((R1 + R2) / R2);
// }

// // Rolling simple moving average
// float sma_push(float x) {
// 	if (smaCount < SMA_N) {
// 		smaBuf[smaCount++] = x;
// 		smaSum += x;
// 		return smaSum / smaCount;
// 	} else {
// 		smaSum -= smaBuf[smaIdx];
// 		smaBuf[smaIdx] = x;
// 		smaSum += x;
// 		smaIdx = (smaIdx + 1) % SMA_N;
// 		return smaSum / SMA_N;
// 	}
// }

// // Calibrate offset (in mV at sensor side)
// void calibrate_offset() {
// 	Serial.println(F("\n[CAL] Keep input steady at zero. Calibrating..."));
// 	double acc = 0.0;
// 	for (uint16_t i = 0; i < CAL_SAMPLES; ++i) {
// 		int16_t raw = readRaw(ADS1115_MUX_AIN0_GND);
// 		float adc_mV = adc_mV_from_raw(raw);
// 		float sens_mV = sensor_mV_from_adc_mV(adc_mV);
// 		acc += sens_mV;
// 		delay(CAL_DELAY_MS);
// 	}
// 	offset_mV = (float)(acc / CAL_SAMPLES);
// 	Serial.print(F("[CAL] Done. offset_mV = "));
// 	Serial.print(offset_mV, 3);
// 	Serial.println(F(" mV\n"));

// 	// reset SMA after calibration so the new baseline takes effect immediately
// 	for (uint8_t i = 0; i < SMA_N; ++i) smaBuf[i] = 0;
// 	smaIdx = 0;
// 	smaCount = 0;
// 	smaSum = 0.0f;
// }

// // ---------- Arduino ----------
// void setup() {
// 	Serial.begin(115200);
// 	while (!Serial) {}

// 	ads1115.reset();
// 	ads1115.setDeviceMode(ADS1115_MODE_SINGLE);
// 	ads1115.setDataRate(ADS1115_DR_128_SPS);  // keep your original DR
// 	ads1115.setPga(ADS1115_PGA_4_096);

// 	delay(50);
// 	calibrate_offset();

// 	Serial.println(F("Send 'c' to recalibrate offset.\n"));
// }

// void loop() {
// 	// Optional serial command to recalibrate
// 	if (Serial.available()) {
// 		char ch = (char)Serial.read();
// 		if (ch == 'c' || ch == 'C') {
// 			calibrate_offset();
// 		}
// 	}

// 	// 1) Read
// 	int16_t raw;
// 	float adc_mV;
// 	float sensor_mV;
// 	float mapped;
// 	float mapped_sma;
// 	// for (int i = 0; i < 50; i++) {
// 		raw = readRaw(ADS1115_MUX_AIN0_GND);
// 		adc_mV = adc_mV_from_raw(raw);
// 		sensor_mV = sensor_mV_from_adc_mV(adc_mV);
// 		mapped = (sensor_mV - offset_mV) / 185.0;
// 		mapped_sma = sma_push(mapped);
// 	// }

// 	// 5) Print
// 	Serial.print(F("\ecRAW=\t\t\e[0;32m"));
// 	Serial.println(raw);
// 	Serial.print("\e[0;0m");

// 	Serial.print(F("ADC_mV=\t\t\e[0;32m"));
// 	Serial.println(adc_mV, 3);
// 	Serial.print("\e[0;0m");

// 	Serial.print(F("Sens_mV=\t\e[0;32m"));
// 	Serial.println(sensor_mV, 3);
// 	Serial.print("\e[0;0m");

// 	Serial.print(F("Offset_mV=\t\e[0;32m"));
// 	Serial.println(offset_mV, 3);
// 	Serial.print("\e[0;0m");

// 	Serial.print(F("Out=\t\t\e[0;32m"));
// 	Serial.println(mapped, 3);
// 	Serial.print("\e[0;0m");

// 	Serial.print(F("SMA(5)=\t\t\e[0;32m"));
// 	Serial.println(mapped_sma, 3);
// 	Serial.print("\e[0;0m");

// 	delay(100);
// }



// #include "Arduino.h"
// #include "ADS1115-Driver.h"

// ADS1115 ads1115 = ADS1115(ADS1115_I2C_ADDR_GND);
// #define Vref 4.096
// #define R1 990.5
// #define R2 1980.0

// uint16_t readValue(uint8_t input) {
// 	ads1115.setMultiplexer(input);
// 	ads1115.startSingleConvertion();

// 	delayMicroseconds(25); // The ADS1115 needs to wake up from sleep mode and usually it takes 25 uS to do that

// 	while (ads1115.getOperationalStatus() == 0);

// 	return ads1115.readRawValue();
// }

// void setup() {
// 	Serial.begin(115200);

// 	ads1115.reset();
// 	ads1115.setDeviceMode(ADS1115_MODE_SINGLE);
// 	ads1115.setDataRate(ADS1115_DR_16_SPS);
// 	ads1115.setPga(ADS1115_PGA_4_096);
// }

// void loop() {
// 	uint16_t value0 = readValue(ADS1115_MUX_AIN0_GND);

// 	Serial.print("Values: ");
// 	Serial.print("IN 0: ");
// 	Serial.print(value0);
// 	Serial.print(" ");
// 	float voltage = ((value0 * Vref) / 32.768);
// 	float current = voltage * ((R2 + R1) / R2);
// 	Serial.print(voltage);
// 	Serial.print(" ");
// 	Serial.println((current - 2480.0) * 10 - 72.0);

// 	delay(100);
// }

#include "Arduino.h"
#include "ADS1115-Driver.h"

ADS1115 ads1115 = ADS1115(ADS1115_I2C_ADDR_GND);

// ================== User settings ==================
#define Vref 4.096            // ADS1115 PGA ±4.096 V
#define R1   1000.0           // Divider top (to ADS input)
#define R2   2000.0           // Divider bottom (to GND)

// ความไวของ ACS712 (mV/A): 5A=185, 20A=100, 30A=66
#define SENS_MV_PER_A 185.0f

// การเก็บค่า offset
static const uint16_t CAL_SAMPLES   = 300;
static const uint16_t CAL_DELAY_MS  = 2;

// Simple moving average (ลด noise)
static const uint8_t  SMA_N = 10;

// ================== Globals ==================
float   offset_mV = 2480.0f;        // ถูกแทนที่หลัง calibrate
float   smaBuf[SMA_N] = {0};
uint8_t smaIdx   = 0;
uint8_t smaCount = 0;
float   smaSum   = 0.0f;

// ================== Quadratic Calibration ==================
// จากการฟิตข้อมูลรวมทั้งชุด:
// โมเดล:  ACS_raw = LIN*x + QUAD*x^2 + Bcal   (x = true current)
// หมายเหตุ: เทอมเชิงเส้น = LIN, เทอมกำลังสอง = QUAD
static const double LIN  =  0.9992308011882151;    // coefficient of x
static const double QUAD = -0.003365334424179174;  // coefficient of x^2
static const double Bcal = -0.001151494270925202;  // intercept

// ย้อนกลับสมการกำลังสอง เพื่อแปลง I_raw (ACS) -> x (true current)
float calibrate_quadratic(float I_raw)
{
  // แก้สมการ: QUAD*x^2 + LIN*x + (Bcal - I_raw) = 0
  const double C = (double)Bcal - (double)I_raw;
  double D = LIN*LIN - 4.0*QUAD*C;         // discriminant
  if (D < 0) D = 0;                        // เผื่อเหตุการณ์ edge case

  const double sqrtD = sqrt(D);
  const double r1 = (-LIN + sqrtD) / (2.0*QUAD);
  const double r2 = (-LIN - sqrtD) / (2.0*QUAD);

  // เลือกรากที่เป็นไปได้ (ค่าบวกและอยู่ในช่วงสมเหตุสมผล)
  double x = (r1 > 0 && r1 < 100.0) ? r1 : r2;

  // เผื่อกรณีที่ยังไม่ปลอดภัย → ใช้ linear คร่าว ๆ
  if (!(x > 0) || isnan(x) || isinf(x)) {
    x = ((double)I_raw - Bcal) / LIN;
  }
  return (float)x;
}

// ================== Helpers ==================
int16_t readRaw(uint8_t mux)
{
  ads1115.setMultiplexer(mux);
  ads1115.startSingleConvertion();
  delayMicroseconds(25);                    // wake-up time
  while (ads1115.getOperationalStatus() == 0) { /* wait */ }
  return (int16_t)ads1115.readRawValue();   // signed
}

// raw ADC -> mV at ADS pin (LSB = Vref/32768)
float adc_mV_from_raw(int16_t raw)
{
  return (float)raw * (Vref * 1000.0f) / 32768.0f;
}

// ย้อนหาระดับแรงดันฝั่งเซนเซอร์ (ก่อน R1/R2)
float sensor_mV_from_adc_mV(float adc_mV)
{
  return adc_mV * ((R1 + R2) / R2);
}

// Simple moving average
float sma_push(float x)
{
  if (smaCount < SMA_N) {
    smaBuf[smaCount++] = x;
    smaSum += x;
    return smaSum / smaCount;
  } else {
    smaSum -= smaBuf[smaIdx];
    smaBuf[smaIdx] = x;
    smaSum += x;
    smaIdx = (smaIdx + 1) % SMA_N;
    return smaSum / SMA_N;
  }
}

// คาลิเบรต offset (mV ที่ฝั่งเซนเซอร์)
void calibrate_offset()
{
  Serial.println(F("\n[CAL] Keep input at ZERO current. Calibrating..."));
  double acc = 0.0;
  for (uint16_t i = 0; i < CAL_SAMPLES; ++i) {
    const int16_t raw   = readRaw(ADS1115_MUX_AIN0_GND);
    const float   adcV  = adc_mV_from_raw(raw);
    const float   sensV = sensor_mV_from_adc_mV(adcV);
    acc += sensV;
    delay(CAL_DELAY_MS);
  }
  offset_mV = (float)(acc / CAL_SAMPLES);
  Serial.print(F("[CAL] Done. offset_mV = "));
  Serial.print(offset_mV, 3);
  Serial.println(F(" mV\n"));

  // reset SMA
  for (uint8_t i = 0; i < SMA_N; ++i) smaBuf[i] = 0;
  smaIdx = 0;
  smaCount = 0;
  smaSum = 0.0f;
}

// ================== Arduino ==================
void setup()
{
  Serial.begin(115200);
  while (!Serial) {}

  ads1115.reset();
  ads1115.setDeviceMode(ADS1115_MODE_SINGLE);
  ads1115.setDataRate(ADS1115_DR_128_SPS);   // 128 SPS (เสถียร/เร็วพอ)
  ads1115.setPga(ADS1115_PGA_4_096);

  delay(50);
  calibrate_offset();

  Serial.println(F("Press 'c' + Enter to recalibrate offset.\n"));
}

void loop()
{
  // สั่ง recalibrate ผ่าน Serial
  if (Serial.available()) {
    const char ch = (char)Serial.read();
    if (ch == 'c' || ch == 'C') calibrate_offset();
  }

  // 1) อ่านค่า & คำนวณกระแสดิบ (A) จากเซนเซอร์
  //    I_raw = (V_sensor - offset_mV) / SENS_mV_per_A
  const int16_t raw       = readRaw(ADS1115_MUX_AIN0_GND);
  const float   adc_mV    = adc_mV_from_raw(raw);
  const float   sensor_mV = sensor_mV_from_adc_mV(adc_mV);
  const float   I_raw     = (sensor_mV - offset_mV) / SENS_MV_PER_A; // (A)
  const float   I_sma     = sma_push(I_raw);

  // 2) แก้ด้วย Quadratic Calibration (invert model)
  const float I_corr     = calibrate_quadratic(I_raw);
  const float I_corrSMA  = calibrate_quadratic(I_sma);

  // 3) แสดงผล
  Serial.print(F("RAW=\t\t"));       Serial.println(raw);
  Serial.print(F("ADC_mV=\t\t"));    Serial.println(adc_mV,    3);
  Serial.print(F("Sens_mV=\t"));     Serial.println(sensor_mV, 3);
  Serial.print(F("Offset_mV=\t"));   Serial.println(offset_mV, 3);

  Serial.print(F("I_raw(A)=\t"));    Serial.println(I_raw,     4);
  Serial.print(F("I_sma(A)=\t"));    Serial.println(I_sma,     4);

  Serial.print(F("I_corr(A)=\t"));   Serial.println(I_corr,    4);
  Serial.print(F("I_corrSMA(A)="));  Serial.println(I_corrSMA, 4);
  Serial.println();

  delay(100);
}
  

