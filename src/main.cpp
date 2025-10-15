#include <Arduino.h>
#include <DHT.h>

// ==== Pinos ====
#define PIN_DHT 4
#define PIN_PH 34        // LDR (ADC)
#define PIN_BTN_N 14
#define PIN_BTN_P 27
#define PIN_BTN_K 33
#define PIN_RELAY 26     // Ativo LOW

// ==== DHT22 ====
#define DHTTYPE DHT22
DHT dht(PIN_DHT, DHTTYPE);

// ==== Config. ====
const float PH_MIN = 6.0;
const float PH_MAX = 6.8;

const int   UMID_BASE_ON = 45;   // caso normal
const int   UMID_PH_ON   = 35;   // pH fora da faixa
const int   UMID_NPK_ON  = 30;   // algum nutriente baixo
const int   UMID_RAIN_ON = 25;   // chuva prevista
const int   UMID_OFF     = 50;   // histerese para desligar

// Flag de chuva prevista (pode vir do Python/Serial ou ser editada no código)
bool rainSoon = false;  // altere via Serial: R1 liga, R0 desliga

// Mapeia leitura ADC (0..4095) para escala de pH (0..14)
float mapPh(int adc) {
  return (adc / 4095.0) * 14.0; // simples; ajuste se quiser calibrar
}

// Lê botões com INPUT_PULLUP (LOW=pressionado)
bool readBtn(int pin) {
  return digitalRead(pin) == LOW; // true = pressionado = BAIXO
}

void setPump(bool on) {
  digitalWrite(PIN_RELAY, on ? LOW : HIGH); // ativo LOW
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(PIN_BTN_N, INPUT_PULLUP);
  pinMode(PIN_BTN_P, INPUT_PULLUP);
  pinMode(PIN_BTN_K, INPUT_PULLUP);

  pinMode(PIN_RELAY, OUTPUT);
  setPump(false);

  // ADC
  #if defined(ESP32)
  analogReadResolution(12); // 0..4095
  #endif

  Serial.println("FarmTech Solutions – Irrigação Inteligente (FIAP)\n");
  Serial.println("Comandos: digite R1 (chuva prevista) ou R0 (sem chuva) no Monitor Serial.");
}

void maybeUpdateRainFromSerial() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == 'R') {
      while (!Serial.available()) {}
      char v = Serial.read();
      if (v == '1') rainSoon = true;
      if (v == '0') rainSoon = false;
      Serial.print("[INFO] rainSoon = "); Serial.println(rainSoon ? "true" : "false");
    }
  }
}

void loop() {
  maybeUpdateRainFromSerial();

  // 1) Sensores
  float h = dht.readHumidity();         // usaremos como umidade do solo (simulada)
  float t = dht.readTemperature();       // só para exibir

  int   adc = analogRead(PIN_PH);
  float ph  = mapPh(adc);

  bool nLow = readBtn(PIN_BTN_N);
  bool pLow = readBtn(PIN_BTN_P);
  bool kLow = readBtn(PIN_BTN_K);

  // 2) Sanidade das leituras
  if (isnan(h) || isnan(t)) {
    Serial.println("[ERRO] Falha ao ler DHT22");
    delay(1000);
    return;
  }

  // 3) Determinar limiar de ligar
  int onThreshold = UMID_BASE_ON;
  String reason = "NORMAL";

  if (rainSoon) { onThreshold = UMID_RAIN_ON; reason = "CHUVA"; }
  else if (nLow || pLow || kLow) { onThreshold = UMID_NPK_ON; reason = "NPK BAIXO"; }
  else if (ph < PH_MIN || ph > PH_MAX) { onThreshold = UMID_PH_ON; reason = "pH FORA"; }

  // 4) Decisão com histerese simples
  static bool pumpOn = false;

  if (!pumpOn && h < onThreshold) {
    pumpOn = true;
  } else if (pumpOn && h >= UMID_OFF) {
    pumpOn = false;
  }

  setPump(pumpOn);

  // 5) Log
  Serial.print("Umid(%): "); Serial.print(h, 1);
  Serial.print(" | Temp(°C): "); Serial.print(t, 1);
  Serial.print(" | pH: "); Serial.print(ph, 2);
  Serial.print(" | N:"); Serial.print(nLow ? "BAIXO" : "OK");
  Serial.print(" P:"); Serial.print(pLow ? "BAIXO" : "OK");
  Serial.print(" K:"); Serial.print(kLow ? "BAIXO" : "OK");
  Serial.print(" | regra: "); Serial.print(reason);
  Serial.print(" (ON<"); Serial.print(onThreshold);
  Serial.print(" / OFF≥"); Serial.print(UMID_OFF); Serial.print(")");
  Serial.print(" | Bomba: "); Serial.println(pumpOn ? "LIGADA" : "DESLIGADA");

  delay(1000);
}
