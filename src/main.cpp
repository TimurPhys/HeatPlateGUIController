#include <Arduino.h>

// Библиотеки дисплея
#include <Adafruit_ST7789.h>
#include "display.h"

// Библиотеки термопары
#include <SPI.h>
#include "thermo.h"

// Библиотека энкодера
#include <EncButton.h>

// Библиотеки для ПИД
#include "heating.h"

#define MAX_TEMP 250

// Системные переменные
bool systemError = false;
int curTemp = 0;
int setTemp = 25;
int time[3] = {0, 0, 0};
int oldTemp = 0;
int currentIdx = 0;
bool is_chosen = false;
bool init_settings_done = false;
bool work_started = false;
byte time_index = 0;
uint32_t lastUpdate = 0;

// Пины для дисплея
const byte TFT_CS  =  10;
const byte TFT_DC  =  8;
const byte TFT_RST =  9;
const byte TFT_BLK =  7;

// Пины для термопары
const byte dataPin = 4;
const byte clockPin = 6;
const byte selectPin = 5;

// Пины для энкодера
const byte s1 = 14;
const byte s2 = 15;
const byte key = 16;

// Пины для реле
const byte relayPin = 17;

EncButton enc(s1, s2, key);  // выводы энкодера на A0 и A1, кнопка на A2

UIElement* selectableItems[] = {&elSetTemp, &elBtnStop, &elTimer};
UIElement* items[] = {&elCurTemp, &elImage, &elRelayState};

void setup() {
  Serial.begin(115200);
  setupThermo();
  setupDisplay();

  pinMode(relayPin, OUTPUT);

  elSetTemp.draw(setTemp);
  elBtnStop.draw("START");
  elImage.drawImage("cooling");

  elSetTemp.drawRectangle(ST77XX_BLUE);
  elBtnStop.drawRectangle(ST77XX_WHITE);
  
  elTimer.updateTime(time);
  elTimer.drawRectangle(ST77XX_WHITE);
}

void loop() {
  enc.tick();

 if (millis() - lastUpdate >= 1000) {
    lastUpdate = millis();
    curTemp = updateTemperature(); // Вызываем чтение без аргументов (или как там у тебя в модуле)
    // Теперь обновляем экран только если датчик прислал что-то новое
    if (curTemp != oldTemp) {
      elCurTemp.draw(curTemp);
      oldTemp = curTemp;
      if (!init_settings_done) {
        setTemp = curTemp + 5;
        init_settings_done = true;
      }
      if (setTemp < curTemp + 5) {
        setTemp = curTemp + 5;
      }
    }
  }
  if (init_settings_done) {
    selectableItems[currentIdx]->updateBlink();
    if (enc.hold() && currentIdx == 1) {
      elBtnStop.drawRectangle(ST77XX_BLACK);
      if (work_started == false) {
        work_started = true;
        elBtnStop.draw("STOP");
        elImage.drawImage("heating");
        elBtnStop.drawRectangle(ST77XX_RED);
      } else {
        work_started = false;
        elBtnStop.drawRectangle(ST77XX_BLACK);
        elBtnStop.draw("START");
        elImage.drawImage("cooling");
        elBtnStop.drawRectangle(ST77XX_BLUE);
      }
    }

    if (!work_started) {
      if (enc.click() && currentIdx != 1) {
        if (!is_chosen) { // Срабатывает, если ничего не выбрано
          is_chosen = !is_chosen;
          time_index = 0;
        } else {
          if (currentIdx == 2) {
            time_index++;
            if (time_index > 2) { // Если прошли часы, минуты и секунды
                is_chosen = false;
                selectableItems[currentIdx]->stopBlink();
            }
          }
          else {
            is_chosen = false;
            selectableItems[currentIdx]->stopBlink();
          }
        }
      }
    if (!is_chosen) {
      selectableItems[currentIdx]->stopBlink();
      if (enc.right()) {
          selectableItems[currentIdx]->drawRectangle(ST77XX_WHITE); // Стираем старую рамку
          currentIdx = (currentIdx + 1) % 3;
          selectableItems[currentIdx]->drawRectangle(ST77XX_BLUE); // Рисуем новую рамку
      }
      
      else if (enc.left()) {
          selectableItems[currentIdx]->drawRectangle(ST77XX_WHITE);
          currentIdx = (currentIdx - 1 + 3) % 3;
          selectableItems[currentIdx]->drawRectangle(ST77XX_BLUE);
      }
    }
    else {
        switch(currentIdx) {
          case 0: // Выбрано изменения температуры
            selectableItems[currentIdx]->startBlink();
            if (setTemp <= MAX_TEMP) {
                if (enc.right()) {
                  setTemp += 1;
                  elSetTemp.draw(setTemp);
                }
                if (enc.rightH()) {
                  setTemp += 5;
                  elSetTemp.draw(setTemp);
                } 
              }
            if (setTemp > MAX_TEMP) {
              setTemp = MAX_TEMP;
              elSetTemp.draw(setTemp);
            }
            if (setTemp >= curTemp) {
              if (enc.left()) {
                setTemp -= 1;
                elSetTemp.draw(setTemp);
              }
              if (enc.leftH()) {
                setTemp -= 5;
                elSetTemp.draw(setTemp);
              }
            }
            if (setTemp < curTemp + 5) {
              setTemp = curTemp + 5;
              elSetTemp.draw(setTemp);
            }
          break;
          case 1:
            
          break;
          case 2:
            selectableItems[currentIdx]->startBlink();
            if (enc.right() && time[time_index] < 59) {
              time[time_index]++;
              elTimer.updateTime(time);
            }
            else if (enc.left() && time[time_index] > 0) {
              time[time_index]--;
              elTimer.updateTime(time);
            }
          break;
        }
      }
    }
  }
}