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
// ARCHIVO PRINCIPAL - HomeCrop.ino
// ============================================

#include "config.h"
#include "hardware.h"
#include "lcd_chars.h"
#include "ui_menu.h"
#include "sensors.h"
#include "control.h"
#include "wifi_comm.h"

void setup() {
  // Inicialización de hardware
  initHardware();
  
  // Inicialización de sensores
  initSensors();
  
  // Inicialización LCD con caracteres personalizados
  initLCD();
  
  // Configuración WiFi
  setupWiFi();
  
  // Mostrar logo inicial
  showInitialScreen();
}

void loop() {
  // Verificar datos del ESP-01
  checkWiFiSerial();
  
  // Esperar tecla 'D' para entrar al menú
  char key = readKeypad();
  if (key == 'D') {
    showMainMenu();
  }
}