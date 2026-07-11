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
// COMUNICACIÓN WiFi - wifi_comm.h
// ============================================

#ifndef WIFI_COMM_H
#define WIFI_COMM_H

#include <Arduino.h>

// Funciones de inicialización
void setupWiFi();
bool connectToWiFi(const char* ssid, const char* password);
bool checkESP01Status();

// Envío de datos
bool sendDataToServer(float temperature, float humidity);
bool sendHTTPPost(const String& data);
bool sendHTTPGet(float temperature, float humidity);

// Utilidades AT
bool waitForResponse(const String& expected, unsigned long timeout);
void clearESP01Buffer();
void checkWiFiSerial();

#endif