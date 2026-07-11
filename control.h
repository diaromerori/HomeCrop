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
// CONTROL - control.h
// Declaraciones del sistema de control
// ============================================

#ifndef CONTROL_H
#define CONTROL_H

#include <Arduino.h>

// ============================================
// ESTRUCTURA DE ESTADO DEL SISTEMA
// ============================================

typedef struct {
  bool heatingActive;      // Estado de la calefacción
  bool irrigationActive;   // Estado del riego
  float currentTemp;       // Temperatura actual leída
  float currentHum;        // Humedad actual leída
  int targetTemp;          // Temperatura objetivo
  int targetHum;           // Humedad objetivo
} SystemState;

// Variable global del estado del sistema
extern SystemState systemState;

// ============================================
// FUNCIONES DE CONTROL
// ============================================

// Actualizar control principal (lee sensores y ejecuta control)
void updateControl();

// Control de temperatura con histéresis
void controlTemperature(float current, int target);

// Control de humedad con histéresis
void controlHumidity(float current, int target);

// ============================================
// FUNCIONES DE RELÉS - CALEFACCIÓN
// ============================================

void turnOnHeating();
void turnOffHeating();

// ============================================
// FUNCIONES DE RELÉS - RIEGO
// ============================================

void turnOnIrrigation();
void turnOffIrrigation();

// ============================================
// FUNCIONES GENERALES
// ============================================

// Detener todos los relés
void stopAllRelays();

// Mostrar estado del sistema en Serial
void printSystemStatus();

#endif // CONTROL_H