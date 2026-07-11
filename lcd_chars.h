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
// CARACTERES LCD - lcd_chars.h
// ============================================

#ifndef LCD_CHARS_H
#define LCD_CHARS_H

#include <Arduino.h>

// Índices de caracteres personalizados
#define CHAR_TREE_TOP_LEFT 0
#define CHAR_TREE_TOP_RIGHT 1
#define CHAR_TREE_BOTTOM_LEFT 2
#define CHAR_TREE_BOTTOM_RIGHT 3
#define CHAR_UP_ARROW 4
#define CHAR_DOWN_ARROW 5
#define CHAR_THERMOMETER 6
#define CHAR_WATER_DROP 7

// Definición de caracteres
const byte treeTopLeft[8] = {
  B00000, B11000, B11001, B00101, 
  B00011, B11001, B11001, B00101
};

const byte treeTopRight[8] = {
  B00110, B00110, B11000, B10000, 
  B10011, B10011, B10100, B11000
};

const byte treeBottomLeft[8] = {
  B11011, B11001, B00101, B00011, 
  B00001, B00111, B01111, B11111
};

const byte treeBottomRight[8] = {
  B10000, B10110, B10110, B11000, 
  B10000, B11100, B11110, B11111
};

const byte upArrow[8] = {
  B00100, B01110, B11111, B01110, 
  B01110, B01110, B01110, B00000
};

const byte downArrow[8] = {
  B01110, B01110, B01110, B01110, 
  B11111, B01110, B00100, B00000
};

const byte thermometer[8] = {
  B00110, B00100, B00110, B00100, 
  B01010, B11111, B11111, B01110
};

const byte waterDrop[8] = {
  B11100, B01000, B11111, B00000, 
  B01000, B11100, B11100, B01000
};

// Función para cargar caracteres
void loadCustomChars();

// Inicializar LCD completo (begin + caracteres)
void initLCD();  // 

#endif