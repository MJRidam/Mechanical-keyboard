#include <HID-Project.h>

const int keys[9] = {
  2, 3, 4,
  5, 6, 7,
  8, 9, 10
};

bool lastReading[9] = {0};
bool stableState[9] = {0};
unsigned long lastChange[9] = {0};

const unsigned long debounceDelay = 25;

void setup() {

  for (int i = 0; i < 9; i++) {
    pinMode(keys[i], INPUT_PULLUP);
  }

  Keyboard.begin();
  Consumer.begin();
}

void loop() {

  for (int i = 0; i < 9; i++) {

    bool reading = (digitalRead(keys[i]) == LOW);

    if (reading != lastReading[i]) {
      lastChange[i] = millis();
      lastReading[i] = reading;
    }

    if (millis() - lastChange[i] > debounceDelay) {

      if (reading != stableState[i]) {

        stableState[i] = reading;

        if (stableState[i]) {
          executeKey(i);
        }
      }
    }
  }
}

void executeKey(int key) {

  switch (key) {

    case 0: // Ctrl + C
      Keyboard.press(KEY_LEFT_CTRL);
      Keyboard.press('c');
      Keyboard.releaseAll();
      break;

    case 1: // Ctrl + V
      Keyboard.press(KEY_LEFT_CTRL);
      Keyboard.press('v');
      Keyboard.releaseAll();
      break;

    case 2: // Ctrl + Z
      Keyboard.press(KEY_LEFT_CTRL);
      Keyboard.press('z');
      Keyboard.releaseAll();
      break;

    case 3: // Alt + Tab
      Keyboard.press(KEY_LEFT_ALT);
      Keyboard.press(KEY_TAB);
      Keyboard.releaseAll();
      break;

    case 4: // Enter
      Keyboard.write(KEY_ENTER);
      break;

    case 5: // Space
      Keyboard.write(' ');
      break;

    case 6: // Volume Up
      Consumer.write(MEDIA_VOLUME_UP);
      break;

    case 7: // Volume Down
      Consumer.write(MEDIA_VOLUME_DOWN);
      break;

    case 8: // Backspace
      Keyboard.write(KEY_BACKSPACE);
      break;
  }
}