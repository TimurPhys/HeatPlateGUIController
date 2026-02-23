#include "display.h"

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);

void setupDisplay() {
  pinMode(TFT_BLK, OUTPUT);
  digitalWrite(TFT_BLK, HIGH); // Включаем подсветку
  tft.init(240, 280, SPI_MODE3);
  tft.setRotation(1);
  tft.fillScreen(ST77XX_BLACK);
}

UIElement elSetTemp(20, 110, 5, SET_TEMP);
UIElement elTimer(20, 190, 3, TIMER);
UIElement elBtnStop(165, 140, 3, BUTTON);


UIElement elCurTemp(20, 20, 8, CUR_TEMP);
UIElement elImage(135, 12, 1, IMAGE);
UIElement elRelayState(150, 165, 4, RELAY_STATE);

// Инициализация ко
UIElement::UIElement(int _x, int _y, int _size, UI_TYPE _type) 
  : x(_x), y(_y), size(_size), type(_type) {}

int textSizeScaleW[] = {6, 12, 18, 24, 30, 36, 42, 48, 54};
int textSizeScaleH[] = {8, 16, 24, 32, 40, 48, 56, 64, 72};

void UIElement::draw(String label) {
    if (type != IMAGE) {
        tft.setCursor(x, y);
        tft.setTextSize(size);
        tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
        tft.print(label);

        w = textSizeScaleW[size-1] * label.length();
        h = textSizeScaleH[size-1];
    }

    if (type == SET_TEMP) {
        tft.setTextSize(size-2);
        tft.print("C");
        w += textSizeScaleH[(size-2) -1];
    } 
    else if (type == CUR_TEMP) {
        tft.setTextSize(size-4);
        tft.print("C");
        w += textSizeScaleH[(size-4) - 1];
        tft.drawFastHLine(x-10, y+h+10, w+10, ST77XX_BLUE);
        tft.drawFastHLine(x-10, y+h+11, w+10, ST77XX_BLUE);
    }
}

void UIElement::drawRectangle(uint16_t color) {
    tft.drawRoundRect(x-8, y-8, w+16, h+16, 10, color);
}

void setupInterface() {

}

void updateSetTemperature() {

}