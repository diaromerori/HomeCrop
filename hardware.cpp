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
// HARDWARE - hardware.cpp
// Inicialización y manejo de hardware
// ============================================

#include "hardware.h"

// Configuración del teclado
const byte ROWS = 4;
const byte COLS = 4;

char hexaKeys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {36, 34, 32, 30};
byte colPins[COLS] = {28, 26, 24, 22};

// Objetos globales
LiquidCrystal lcd(LCD_RS, LCD_EN, LCD_D4, LCD_D5, LCD_D6, LCD_D7);
Keypad keypad = Keypad(makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS);

// ============================================
// INICIALIZACIÓN
// ============================================

void initHardware() {
  // Configurar pines de relés
  pinMode(RELAY_HUMIDITY, OUTPUT);
  pinMode(RELAY_TEMPERATURE, OUTPUT);
  
  // Apagar relés (active LOW)
  digitalWrite(RELAY_HUMIDITY, HIGH);
  digitalWrite(RELAY_TEMPERATURE, HIGH);
  
  // Inicializar comunicación serial
  Serial.begin(9600);
  Serial1.begin(115200);
  
  Serial.println(F(""));
  Serial.println(F("============================"));
  Serial.println(F("    Sistema HomeCrop v1.0   "));
  Serial.println(F("============================"));
  
  delay(1000);
  
  Serial.println(F("Hardware inicializado"));
  Serial.print(F("  - Relé riego: Pin "));
  Serial.println(RELAY_HUMIDITY);
  Serial.print(F("  - Relé calefacción: Pin "));
  Serial.println(RELAY_TEMPERATURE);
  Serial.println(F("  - Serial: 9600 baud"));
  Serial.println(F("  - ESP-01: 115200 baud"));
}

// ============================================
// LECTURA DE TECLADO
// ============================================

char readKeypad() {
  return keypad.getKey();
}