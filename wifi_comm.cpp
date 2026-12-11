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
// IMPLEMENTACIÓN COMUNICACIÓN WiFi
// Archivo: wifi_comm.cpp
// ============================================

#include "wifi_comm.h"
#include "config.h"

// Variables privadas del módulo
static bool wifiConnected = false;
static unsigned long lastConnectionCheck = 0;
static const unsigned long CONNECTION_CHECK_INTERVAL = 30000; // 30 segundos

// ============================================
// INICIALIZACIÓN WiFi
// ============================================

void setupWiFi() {
  Serial.println(F("=== Configurando ESP-01 ==="));
  
  // Reset del módulo
  Serial1.println("AT+RST");
  delay(2000);
  clearESP01Buffer();
  
  // Modo estación
  Serial1.println("AT+CWMODE=1");
  if (!waitForResponse("OK", 2000)) {
    Serial.println(F("Error: No se pudo configurar modo estación"));
    return;
  }
  
  // Conexión única (no múltiple)
  Serial1.println("AT+CIPMUX=0");
  waitForResponse("OK", 2000);
  
  // Conectar a WiFi: reemplaza estos valores por los de tu propia red
  // antes de compilar (SSID y contraseña de ejemplo, no reales)
  if (connectToWiFi("YOUR_WIFI_SSID", "YOUR_WIFI_PASSWORD")) {
    wifiConnected = true;
    Serial.println(F("✓ WiFi conectado exitosamente"));
    
    // Mostrar IP
    Serial1.println(F("AT+CIFSR"));
    delay(2000);
    while (Serial1.available()) {
      Serial.write(Serial1.read());
    }
  } else {
    wifiConnected = false;
    Serial.println(F("✗ Error conectando WiFi"));
  }
}

// ============================================
// CONEXIÓN WiFi
// ============================================

bool connectToWiFi(const char* ssid, const char* password) {
  Serial.print(F("Conectando a: "));
  Serial.println(ssid);
  
  // Construir comando AT
  String cmd = "AT+CWJAP=\"";
  cmd += ssid;
  cmd += "\",\"";
  cmd += password;
  cmd += "\"";
  
  Serial1.println(cmd);
  
  // Esperar conexión (puede tomar hasta 15 segundos)
  if (waitForResponse("OK", WIFI_TIMEOUT)) {
    return true;
  }
  
  // Si falla, verificar si ya estaba conectado
  Serial1.println(F("AT+CWJAP?"));
  if (waitForResponse(ssid, 3000)) {
    Serial.println(F("Ya estaba conectado"));
    return true;
  }
  
  return false;
}

// ============================================
// VERIFICACIÓN DE ESTADO
// ============================================

bool checkESP01Status() {
  // Verificación periódica para no saturar
  if (millis() - lastConnectionCheck < CONNECTION_CHECK_INTERVAL) {
    return wifiConnected;
  }
  
  lastConnectionCheck = millis();
  
  Serial.println(F("Verificando ESP-01..."));
  
  // Test AT básico
  Serial1.println(F("AT"));
  if (!waitForResponse("OK", 2000)) {
    Serial.println(F("✗ ESP-01 no responde"));
    wifiConnected = false;
    return false;
  }
  
  // Verificar conexión WiFi
  Serial1.println(F("AT+CWJAP?"));
  if (waitForResponse("+CWJAP:", 3000)) {
    wifiConnected = true;
    Serial.println(F("✓ WiFi conectado"));
    return true;
  } else {
    wifiConnected = false;
    Serial.println(F("✗ WiFi desconectado"));
    return false;
  }
}

// ============================================
// ENVÍO DE DATOS
// ============================================

bool sendDataToServer(float temperature, float humidity) {
  if (!wifiConnected) {
    Serial.println(F("Error: WiFi no conectado"));
    if (!checkESP01Status()) {
      return false;
    }
  }
  
// Construir mensaje con el mismo formato que el simulador
String msg = "temperatura=" + String(temperature, 2) +
             ";nt=101" +  // puedes sustituir 101 por una variable si la tienes
             ";humedad=" + String(humidity, 2) +
             ";nh=55";    // igual aquí, si tienes la variable nh

// Si quieres incluir usuario:
String usuario = "admin"; // o una variable dinámica
msg += ";usuario=" + usuario;

// Enviar como campo 'msg=' para coincidir con el formulario
String postData = "msg=" + msg;

  Serial.println(F("--- Enviando datos al servidor ---"));
  Serial.print(F("Temp: "));
  Serial.print(temperature);
  Serial.print(F("°C | Hum: "));
  Serial.print(humidity);
  Serial.println(F("%"));
  
  return sendHTTPPost(postData);
}

bool sendHTTPPost(const String& data) {
  // Construir petición HTTP POST completa
  String httpRequest = "POST /dashboard/api/ingesta.php HTTP/1.1\r\n";
  httpRequest += "Host: ";
  httpRequest += SERVER_IP;
  httpRequest += "\r\n";
  httpRequest += "Authorization: Bearer ";
  httpRequest += API_TOKEN;
  httpRequest += "\r\n";
  httpRequest += "Content-Type: application/x-www-form-urlencoded\r\n";
  httpRequest += "Content-Length: ";
  httpRequest += String(data.length());
  httpRequest += "\r\n";
  httpRequest += "Connection: close\r\n\r\n";
  httpRequest += data;
  
  // Iniciar conexión TCP
  Serial.print(F("Conectando a "));
  Serial.print(SERVER_IP);
  Serial.print(F(":"));
  Serial.println(SERVER_PORT);
  
  String cipstart = "AT+CIPSTART=\"TCP\",\"";
  cipstart += SERVER_IP;
  cipstart += "\",";
  cipstart += String(SERVER_PORT);
  
  Serial1.println(cipstart);
  
  if (!waitForResponse("OK", 5000)) {
    Serial.println(F("✗ Error: No se pudo conectar al servidor"));
    
    // Intentar cerrar conexión previa si existe
    Serial1.println(F("AT+CIPCLOSE"));
    delay(500);
    clearESP01Buffer();
    
    return false;
  }
  
  Serial.println(F("✓ Conexión TCP establecida"));
  
  // Enviar tamaño de datos
  Serial1.print(F("AT+CIPSEND="));
  Serial1.println(httpRequest.length());
  
  if (!waitForResponse(">", 3000)) {
    Serial.println(F("✗ Error: No se recibió prompt '>'"));
    Serial1.println(F("AT+CIPCLOSE"));
    return false;
  }
  
  // Enviar petición HTTP
  Serial1.print(httpRequest);
  Serial.println(F("✓ Petición HTTP enviada"));
  
  // Esperar confirmación de envío
  if (waitForResponse("SEND OK", 5000)) {
    Serial.println(F("✓ Datos enviados correctamente"));
    
    // Leer respuesta del servidor
    delay(2000);
    Serial.println(F("--- Respuesta del servidor ---"));
    while (Serial1.available()) {
      Serial.write(Serial1.read());
    }
    Serial.println(F("--- Fin respuesta ---"));
    
    // Cerrar conexión
    delay(500);
    Serial1.println(F("AT+CIPCLOSE"));
    waitForResponse("OK", 2000);
    
    return true;
  } else {
    Serial.println(F("✗ Error en envío de datos"));
    Serial1.println(F("AT+CIPCLOSE"));
    return false;
  }
}

bool sendHTTPGet(float temperature, float humidity) {
  // Alternativa simple con GET
  String getRequest = "GET /api/datos?temperatura=";
  getRequest += String(temperature, 2);
  getRequest += "&humedad=";
  getRequest += String(humidity, 2);
  getRequest += " HTTP/1.1\r\nHost: ";
  getRequest += SERVER_IP;
  getRequest += "\r\nConnection: close\r\n\r\n";
  
  String cipstart = "AT+CIPSTART=\"TCP\",\"";
  cipstart += SERVER_IP;
  cipstart += "\",";
  cipstart += String(SERVER_PORT);
  
  Serial1.println(cipstart);
  
  if (waitForResponse("OK", 5000)) {
    Serial1.print(F("AT+CIPSEND="));
    Serial1.println(getRequest.length());
    
    if (waitForResponse(">", 3000)) {
      Serial1.print(getRequest);
      
      if (waitForResponse("SEND OK", 5000)) {
        delay(1000);
        Serial1.println(F("AT+CIPCLOSE"));
        return true;
      }
    }
  }
  
  Serial1.println(F("AT+CIPCLOSE"));
  return false;
}

// ============================================
// UTILIDADES AT COMMANDS
// ============================================

bool waitForResponse(const String& expected, unsigned long timeout) {
  String response = "";
  unsigned long startTime = millis();
  
  while (millis() - startTime < timeout) {
    while (Serial1.available()) {
      char c = Serial1.read();
      response += c;
      
      // Debug: mostrar respuesta
      #ifdef DEBUG_ESP01
      Serial.write(c);
      #endif
      
      // Verificar si contiene la respuesta esperada
      if (response.indexOf(expected) != -1) {
        return true;
      }
      
      // Detectar errores
      if (response.indexOf("ERROR") != -1) {
        Serial.print(F("ESP-01 Error: "));
        Serial.println(response);
        return false;
      }
      
      if (response.indexOf("FAIL") != -1) {
        Serial.println(F("ESP-01 FAIL detectado"));
        return false;
      }
    }
    
    delay(10); // Pequeña pausa para no saturar
  }
  
  // Timeout
  Serial.print(F("Timeout esperando: "));
  Serial.println(expected);
  
  return false;
}

void clearESP01Buffer() {
  while (Serial1.available()) {
    Serial1.read();
  }
}

void checkWiFiSerial() {
  // Lee datos del ESP-01 y los muestra en Serial para debug
  if (Serial1.available()) {
    Serial.write(Serial1.read());
  }
}
