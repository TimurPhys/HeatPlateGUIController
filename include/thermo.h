#pragma once    // Защита от двойного подключения

#include <Arduino.h>
#include "MAX6675.h"

// Объявляем переменные как extern (они созданы в .cpp, но видны всем)
extern bool systemError;
extern const byte dataPin;
extern const byte clockPin;
extern const byte selectPin;

// Прототипы функций
void setupThermo();
float updateTemperature();