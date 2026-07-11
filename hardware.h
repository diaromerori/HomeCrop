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
// HARDWARE - hardware.h
// ============================================

#ifndef HARDWARE_H
#define HARDWARE_H

#include <Arduino.h>
#include "LiquidCrystal.h"
#include <Keypad.h>

// Pines de relés
#define RELAY_HUMIDITY 8   // Control de riego
#define RELAY_TEMPERATURE 9 // Control de calefacción

// Pines del LCD
#define LCD_RS 2
#define LCD_EN 3
#define LCD_D4 4
#define LCD_D5 5
#define LCD_D6 6
#define LCD_D7 7

// Configuración del teclado
#define KEYPAD_ROWS 4
#define KEYPAD_COLS 4

// Objetos globales
extern LiquidCrystal lcd;
extern Keypad keypad;

// Funciones de inicialización
void initHardware();
char readKeypad();

#endif