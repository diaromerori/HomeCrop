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
// CONFIGURACIONES - config.h
// Constantes y variables globales del sistema
// ============================================

#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ============================================
// INFORMACIÓN DEL SISTEMA
// ============================================

#define VERSION "1.1.0"
#define PROJECT_NAME "HomeCrop"

// ============================================
// PINES DE SENSORES
// ============================================

// Sensor de temperatura DS18B20 (OneWire)
#define TEMP_SENSOR_PIN 10

// Sensor de humedad del suelo (analógico)
#define SENSOR_PIN A0

// ============================================
// CALIBRACIÓN DEL SENSOR DE HUMEDAD
// ============================================

#define AIR_VALUE 904      // Valor ADC cuando el sensor está en aire seco
#define WATER_VALUE 822    // Valor ADC cuando el sensor está en agua

// ============================================
// CONFIGURACIÓN DE COMUNICACIÓN
// ============================================

#define SERIAL_BAUD 9600        // Baudrate para Serial (debug)
#define ESP01_BAUD 115200       // Baudrate para Serial1 (ESP-01)
#define WIFI_TIMEOUT 15000      // Timeout para conexión WiFi (ms)

// ============================================
// CONFIGURACIÓN DE CONTROL
// ============================================

// Histéresis para control ON/OFF
#define TEMP_HYSTERESIS 1       // ±1°C
#define HUM_HYSTERESIS 5        // ±5%

// Intervalo de envío de datos al servidor
#define SEND_INTERVAL 10000     // 10 segundos (en milisegundos)

// ============================================
// CONFIGURACIÓN DEL SERVIDOR
// ============================================
// Reemplaza SERVER_IP por la IP o dominio de tu propio servidor
// de monitoreo antes de compilar (valor de ejemplo, no real).

#define SERVER_IP "192.0.2.1"
#define SERVER_PORT 8080

// ============================================
// AUTENTICACION API
// ============================================
// Genera un token desde Dashboard > Tokens y reemplaza este valor.
// El token se muestra una sola vez al crearlo; guardalo antes de cerrar.
// No subas el token real a ningun repositorio publico.

#define API_TOKEN "your-bearer-token-here"


// ============================================
// RANGOS VÁLIDOS DE CONFIGURACIÓN
// ============================================

#define MIN_TEMP 5      // Temperatura mínima permitida (°C)
#define MAX_TEMP 40     // Temperatura máxima permitida (°C)
#define MIN_HUM 20      // Humedad mínima permitida (%)
#define MAX_HUM 90      // Humedad máxima permitida (%)

// ============================================
// PINES DE RELÉS
// ============================================

#define RELAY_HUMIDITY 8        // Pin del relé de control de riego
#define RELAY_TEMPERATURE 9     // Pin del relé de control de calefacción

// ============================================
// OPCIONES DE DEBUG (comentar para desactivar)
// ============================================

// #define DEBUG_SENSORS       // Mostrar lecturas crudas de sensores
// #define DEBUG_ESP01         // Mostrar comunicación AT con ESP-01
// #define DEBUG_CONTROL       // Mostrar decisiones del control

// ============================================
// VARIABLES GLOBALES (declaraciones)
// ============================================

// Valores objetivo configurados por el usuario
extern int targetTemperature;   // Temperatura objetivo en °C
extern int targetHumidity;      // Humedad objetivo en %

// Control de tiempo para envío de datos
extern unsigned long previousMillis;

// ============================================
// MACROS ÚTILES
// ============================================

// Conversión de ASCII a número
#define CHAR_TO_INT(c) ((int)(c) - 48)

// Mapeo de valores
#define MAP_HUMIDITY(raw) map(raw, AIR_VALUE, WATER_VALUE, 0, 100)

#endif // CONFIG_H
