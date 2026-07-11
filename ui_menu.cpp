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
// MENÚS UI - ui_menu.cpp
// Interfaz de usuario y navegación
// ============================================

#include "ui_menu.h"
#include "hardware.h"
#include "config.h"
#include "sensors.h"
#include "control.h"
#include "wifi_comm.h"
#include "lcd_chars.h"

// ============================================
// PANTALLA INICIAL
// ============================================

void showInitialScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.write(byte(CHAR_TREE_TOP_LEFT));
  lcd.write(byte(CHAR_TREE_TOP_RIGHT));
  lcd.print(F(" HomeCrop"));
  
  lcd.setCursor(0, 1);
  lcd.write(byte(CHAR_TREE_BOTTOM_LEFT));
  lcd.write(byte(CHAR_TREE_BOTTOM_RIGHT));
  lcd.print(F(" D para seguir"));
  
  Serial.println(F("Pantalla inicial mostrada"));
  Serial.println(F("Presiona 'D' para continuar..."));
}

// ============================================
// MENÚ PRINCIPAL
// ============================================

void showMainMenu() {
  int posDisp = 0;
  int exitMenu = 0;
  char key;
  
  lcd.clear();
  
  do {
    key = readKeypad();
    
    if (key == 'A') {
      lcd.clear();
      changePage(&posDisp);
    }
    
    if (posDisp == 0) {
      // Página 0: Opciones 1 y 2
      lcd.setCursor(0, 0);
      lcd.print(F("1.Temperatura"));
      lcd.setCursor(0, 1);
      lcd.print(F("2.Humedad"));
      lcd.setCursor(14, 1);
      lcd.print(F("A"));
      lcd.write(byte(CHAR_DOWN_ARROW));
      
      switch (key) {
        case '1': 
          showTemperatureMenu();
          lcd.clear();
          break;
        case '2': 
          showHumidityMenu();
          lcd.clear();
          break;
      }
    }
    else if (posDisp == 1) {
      // Página 1: Opciones 3 y 4
      lcd.setCursor(0, 0);
      lcd.print(F("3.Iniciar"));
      lcd.setCursor(0, 1);
      lcd.print(F("4.Volver"));
      lcd.setCursor(14, 1);
      lcd.print(F("A"));
      lcd.write(byte(CHAR_UP_ARROW));
      
      switch (key) {
        case '3': 
          startControlSystem();
          lcd.clear();
          break;
        case '4': 
          exitMenu = 1;
          break;
      }
    }
    
  } while (exitMenu != 1);
  
  showInitialScreen();
}

// ============================================
// SUBMENÚ TEMPERATURA
// ============================================

void showTemperatureMenu() {
  int posDisp = 0;
  int exitMenu = 0;
  char key;
  
  lcd.clear();
  
  do {
    key = readKeypad();
    
    if (key == 'A') {
      lcd.clear();
      changePage(&posDisp);
    }
    
    if (posDisp == 0) {
      lcd.setCursor(0, 0);
      lcd.print(F("1.Ajuste Temp."));
      lcd.setCursor(0, 1);
      lcd.print(F("2.Tem. Actual"));
      lcd.setCursor(14, 1);
      lcd.print(F("A"));
      lcd.write(byte(CHAR_DOWN_ARROW));
      
      switch (key) {
        case '1': 
          configureTemperature();
          lcd.clear();
          break;
        case '2': 
          displayCurrentTemperature();
          lcd.clear();
          break;
      }
    }
    else if (posDisp == 1) {
      lcd.setCursor(0, 0);
      lcd.print(F("3.Volver"));
      lcd.setCursor(14, 1);
      lcd.print(F("A"));
      lcd.write(byte(CHAR_UP_ARROW));
      
      if (key == '3') {
        exitMenu = 1;
      }
    }
    
  } while (exitMenu != 1);
}

// ============================================
// SUBMENÚ HUMEDAD
// ============================================

void showHumidityMenu() {
  int posDisp = 0;
  int exitMenu = 0;
  char key;
  
  lcd.clear();
  
  do {
    key = readKeypad();
    
    if (key == 'A') {
      lcd.clear();
      changePage(&posDisp);
    }
    
    if (posDisp == 0) {
      lcd.setCursor(0, 0);
      lcd.print(F("1.Ajuste Hum."));
      lcd.setCursor(0, 1);
      lcd.print(F("2.Hum. Actual"));
      lcd.setCursor(14, 1);
      lcd.print(F("A"));
      lcd.write(byte(CHAR_DOWN_ARROW));
      
      switch (key) {
        case '1': 
          configureHumidity();
          lcd.clear();
          break;
        case '2': 
          displayCurrentHumidity();
          lcd.clear();
          break;
      }
    }
    else if (posDisp == 1) {
      lcd.setCursor(0, 0);
      lcd.print(F("3.Volver"));
      lcd.setCursor(14, 1);
      lcd.print(F("A"));
      lcd.write(byte(CHAR_UP_ARROW));
      
      if (key == '3') {
        exitMenu = 1;
      }
    }
    
  } while (exitMenu != 1);
}

// ============================================
// CONFIGURAR TEMPERATURA
// ============================================

void configureTemperature() {
  int tempValue = 0;
  int digit = 0;
  int confirmed = 0;
  
  lcd.clear();
  lcd.setCursor(0, 1);
  lcd.print(F("D para confirmar"));
  lcd.setCursor(0, 0);
  lcd.print(F("Temp.= "));
  
  do {
    char key = readKeypad();
    
    lcd.cursor();
    
    if (key != 0) {
      switch (digit) {
        case 0:
          if (key >= '0' && key <= '9') {
            lcd.print(key);
            tempValue = ((int)key - 48) * 10;
            digit++;
          }
          break;
          
        case 1:
          if (key >= '0' && key <= '9') {
            lcd.print(key);
            tempValue = tempValue + ((int)key - 48);
            digit++;
          }
          break;
          
        case 2:
          if (key == 'D') {
            // Validar rango
            if (tempValue >= MIN_TEMP && tempValue <= MAX_TEMP) {
              targetTemperature = tempValue;
              confirmed = 1;
              
              Serial.print(F("Temperatura configurada: "));
              Serial.print(targetTemperature);
              Serial.println(F("°C"));
              
              lcd.noCursor();
              lcd.setCursor(0, 1);
              lcd.print(F("  Guardado!     "));
              delay(1000);
            } else {
              lcd.noCursor();
              lcd.clear();
              lcd.setCursor(0, 0);
              lcd.print(F("Rango: "));
              lcd.print(MIN_TEMP);
              lcd.print(F("-"));
              lcd.print(MAX_TEMP);
              lcd.print(F("C"));
              lcd.setCursor(0, 1);
              lcd.print(F("Intenta de nuevo"));
              delay(2000);
              
              // Reiniciar
              tempValue = 0;
              digit = 0;
              lcd.clear();
              lcd.setCursor(0, 0);
              lcd.print(F("Temp.= "));
            }
          }
          break;
      }
      
      lcd.noCursor();
    }
    
  } while (confirmed == 0);
  
  lcd.clear();
}

// ============================================
// CONFIGURAR HUMEDAD
// ============================================

void configureHumidity() {
  int humValue = 0;
  int digit = 0;
  int confirmed = 0;
  
  lcd.clear();
  lcd.setCursor(0, 1);
  lcd.print(F("D para confirmar"));
  lcd.setCursor(8, 0);
  lcd.print(F("%"));
  lcd.setCursor(0, 0);
  lcd.print(F("Hum.= "));
  
  do {
    char key = readKeypad();
    
    lcd.cursor();
    
    if (key != 0) {
      switch (digit) {
        case 0:
          if (key >= '0' && key <= '9') {
            lcd.print(key);
            humValue = ((int)key - 48) * 10;
            digit++;
          }
          break;
          
        case 1:
          if (key >= '0' && key <= '9') {
            lcd.print(key);
            humValue = humValue + ((int)key - 48);
            digit++;
          }
          break;
          
        case 2:
          if (key == 'D') {
            // Validar rango
            if (humValue >= MIN_HUM && humValue <= MAX_HUM) {
              targetHumidity = humValue;
              confirmed = 1;
              
              Serial.print(F("Humedad configurada: "));
              Serial.print(targetHumidity);
              Serial.println(F("%"));
              
              lcd.noCursor();
              lcd.setCursor(0, 1);
              lcd.print(F("  Guardado!     "));
              delay(1000);
            } else {
              lcd.noCursor();
              lcd.clear();
              lcd.setCursor(0, 0);
              lcd.print(F("Rango: "));
              lcd.print(MIN_HUM);
              lcd.print(F("-"));
              lcd.print(MAX_HUM);
              lcd.print(F("%"));
              lcd.setCursor(0, 1);
              lcd.print(F("Intenta de nuevo"));
              delay(2000);
              
              // Reiniciar
              humValue = 0;
              digit = 0;
              lcd.clear();
              lcd.setCursor(0, 1);
              lcd.print(F("D para confirmar"));
              lcd.setCursor(8, 0);
              lcd.print(F("%"));
              lcd.setCursor(0, 0);
              lcd.print(F("Hum.= "));
            }
          }
          break;
      }
      
      lcd.noCursor();
    }
    
  } while (confirmed == 0);
  
  lcd.clear();
}

// ============================================
// MOSTRAR TEMPERATURA ACTUAL
// ============================================

void displayCurrentTemperature() {
  bool exitDisplay = false;
  char key;
  
  lcd.clear();
  
  do {
    key = readKeypad();
    
    float tempReal = readTemperature();
    
    lcd.setCursor(0, 0);
    lcd.print(F("T.Real"));
    lcd.setCursor(7, 0);
    lcd.print(F("Obj."));
    
    lcd.setCursor(0, 1);
    if (isValidTemperature(tempReal)) {
      lcd.print((int)tempReal);
    } else {
      lcd.print(F("--"));
    }
    lcd.print(F("C"));
    
    lcd.setCursor(7, 1);
    lcd.print(targetTemperature);
    lcd.print(F("C"));
    
    lcd.setCursor(14, 0);
    lcd.print(F("D<"));
    
    if (key == 'D') {
      exitDisplay = true;
    }
    
    delay(500); // Actualizar cada medio segundo
    
  } while (!exitDisplay);
  
  lcd.clear();
}

// ============================================
// MOSTRAR HUMEDAD ACTUAL
// ============================================

void displayCurrentHumidity() {
  bool exitDisplay = false;
  char key;
  
  lcd.clear();
  
  do {
    key = readKeypad();
    
    float humReal = readHumidity();
    
    lcd.setCursor(0, 0);
    lcd.print(F("H.Real"));
    lcd.setCursor(7, 0);
    lcd.print(F("Obj."));
    
    lcd.setCursor(0, 1);
    lcd.print((int)humReal);
    lcd.print(F("%"));
    
    lcd.setCursor(7, 1);
    lcd.print(targetHumidity);
    lcd.print(F("%"));
    
    lcd.setCursor(14, 0);
    lcd.print(F("D<"));
    
    if (key == 'D') {
      exitDisplay = true;
    }
    
    delay(500); // Actualizar cada medio segundo
    
  } while (!exitDisplay);
  
  lcd.clear();
}

// ============================================
// INICIAR SISTEMA DE CONTROL
// ============================================

void startControlSystem() {
  lcd.clear();
  
  // Verificar que hay configuración
  if (targetTemperature == 0 && targetHumidity == 0) {
    lcd.setCursor(0, 0);
    lcd.print(F("Configure temp"));
    lcd.setCursor(0, 1);
    lcd.print(F("y humedad primero"));
    delay(2000);
    return;
  }
  
  Serial.println(F(""));
  Serial.println(F("╔════════════════════════════╗"));
  Serial.println(F("║  SISTEMA DE CONTROL ACTIVO ║"));
  Serial.println(F("╚════════════════════════════╝"));
  Serial.print(F("Temperatura objetivo: "));
  Serial.print(targetTemperature);
  Serial.println(F("°C"));
  Serial.print(F("Humedad objetivo: "));
  Serial.print(targetHumidity);
  Serial.println(F("%"));
  Serial.println(F("Presiona 'D' para detener"));
  Serial.println(F(""));
  
  bool running = true;
  int posDisp = 0;
  
  while (running) {
    char key = readKeypad();
    
    // Cambiar pantalla con 'A'
    if (key == 'A') {
      lcd.clear();
      changePage(&posDisp);
    }
    
    // Salir con 'D'
    if (key == 'D') {
      running = false;
      stopAllRelays();
      break;
    }
    
    // Actualizar control
    updateControl();
    
    // Mostrar información en LCD
    lcd.clear();
    
    if (posDisp == 0) {
      // Pantalla de temperatura
      lcd.setCursor(0, 0);
      lcd.print(F("T.Real"));
      lcd.setCursor(7, 0);
      lcd.print(F("Obj."));
      
      if (systemState.heatingActive) {
        lcd.setCursor(12, 0);
        lcd.write(byte(CHAR_THERMOMETER));
      }
      
      lcd.setCursor(0, 1);
      if (isValidTemperature(systemState.currentTemp)) {
        lcd.print((int)systemState.currentTemp);
      } else {
        lcd.print(F("--"));
      }
      lcd.print(F("C"));
      
      lcd.setCursor(7, 1);
      lcd.print(systemState.targetTemp);
      lcd.print(F("C"));
      
      lcd.setCursor(14, 1);
      lcd.print(F("A"));
      lcd.write(byte(CHAR_DOWN_ARROW));
      
      lcd.setCursor(14, 0);
      lcd.print(F("D<"));
    }
    else if (posDisp == 1) {
      // Pantalla de humedad
      lcd.setCursor(0, 0);
      lcd.print(F("H.Real"));
      lcd.setCursor(7, 0);
      lcd.print(F("Obj."));
      
      if (systemState.irrigationActive) {
        lcd.setCursor(12, 0);
        lcd.write(byte(CHAR_WATER_DROP));
      }
      
      lcd.setCursor(0, 1);
      lcd.print((int)systemState.currentHum);
      lcd.print(F("%"));
      
      lcd.setCursor(7, 1);
      lcd.print(systemState.targetHum);
      lcd.print(F("%"));
      
      lcd.setCursor(14, 1);
      lcd.print(F("A"));
      lcd.write(byte(CHAR_UP_ARROW));
      
      lcd.setCursor(14, 0);
      lcd.print(F("D<"));
    }
    
    // Enviar datos cada intervalo configurado
    if (millis() - previousMillis >= SEND_INTERVAL) {
      if (isValidTemperature(systemState.currentTemp) && 
          isValidHumidity(systemState.currentHum)) {
        
        Serial.println(F("Enviando datos al servidor..."));
        sendDataToServer(systemState.currentTemp, systemState.currentHum);
      }
      
      previousMillis = millis();
      
      // Mostrar estado en Serial cada 10 segundos
      //printSystemStatus();
    }
    
    // Verificar comunicación WiFi
    checkWiFiSerial();
    
    delay(100); // Pequeña pausa para no saturar
  }
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(F("Sistema"));
  lcd.setCursor(0, 1);
  lcd.print(F("Detenido"));
  delay(1500);
  
  Serial.println(F("Sistema detenido por el usuario"));
}

// ============================================
// UTILIDADES
// ============================================

void changePage(int* pos) {
  if (*pos == 0) {
    *pos = 1;
  } else if (*pos == 1) {
    *pos = 0;
  }
}

void clearAndWait() {
  lcd.clear();
  delay(100);
}