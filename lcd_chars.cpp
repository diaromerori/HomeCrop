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
// CARACTERES LCD - lcd_chars.cpp
// Carga de caracteres personalizados
// ============================================

#include "lcd_chars.h"
#include "hardware.h"

// ============================================
// CARGAR CARACTERES PERSONALIZADOS
// ============================================

void loadCustomChars() {
  lcd.createChar(CHAR_TREE_TOP_LEFT, treeTopLeft);
  lcd.createChar(CHAR_TREE_TOP_RIGHT, treeTopRight);
  lcd.createChar(CHAR_TREE_BOTTOM_LEFT, treeBottomLeft);
  lcd.createChar(CHAR_TREE_BOTTOM_RIGHT, treeBottomRight);
  lcd.createChar(CHAR_UP_ARROW, upArrow);
  lcd.createChar(CHAR_DOWN_ARROW, downArrow);
  lcd.createChar(CHAR_THERMOMETER, thermometer);
  lcd.createChar(CHAR_WATER_DROP, waterDrop);
  
  Serial.println(F("Caracteres personalizados cargados"));
}

// ============================================
// INICIALIZACIÓN LCD
// ============================================

void initLCD() {
  lcd.begin(16, 2);
  loadCustomChars();
  lcd.clear();
  Serial.println(F("LCD 16x2 inicializado"));
}