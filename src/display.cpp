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
UIElement elImage(184, 12, 1, IMAGE);
UIElement elRelayState(150, 165, 4, RELAY_STATE);

// Инициализация ко
UIElement::UIElement(int _x, int _y, int _size, UI_TYPE _type) 
  : x(_x), y(_y), size(_size), type(_type) {}

int textSizeScaleW[] = {6, 12, 18, 24, 30, 36, 42, 48, 54};
int textSizeScaleH[] = {8, 16, 24, 32, 40, 48, 56, 64, 72};

void UIElement::draw(const char* label) {
    if (w != 0 && h != 0) {
        drawRectangle(ST77XX_BLACK);
        tft.fillRect(x, y, w, h, ST77XX_BLACK);
    }
    if (type != IMAGE) {
        tft.setCursor(x, y);
        tft.setTextSize(size);
        tft.setTextColor(ST77XX_WHITE);
        tft.print(label);

        w = textSizeScaleW[size-1] * strlen(label);
        h = textSizeScaleH[size-1];
    }
    if (type == SET_TEMP) {
        tft.setTextSize(size-2);
        tft.print("C");
        w += textSizeScaleW[(size-2) -1];
    } 
    if (type == CUR_TEMP) {
        tft.setTextSize(size-4);
        tft.print("C");
        w += textSizeScaleW[(size-4) - 1];
        tft.drawFastHLine(x-10, y+h+10, w+10, activeColor);
        tft.drawFastHLine(x-10, y+h+11, w+10, activeColor);
    }
}

void UIElement::draw(int value) {
    char buf[6];
    itoa(value, buf, 10);
    draw(buf);
}

void UIElement::drawRectangle(uint16_t color) {
    tft.drawRoundRect(x-8, y-8, w+16, h+16, 10, color);
}

void UIElement::drawImage(const char* name) {
    if (strcmp(name, "heating") == 0) {
        tft.drawBitmap(x, y, heatingIcon, 80, 80, ST77XX_RED, ST77XX_BLACK);
    } 
    else if(strcmp(name, "cooling") == 0) {
        tft.drawBitmap(x, y, coolingIcon, 80, 80, ST77XX_BLUE, ST77XX_BLACK);
    }
}

void UIElement::updateBlink() {
    if (!isBlinking) return; // Если мигание выключено — выходим
    if (millis() - lastBlinkTime >= blinkInterval) {
        lastBlinkTime = millis();
        blinkState = !blinkState; // Инвертируем фазу

        if (blinkState) {
            drawRectangle(ST77XX_BLUE);
        } else {
            drawRectangle(ST77XX_BLACK);
        }
    }
}
void UIElement::startBlink() {
    isBlinking = true;
}
void UIElement::stopBlink() {
    drawRectangle(ST77XX_BLUE);
    isBlinking = false;
}

void UIElement::updateTime(int time[]) {
    if (type == TIMER) {
        sprintf(buffer, "%02d:%02d:%02d", time[0], time[1], time[2]);
        draw(buffer);
    }
}