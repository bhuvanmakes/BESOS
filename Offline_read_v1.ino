#include <GxEPD2_BW.h>
#include <OneButton.h>
#include <Preferences.h>
#include <SPI.h>
#include "Book.h"
#include <Fonts/FreeSerif9pt7b.h> // Or FreeSans9pt7b.h 

// --- PINS ---
#define EPD_SCK   6
#define EPD_MOSI  7
#define EPD_MISO  -1 
#define EPD_CS    10
#define EPD_DC    2
#define EPD_RST   1
#define EPD_BUSY  5
#define BTN_PIN   9  

GxEPD2_BW<GxEPD2_420_GDEY042T81, GxEPD2_420_GDEY042T81::HEIGHT> display(
  GxEPD2_420_GDEY042T81(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY)
);

OneButton button(BTN_PIN, true);
Preferences prefs;

unsigned int currentPointer = 0; 
unsigned int prevPointers[100]; 
int historyIndex = 0;

void saveProgress() {
  prefs.begin("ereader", false);
  prefs.putUInt("lastPos", currentPointer);
  prefs.end();
}

void renderPage(bool fullRefresh) {
  if (fullRefresh) display.setFullWindow();
  else display.setPartialWindow(0, 0, display.width(), display.height());

  display.firstPage();
  do {
    display.fillScreen(GxEPD_WHITE);
    display.setTextColor(GxEPD_BLACK);
      
    // Header
    display.setFont(&FreeSerif9pt7b); display.setTextSize(1);
    int pageNo = (currentPointer / 800) + 1; 
    int total = (strlen(myBookContent) / 800) + 1;
    display.setCursor(0, 2);
    display.print("BESOS v1.2 | Page " + String(pageNo) + "/" + String(total));
    display.drawFastHLine(0, 12, display.width(), GxEPD_BLACK);

    // Text
    display.setTextSize(1); 
    int16_t x = 8, y = 30;
    int16_t tx, ty; uint16_t tw, th;
    display.getTextBounds("A", 0, 0, &tx, &ty, &tw, &th);
    int16_t lineHeight = th + 4; 
    
    unsigned int tempPointer = currentPointer;
    while (tempPointer < strlen(myBookContent) && y < display.height() - 20) {
      String word = "";
      unsigned int wordStart = tempPointer;
      while (tempPointer < strlen(myBookContent)) {
        char c = pgm_read_byte(&myBookContent[tempPointer]);
        tempPointer++;
        if (c == ' ' || c == '\n') break;
        word += c;
      }
      display.getTextBounds(word + " ", 0, 0, &tx, &ty, &tw, &th);
      if (x + tw > display.width() - 8) { x = 8; y += lineHeight; }
      if (y < display.height() - 20) {
        display.setCursor(x, y);
        display.print(word + " ");
        x += tw;
      } else {
        tempPointer = wordStart;
        break;
      }
    }
    if (!fullRefresh) currentPointer = tempPointer;
  } while (display.nextPage());
  display.powerOff();
}

void handleNext() {
  prevPointers[historyIndex++] = currentPointer;
  renderPage(false);
  saveProgress();
}

void handleBack() {
  if (historyIndex > 0) {
    currentPointer = prevPointers[--historyIndex];
    renderPage(false);
    saveProgress();
  }
}

void resetBook() {
  currentPointer = 0;
  historyIndex = 0;
  renderPage(true);
  saveProgress();
}

void setup() {
  pinMode(BTN_PIN, INPUT_PULLUP);
  
  // --- CRITICAL SPI FIX ---
  SPI.begin(EPD_SCK, EPD_MISO, EPD_MOSI, EPD_CS);
  display.epd2.selectSPI(SPI, SPISettings(4000000, MSBFIRST, SPI_MODE0));
  // ------------------------

  display.init(115200, true, 10, false);
  display.setRotation(4);

  prefs.begin("ereader", true);
  currentPointer = prefs.getUInt("lastPos", 0);
  prefs.end();

  button.attachClick(handleNext);
  button.attachDoubleClick(handleBack);
  button.setLongPressIntervalMs(10000);
  button.attachLongPressStart(resetBook);

  renderPage(true);
}

void loop() {
  button.tick();
}
