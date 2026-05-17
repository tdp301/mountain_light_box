/* tdp 
  mountain light box
*/

#include <Adafruit_NeoPixel.h>

const int buttonPin = 2;    // the number of the pushbutton pin
int buttonState;             // the current reading from the input pin
int lastButtonState = HIGH;   // the previous reading from the input pin

#define PIN 6   //neopixel pin

Adafruit_NeoPixel strip = Adafruit_NeoPixel(12, PIN, NEO_GRB + NEO_KHZ800);

int showType = 4; //patterin index


uint8_t redCol = 0;
int increment = 0;

int loopIndex = 0;
int cycle2 = 0;


int ledOnCountdown = 0;
int buttonChangeCounter = 0;


void setup() {
  pinMode(buttonPin, INPUT);
  pinMode(2, INPUT_PULLUP);
  //setup color strip
  strip.begin();
  strip.show(); // Initialize all pixels to 'off'
  delay(100);
  randomSeed(analogRead(0));

  showType = random(0,3);
  ledOnCountdown = 10000; 
}

//Main Loop
void loop() {
  delay(1); //main loop delay

  //---------------------------------------
  // Check for button press
  //---------------------------------------
  int currentButtonState = digitalRead(buttonPin);
  buttonChangeCounter = 0;
  
  if (currentButtonState == LOW)
  {
    while( digitalRead(buttonPin) == LOW )
    {
      buttonChangeCounter++;
      delay(1);
    }

    if (buttonChangeCounter > 100)
    {
      ledOnCountdown = 10000;  //start showing pattern0
      showType ++;
      if (showType >= 4)
      {
        showType = 0;
      }
    }
  }
  
  if (ledOnCountdown > 0)
  {
    if (showType == 0)  //Red pulsing
    {
      for (uint16_t i = 0; i < strip.numPixels(); i++) {
        strip.setPixelColor(i, redCol, 0, 0);

      }
      strip.show();
      delay(10);
      ledOnCountdown -= 11;

      if (increment)
        redCol++;
      else
        redCol--;
      if (redCol >= 255)
      {
        redCol = 254;
        increment = 0;
      }
      else if (redCol <= 1)
      {
        increment = 1;
      }

    }
    else if (showType == 1)
    {
      ///strip.setPixelColor(i, Wheel(((i * 256 / strip.numPixels()) + j) & 255));
      if (ledOnCountdown == 10000)
      {
        int color1 = random(0,255);
        int color2 = random(0,255);
        
        for (uint16_t i = 0; i < strip.numPixels() / 2; i++) {
          strip.setPixelColor(i, Wheel(color1));
        }
        for (uint16_t i = strip.numPixels() / 2; i < strip.numPixels(); i++) {
          strip.setPixelColor(i, Wheel(color2));
        }
  
        strip.show();
      }

      delay(30);
      ledOnCountdown -= 31;

    }
    else if (showType == 2) //purple / orange
    {

      //          R           G         B
      //loop 0    255         0         0
      //          0           0         0
      //          255       128         0
      //          0           0         0

      for (uint16_t i = 0; i < strip.numPixels(); i++) {

        strip.setPixelColor(i, 255 - redCol, redCol, 255);
      }
      strip.show();
      delay(5);

      if (increment)
        redCol++;
      else
        redCol--;
      if (redCol >= 255)
      {
        redCol = 254;
        increment = 0;
      }
      else if (redCol <= 1)
      {
        increment = 1;
        cycle2 = !cycle2;
      }
      ledOnCountdown -= 6;
    }
    else if (showType == 3)
    {
      ledOnCountdown -= 5120;
      rainbowCycle(4);
    }


    if (ledOnCountdown <= 0)
    {
      colorWipe(strip.Color(0, 0, 0), 50);
    }
  }
  else
  {
    ; //off

  }
}

// Fill the dots one after the other with a color
void colorWipe(uint32_t c, uint8_t wait) {
  for (uint16_t i = 0; i < strip.numPixels(); i++) {
    strip.setPixelColor(i, c);
    strip.show();
    delay(wait);
  }
}

// Slightly different, this makes the rainbow equally distributed throughout
void rainbowCycle(uint8_t wait) {
  uint16_t i, j;

  for (j = 0; j < 256 * 5; j++) { // 5 cycles of all colors on wheel
    for (i = 0; i < strip.numPixels(); i++) {
      strip.setPixelColor(i, Wheel(((i * 256 / strip.numPixels()) + j) & 255));
    }
    strip.show();
    delay(wait);
  }
}

// Input a value 0 to 255 to get a color value.
// The colours are a transition r - g - b - back to r.
uint32_t Wheel(byte WheelPos) {
  WheelPos = 255 - WheelPos;
  if (WheelPos < 85) {
    return strip.Color(255 - WheelPos * 3, 0, WheelPos * 3);
  } else if (WheelPos < 170) {
    WheelPos -= 85;
    return strip.Color(0, WheelPos * 3, 255 - WheelPos * 3);
  } else {
    WheelPos -= 170;
    return strip.Color(WheelPos * 3, 255 - WheelPos * 3, 0);
  }
}
