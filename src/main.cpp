#include <Arduino.h>

// Библиотеки дисплея
#include <Adafruit_ST7789.h>
#include "display.h"

// Библиотеки термопары
#include <SPI.h>
#include "thermo.h"

// Библиотека энкодера
#include <EncButton.h>

// Системные переменные
bool systemError = false;
int curTemp = 0;
int setTemp = 25;

// Пины для дисплея
extern const byte TFT_CS  =  10;
extern const byte TFT_DC  =  8;
extern const byte TFT_RST =  9;
extern const byte TFT_BLK =  7;

// Пины для термопары
extern const byte dataPin = 4;
extern const byte clockPin = 6;
extern const byte selectPin = 5;


EncButton enc(14, 15, 16);  // выводы энкодера на A0 и A1, кнопка на A2

UIElement* selectableItems[] = {&elSetTemp, &elBtnStop, &elTimer};
UIElement* items[] = {&elCurTemp, &elImage, &elRelayState};

void setup() {
  Serial.begin(115200);
  setupThermo();
  setupDisplay();

  elSetTemp.draw(String(setTemp));
  elBtnStop.draw("START");
  elTimer.draw("00:00:00");

  elSetTemp.drawRectangle(ST77XX_WHITE);
  elBtnStop.drawRectangle(ST77XX_WHITE);
  elTimer.drawRectangle(ST77XX_WHITE);

}

int oldTemp = 0;
int currentIdx = 0;
uint32_t lastUpdate = 0;

void loop() {
  enc.tick();

 if (millis() - lastUpdate >= 1000) {
    lastUpdate = millis();
    curTemp = updateTemperature(); // Вызываем чтение без аргументов (или как там у тебя в модуле)
    // Теперь обновляем экран только если датчик прислал что-то новое
    if (curTemp != oldTemp) {
      Serial.println("Обновление экрана...");

      elCurTemp.draw(String(curTemp));
      oldTemp = curTemp;
    }
  }

  if (enc.right()) {
        selectableItems[currentIdx]->drawRectangle(ST77XX_WHITE); // Стираем старую рамку
        currentIdx = (currentIdx + 1) % 3;
        selectableItems[currentIdx]->drawRectangle(ST77XX_BLUE); // Рисуем новую рамку
    }
    
    if (enc.left()) {
        selectableItems[currentIdx]->drawRectangle(ST77XX_WHITE);
        currentIdx = (currentIdx - 1 + 3) % 3;
        selectableItems[currentIdx]->drawRectangle(ST77XX_BLUE);
    }

  


}