#pragma once

enum UI_TYPE { SET_TEMP, BUTTON, TIMER, CUR_TEMP, H_LINE, IMAGE, RELAY_STATE};

#include "Arduino.h"

#include <Adafruit_ST7789.h>
#include <Adafruit_GFX.h>
#include <Fonts/Org_01.h>
#include "icons.h"

extern const byte TFT_CS;
extern const byte TFT_DC;
extern const byte TFT_RST;
extern const byte TFT_BLK;

class UIElement {
    private:
        int w, h;
        bool active = false;
    public: 
        int x, y, size;
        UI_TYPE type;

        UIElement(int x, int y, int size, UI_TYPE type);
        void draw(String label = "");
        void drawRectangle(uint16_t color);
};

// Объявляем объекты, чтобы main.cpp их видел
extern UIElement elSetTemp;
extern UIElement elBtnStop;
extern UIElement elTimer;

extern UIElement elCurTemp;
// extern UIElement elHline;
extern UIElement elImage;
extern UIElement elRelayState;


void setupDisplay();