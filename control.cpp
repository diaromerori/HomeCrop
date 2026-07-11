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
// CONTROL - control.cpp
// Lógica de control con histéresis
// ============================================

#include "control.h"
#include "config.h"
#include "hardware.h"
#include "sensors.h"

// Estado del sistema
SystemState systemState = {
  .heatingActive = false,
  .irrigationActive = false,
  .currentTemp = 0.0,
  .currentHum = 0.0,
  .targetTemp = 0,
  .targetHum = 0
};

// Variables privadas
static unsigned long lastControlUpdate = 0;
static const unsigned long CONTROL_UPDATE_INTERVAL = 1000; // 1 segundo

// ============================================
// ACTUALIZACIÓN DEL CONTROL
// ============================================

void updateControl() {
  // No actualizar muy frecuentemente para evitar oscilaciones
  if (millis() - lastControlUpdate < CONTROL_UPDATE_INTERVAL) {
    return;
  }
  
  lastControlUpdate = millis();
  
  // Leer sensores
  systemState.currentTemp = readTemperature();
  systemState.currentHum = readHumidity();
  
  // Actualizar objetivos
  systemState.targetTemp = targetTemperature;
  systemState.targetHum = targetHumidity;
  
  // Aplicar control
  if (isValidTemperature(systemState.currentTemp)) {
    controlTemperature(systemState.currentTemp, systemState.targetTemp);
  } else {
    // Si hay error en sensor, apagar por seguridad
    turnOffHeating();
    Serial.println(F("Control temp: Sensor inválido, apagando"));
  }
  
  if (isValidHumidity(systemState.currentHum)) {
    controlHumidity(systemState.currentHum, systemState.targetHum);
  }
}

// ============================================
// CONTROL DE TEMPERATURA (con histéresis)
// ============================================

void controlTemperature(float current, int target) {
  // Evitar control si no hay objetivo configurado
  if (target == 0) {
    if (systemState.heatingActive) {
      turnOffHeating();
    }
    return;
  }
  
  // Control con histéresis
  if (current > target + TEMP_HYSTERESIS) {
    // Temperatura muy alta, apagar calefacción
    if (systemState.heatingActive) {
      turnOffHeating();
    }
  } 
  else if (current < target - TEMP_HYSTERESIS) {
    // Temperatura muy baja, encender calefacción
    if (!systemState.heatingActive) {
      turnOnHeating();
    }
  }
  // En la banda muerta (target±1°C) no hacer nada
}

// ============================================
// CONTROL DE HUMEDAD (con histéresis)
// ============================================

void controlHumidity(float current, int target) {
  // Evitar control si no hay objetivo configurado
  if (target == 0) {
    if (systemState.irrigationActive) {
      turnOffIrrigation();
    }
    return;
  }
  
  // Control con histéresis
  if (current > target + HUM_HYSTERESIS) {
    // Humedad muy alta, apagar riego
    if (systemState.irrigationActive) {
      turnOffIrrigation();
    }
  } 
  else if (current < target - HUM_HYSTERESIS) {
    // Humedad muy baja, encender riego
    if (!systemState.irrigationActive) {
      turnOnIrrigation();
    }
  }
  // En la banda muerta (target±5%) no hacer nada
}

// ============================================
// CONTROL DE RELÉS - CALEFACCIÓN
// ============================================

void turnOnHeating() {
  digitalWrite(RELAY_TEMPERATURE, LOW); // Relé activo bajo
  systemState.heatingActive = true;
  
  Serial.println(F(""));
  Serial.println(F("🔥 CALEFACCIÓN ENCENDIDA"));
  Serial.print(F("   Temp: "));
  Serial.print(systemState.currentTemp);
  Serial.print(F("°C -> Objetivo: "));
  Serial.print(systemState.targetTemp);
  Serial.println(F("°C"));
}

void turnOffHeating() {
  digitalWrite(RELAY_TEMPERATURE, HIGH);
  systemState.heatingActive = false;
  
  Serial.println(F(""));
  Serial.println(F("❄️  CALEFACCIÓN APAGADA"));
  Serial.print(F("   Temp: "));
  Serial.print(systemState.currentTemp);
  Serial.print(F("°C (Objetivo: "));
  Serial.print(systemState.targetTemp);
  Serial.println(F("°C)"));
}

// ============================================
// CONTROL DE RELÉS - RIEGO
// ============================================

void turnOnIrrigation() {
  digitalWrite(RELAY_HUMIDITY, LOW); // Relé activo bajo
  systemState.irrigationActive = true;
  
  Serial.println(F(""));
  Serial.println(F("💧 RIEGO ENCENDIDO"));
  Serial.print(F("   Hum: "));
  Serial.print(systemState.currentHum);
  Serial.print(F("% -> Objetivo: "));
  Serial.print(systemState.targetHum);
  Serial.println(F("%"));
}

void turnOffIrrigation() {
  digitalWrite(RELAY_HUMIDITY, HIGH);
  systemState.irrigationActive = false;
  
  Serial.println(F(""));
  Serial.println(F("🌵 RIEGO APAGADO"));
  Serial.print(F("   Hum: "));
  Serial.print(systemState.currentHum);
  Serial.print(F("% (Objetivo: "));
  Serial.print(systemState.targetHum);
  Serial.println(F("%)"));
}

// ============================================
// DETENER TODOS LOS RELÉS
// ============================================

void stopAllRelays() {
  turnOffHeating();
  turnOffIrrigation();
  
  Serial.println(F(""));
  Serial.println(F("⏸️  Sistema detenido - Todos los relés apagados"));
  Serial.println(F(""));
}

// ============================================
// INFORMACIÓN DEL SISTEMA
// ============================================

void printSystemStatus() {
  Serial.println(F(""));
  Serial.println(F("═══════════════════════════════"));
  Serial.println(F("   ESTADO DEL SISTEMA"));
  Serial.println(F("═══════════════════════════════"));
  
  Serial.print(F("Temperatura: "));
  Serial.print(systemState.currentTemp, 1);
  Serial.print(F("°C / Objetivo: "));
  Serial.print(systemState.targetTemp);
  Serial.println(F("°C"));
  
  Serial.print(F("Calefacción: "));
  Serial.println(systemState.heatingActive ? F("🔥 ON") : F("❄️  OFF"));
  
  Serial.println(F(""));
  
  Serial.print(F("Humedad: "));
  Serial.print(systemState.currentHum, 1);
  Serial.print(F("% / Objetivo: "));
  Serial.print(systemState.targetHum);
  Serial.println(F("%"));
  
  Serial.print(F("Riego: "));
  Serial.println(systemState.irrigationActive ? F("💧 ON") : F("🌵 OFF"));
  
  Serial.println(F("═══════════════════════════════"));
  Serial.println(F(""));
}

