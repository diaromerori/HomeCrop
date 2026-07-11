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
// SENSORES - sensors.h
// Declaraciones de lectura de sensores
// ============================================

#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "config.h"

// ============================================
// OBJETOS GLOBALES DE SENSORES
// ============================================

extern OneWire oneWire;
extern DallasTemperature tempSensor;

// ============================================
// FUNCIONES DE INICIALIZACIÓN
// ============================================

// Inicializar todos los sensores
void initSensors();

// ============================================
// FUNCIONES DE LECTURA
// ============================================

// Leer temperatura del DS18B20 (retorna °C o -999.0 en error)
float readTemperature();

// Leer humedad del sensor analógico (retorna % 0-100)
float readHumidity();

// ============================================
// FUNCIONES DE VALIDACIÓN
// ============================================

// Verificar si la lectura de temperatura es válida
bool isValidTemperature(float temp);

// Verificar si la lectura de humedad está en rango válido
bool isValidHumidity(float hum);

// ============================================
// FUNCIONES DE CALIBRACIÓN (OPCIONAL)
// ============================================

// Calibrar sensor de humedad (guiado por Serial)
void calibrateHumiditySensor();

#endif // SENSORS_H