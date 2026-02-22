#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

#include <Fonts/Org_01.h>

#include <SPI.h>
#include "thermo.h"
#include "icons.h"

bool systemError = false;
int curTemp = 0;

// Пины для дисплея
const byte TFT_CS  =   10;
const byte TFT_DC  =  8;
const byte TFT_RST =  9;
const byte TFT_BLK =  7;

// Пины для термопары
extern const byte dataPin = 4;
extern const byte clockPin = 6;
extern const byte selectPin = 5;


Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);


void setup() {
  Serial.begin(115200);
  setupThermo();
  pinMode(TFT_BLK, OUTPUT);
  digitalWrite(TFT_BLK, HIGH); // Включаем подсветку
  tft.init(240, 280, SPI_MODE3);
  tft.setRotation(1);
  tft.fillScreen(ST77XX_BLACK);

  tft.drawRoundRect(0, 0, 280, 240, 50, ST77XX_WHITE);
  
  // Значения температуры
  tft.setCursor(30, 25);
  tft.setTextSize(7);
  tft.print("65");

  // Значок Цельсия
  tft.setCursor(117, 39); 
  tft.setTextSize(5);
  tft.print("C");

  // Горизонтальная разделительная линия
  tft.drawLine(20, (25 + 56 + 5), 150, (25 + 56 + 5) , ST77XX_WHITE);


  // Значение заданной температуры
  tft.setCursor(30, 100);
  tft.setTextSize(5);
  tft.print("75");

  // Значок Цельсия
  tft.setCursor(92, 91 + 23); 
  tft.setTextSize(3);
  tft.print("C");

  // Значок включенного реле
  tft.setFont(&Org_01);
  tft.setCursor(tft.width() - 97, 135);
  tft.setTextSize(6);
  tft.setTextColor(ST77XX_GREEN);
  tft.print("ON");

  // Кнопка стоп/старт
  tft.setFont(&Org_01);
  tft.setCursor(22, tft.height() - 40);
  tft.setTextSize(4);
  tft.setTextColor(ST77XX_RED);
  tft.print("STOP");

  // Таймер
  tft.setFont();
  tft.setCursor(135, tft.height() - 65);
  tft.setTextSize(4);
  tft.setTextColor(ST77XX_WHITE);
  tft.print("00:00");

  tft.drawBitmap(tft.width() - 80 - 25, 20, heatingIcon, 80, 80, ST77XX_RED);
  // tft.drawBitmap(100, 110, coolingIcon, 80, 80, ST77XX_BLUE);

}

int oldTemp = 0;
uint32_t lastUpdate = 0;

void loop() {
//  if (millis() - lastUpdate >= 1000) {
//     lastUpdate = millis();
//     curTemp = updateTemperature(); // Вызываем чтение без аргументов (или как там у тебя в модуле)
//     // Теперь обновляем экран только если датчик прислал что-то новое
//     if (curTemp != oldTemp) {
//       Serial.println("Обновление экрана...");
//       tft.setCursor(10, 50);
//       tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
//       tft.setTextSize(4);
//       tft.print(curTemp);
//       tft.print(" C   ");
      
//       oldTemp = curTemp;
//     }
//   }
  

}