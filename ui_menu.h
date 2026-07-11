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
// MENÚS UI - ui_menu.h
// ============================================

#ifndef UI_MENU_H
#define UI_MENU_H

// Pantallas principales
void showInitialScreen();
void showMainMenu();

// Submenús
void showTemperatureMenu();
void showHumidityMenu();

// Configuración
void configureTemperature();
void configureHumidity();

// Lectura y display
void displayCurrentTemperature();
void displayCurrentHumidity();

// Control
void startControlSystem();

// Utilidades
void changePage(int* pos);
void clearAndWait();

#endif