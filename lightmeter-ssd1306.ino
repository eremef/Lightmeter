

/**************************************************************************
 This is an example for our Monochrome OLEDs based on SSD1306 drivers
 Pick one up today in the adafruit shop!
 ------> http://www.adafruit.com/category/63_98
 This example is for a 128x32 pixel display using I2C to communicate
 3 pins are required to interface (two I2C and one reset).
 Adafruit invests time and resources providing this open
 source code, please support Adafruit and open-source
 hardware by purchasing products from Adafruit!
 Written by Limor Fried/Ladyada for Adafruit Industries,
 with contributions from the open source community.
 BSD license, check license.txt for more information
 All text above, and the splash screen below must be
 included in any redistribution.
 **************************************************************************/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_TSL2591.h>

int switchButtonPin=D5;
int increaseValueButtonPin=D6;
int decreaseValueButtonPin=D7;
int switchButton;
int increaseValueButton;
int decreaseValueButton;

unsigned int aperturePosition = 3;
const float apertureValues[14] = {1.4, 1.8, 2, 2.8, 3.5, 4, 4.5, 5.6, 6.3, 8, 11, 16, 22, 32};
unsigned int isoPosition = 20;
const float isoValues[37] = {1, 1.2, 1.6, 2, 2.5, 3, 4, 5, 6, 8, 10, 12, 16, 20, 25, 32, 40, 50, 64, 80, 100, 125, 160, 200, 250, 320, 400, 500, 640, 800, 1000, 1250, 1600, 2000, 2500, 3200, 6400};
unsigned int modePosition = 1;
const char* mode[2] = {"I", "A"};

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 32 // OLED display height, in pixels

#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
Adafruit_TSL2591 tsl = Adafruit_TSL2591(2591);

void setup() {
  Serial.begin(9600);
  Wire.begin(D2, D1);
  if (tsl.begin()) 
  {
    Serial.println(F("Found a TSL2591 sensor"));
  } 
  else 
  {
    Serial.println(F("No sensor found ... check your wiring?"));
    while (1);
  }  
  tsl.setGain(TSL2591_GAIN_LOW); 
  tsl.setTiming(TSL2591_INTEGRATIONTIME_300MS);
  pinMode(switchButton, INPUT);
  pinMode(increaseValueButton, INPUT);
  pinMode(decreaseValueButton, INPUT);
  
  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }

  // Clear the buffer.
  display.clearDisplay();
  display.display();
}

void calculateTime(float p, float Ev){
  float t;
  t = p*p / (pow(2,Ev));
  display.print("t: ");
  if(t < 1) {
    unsigned int denominator = ceil(1.0f / t);
    display.print("1/");
    display.print(denominator);
  } else {
    display.print(ceil(t));
  }
}

void editISO(){
  if(digitalRead(increaseValueButtonPin) == HIGH){
    if(isoPosition < 36){
      isoPosition++;
    }
  }
  
  if(digitalRead(decreaseValueButtonPin) == HIGH){
    if(isoPosition > 0){
      isoPosition--;
    }
  }
}

void editAperture(){
  if(digitalRead(increaseValueButtonPin) == HIGH){
    if(aperturePosition < 13){
      aperturePosition++;
    }
  }
  
  if(digitalRead(decreaseValueButtonPin) == HIGH){
    if(aperturePosition > 0){
      aperturePosition--;
    }
  }
}

void changeSettings(){
  if(modePosition == 0){
    editISO();      
  } else {
    editAperture();
  }  
}

void loop() {
  display.clearDisplay();
  
  float lux = tsl.getLuminosity(TSL2591_VISIBLE);
  float p = apertureValues[aperturePosition];
  float Ev;
  if(isoPosition == 20){
    Ev = log2(lux*100/330);
  } else {
    Ev = log2(lux*100/330) + log2(isoValues[isoPosition]/100.00);
  }
  
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.print("L:");
  display.print(lux);
  display.print(" | ");
  display.print("E:");
  display.println(Ev);
  display.print("A:");
  display.print(p);
  display.print(" | ");
  display.print("I: ");
  display.println(isoValues[isoPosition]);
  
  if(digitalRead(switchButtonPin) == HIGH){
    delay(250);
    if(digitalRead(switchButtonPin) == HIGH){
      Serial.println("Switch button held");
      modePosition = modePosition == 1 ? 0 : 1;
      Serial.println(modePosition);
    } 
  }
  
  changeSettings();
  
  Serial.println(mode[modePosition]);
  calculateTime(p, Ev);
  display.print(" | ");
  display.print(mode[modePosition]);  
  display.display();
  delay(300);
}
