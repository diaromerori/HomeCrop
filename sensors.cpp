/*
 * HomeCrop - Sistema de Control de Cultivo Doméstico
 * Copyright (C) 2025 HomeCrop Project Contributors
 *
 * This file is part of HomeCrop.
 *
 * HomeCrop is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * HomeCrop is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

// ============================================
// SENSORES - sensors.cpp
// Lectura y validación de sensores
// ============================================

#include "config.h"
#include "sensors.h"

// Objetos globales (inicializados con el pin de config.h)
OneWire oneWire(TEMP_SENSOR_PIN);
DallasTemperature tempSensor(&oneWire);

// Variables privadas
static int consecutiveErrors = 0;
static const int MAX_ERRORS = 5;

// ============================================
// INICIALIZACIÓN
// ============================================

void initSensors() {
  tempSensor.begin();
  
  Serial.println(F("Sensores inicializados:"));
  Serial.print(F("  - DS18B20 en pin "));
  Serial.println(TEMP_SENSOR_PIN);
  Serial.print(F("  - Humedad analógica en pin "));
  Serial.println(SENSOR_PIN);
  
  // Verificar sensor de temperatura
  tempSensor.requestTemperatures();
  float temp = tempSensor.getTempCByIndex(0);
  
  if (isValidTemperature(temp)) {
    Serial.print(F("  - Temp inicial: "));
    Serial.print(temp);
    Serial.println(F("°C"));
  } else {
    Serial.println(F("  - ADVERTENCIA: Sensor DS18B20 no detectado"));
  }
  
  // Verificar sensor de humedad
  int humValue = analogRead(SENSOR_PIN);
  Serial.print(F("  - Humedad ADC: "));
  Serial.println(humValue);
}

// ============================================
// LECTURA DE TEMPERATURA
// ============================================

float readTemperature() {
  tempSensor.requestTemperatures();
  float temp = tempSensor.getTempCByIndex(0);
  
  if (isValidTemperature(temp)) {
    consecutiveErrors = 0;
    return temp;
  }
  
  consecutiveErrors++;
  Serial.print(F("Error lectura temp ("));
  Serial.print(consecutiveErrors);
  Serial.print(F("/"));
  Serial.print(MAX_ERRORS);
  Serial.println(F(")"));
  
  if (consecutiveErrors >= MAX_ERRORS) {
    Serial.println(F("ALERTA: Sensor de temperatura no responde"));
  }
  
  return -999.0; // Valor de error
}

// ============================================
// LECTURA DE HUMEDAD
// ============================================

float readHumidity() {
  int rawValue = analogRead(SENSOR_PIN);
  
  // Debug: mostrar valor crudo
  #ifdef DEBUG_SENSORS
  Serial.print(F("Hum raw: "));
  Serial.println(rawValue);
  #endif
  
  // Mapear valores (AIR_VALUE=seco, WATER_VALUE=húmedo)
  int humidityPercent = map(rawValue, AIR_VALUE, WATER_VALUE, 0, 100);
  
  // Limitar rango
  float result;
  if (humidityPercent >= 100) {
    result = 100.0;
  } else if (humidityPercent <= 0) {
    result = 0.0;
  } else {
    result = (float)humidityPercent;
  }
  
  return result;
}

// ============================================
// VALIDACIÓN
// ============================================

bool isValidTemperature(float temp) {
  // El DS18B20 retorna -127°C en caso de error
  // Rango válido: -50°C a 125°C
  return (temp >= -50.0 && temp <= 125.0 && temp != -127.0);
}

bool isValidHumidity(float hum) {
  return (hum >= 0.0 && hum <= 100.0);
}

// ============================================
// CALIBRACIÓN (OPCIONAL)
// ============================================

void calibrateHumiditySensor() {
  Serial.println(F(""));
  Serial.println(F("=== CALIBRACIÓN SENSOR HUMEDAD ==="));
  Serial.println(F("Coloca el sensor en AIRE SECO"));
  Serial.println(F("Presiona cualquier tecla..."));
  
  while (!Serial.available()) {
    delay(100);
  }
  while (Serial.available()) Serial.read();
  
  // Leer valor en aire
  int airValue = 0;
  for (int i = 0; i < 10; i++) {
    airValue += analogRead(SENSOR_PIN);
    delay(100);
  }
  airValue /= 10;
  
  Serial.print(F("Valor en aire: "));
  Serial.println(airValue);
  
  Serial.println(F(""));
  Serial.println(F("Ahora coloca el sensor en AGUA"));
  Serial.println(F("Presiona cualquier tecla..."));
  
  while (!Serial.available()) {
    delay(100);
  }
  while (Serial.available()) Serial.read();
  
  // Leer valor en agua
  int waterValue = 0;
  for (int i = 0; i < 10; i++) {
    waterValue += analogRead(SENSOR_PIN);
    delay(100);
  }
  waterValue /= 10;
  
  Serial.print(F("Valor en agua: "));
  Serial.println(waterValue);
  
  Serial.println(F(""));
  Serial.println(F("=== RESULTADOS CALIBRACIÓN ==="));
  Serial.print(F("#define AIR_VALUE "));
  Serial.println(airValue);
  Serial.print(F("#define WATER_VALUE "));
  Serial.println(waterValue);
  Serial.println(F(""));
  Serial.println(F("Copia estos valores a config.h"));
}