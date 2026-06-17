#include <Wire.h>
#include <Keypad.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define Oled_RESET -1

Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, Oled_RESET);

int redPin = 3;
int greenPin = 4;
int bluePin = 5;

int wronginput = 0;
int timer = 10;

const int buzzerPin = 2;
const int noteA = 200;
const int noteB = 250;

int gekozenLengte = 0;
int potValue = 0;
int potValueRounded = 1;
unsigned long previousMillisPot = 0;
const long potCooldown = 100;

const byte RIJEN = 4;
const byte KOLOMMEN = 3;

char toetsen[RIJEN][KOLOMMEN] = {
  { '1', '2', '3' },
  { '4', '5', '6' },
  { '7', '8', '9' },
  { '*', '0', '#' }
};

byte rijPins[RIJEN] = { 13, 12, 11, 10 };
byte kolomPins[KOLOMMEN] = { 9, 7, 6 };

Keypad keypad = Keypad(makeKeymap(toetsen), rijPins, kolomPins, RIJEN, KOLOMMEN);

String wachtwoord = "1234";
String invoer = "";

void setup() {
  Serial.begin(9600);

  if (!display.begin(0x3C, true)) {
    Serial.println(F("SH1106 allocation failed"));
    for (;;)
      ;
  }

  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);

  homeScreen();
}

void loop() {
  leescode();
}

void leescode() {

  char toets = keypad.getKey();

  if (!toets) return;

  Serial.print(F("Toets: "));
  Serial.println(toets);

  if (toets == '#') {
    checkcode();
    return;
  }

  if (toets == '*') {
    invoer = "";
  } else {
    invoer += toets;
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(0, 10);
  display.print(F("Voer code in"));
  display.setCursor(0, 30);

  for (unsigned int i = 0; i < invoer.length(); i++) {
    display.print("*");
  }

  display.display();
}

void homeScreen() {
  setColor(0, 0, 0);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);

  display.setCursor(0, 10);
  display.print(F("Druk een toets"));

  display.display();
}

void toonStatus(String melding, String code) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);

  display.setCursor(0, 10);
  display.print(melding);

  display.setCursor(0, 30);

  for (unsigned int i = 0; i < code.length(); i++) {
    display.print("*");
  }

  display.display();
}

void checkcode() {

  if (invoer == wachtwoord) {

    wronginput = 0;

    display.clearDisplay();
    display.setCursor(0, 10);
    display.print(F("Code correct"));
    display.setCursor(0, 35);
    display.print(F("Kluis open"));
    display.display();

    tone(buzzerPin, 3520, 50);
    setColor(0, 255, 0);
    delay(1500);

    nieuwWachtwoordMenu();

  } else {

    wronginput++;

    display.clearDisplay();
    display.setCursor(0, 10);
    display.print(F("Foute code"));
    display.display();

    tone(buzzerPin, 1000, 50);
    setColor(255, 0, 0);

    delay(1000);

    if (wronginput >= 3) {

      display.clearDisplay();
      display.setCursor(0, 10);
      display.print(F("Geblokkeerd"));
      display.display();

      delay(10000);
      wronginput = 0;
    }
  }

  invoer = "";
  homeScreen();
}

void nieuwWachtwoordMenu() {

  display.clearDisplay();
  display.setCursor(0, 10);
  display.print(F("Nieuw wachtwoord?"));
  display.setCursor(0, 30);
  display.print(F("Nee(*) / Ja(#)"));
  display.display();

  char keuze = 0;

  while (keuze != '#' && keuze != '*') {
    keuze = keypad.getKey();
  }

  if (keuze == '*') {
    return;
  }

  kiesWachtwoordLengte();
}

void kiesWachtwoordLengte() {

  gekozenLengte = 0;

  while (gekozenLengte == 0) {

    Potentiometer();

    display.clearDisplay();
    display.setCursor(0, 10);
    display.print(F("Lengte wachtwoord"));

    display.setCursor(0, 30);
    display.print(potValueRounded);

    display.setCursor(0, 50);
    display.print(F("Druk S15/#"));

    display.display();

    char toets = keypad.getKey();

    if (toets == '#') {
      gekozenLengte = potValueRounded;
    }

    delay(50);
  }

  nieuwWachtwoordInvoeren();
}

void nieuwWachtwoordInvoeren() {

  invoer = "";

  display.clearDisplay();
  display.setCursor(0, 10);
  display.print(F("Nieuw wachtwoord"));
  display.display();

  while (true) {

    char toets = keypad.getKey();

    if (!toets) continue;

    if (toets == '*') {
      if (invoer.length() > 0) {
        invoer.remove(invoer.length() - 1);
      }
      display.clearDisplay();
      display.setCursor(0, 10);
      display.print(F("Nieuw wachtwoord"));
      display.setCursor(0, 30);
      for (int i = 0; i < invoer.length(); i++) {
        display.print("*");
      }
      display.display();
      continue;
    }

    if (toets == '#') {

      if (invoer.length() == gekozenLengte) {

        wachtwoord = invoer;

        display.clearDisplay();
        display.setCursor(0, 10);
        display.print(F("Opgeslagen"));

      } else {
        display.clearDisplay();
        display.setCursor(0, 10);
        display.print(F("Verkeerde lengte"));
      }
      display.display();
      delay(2000);
      break;
    }

    if (toets != '*') {

      invoer += toets;

      display.clearDisplay();
      display.setCursor(0, 10);
      display.print(F("Nieuw wachtwoord"));

      display.setCursor(0, 30);

      for (int i = 0; i < invoer.length(); i++) {
        display.print("*");
      }

      display.display();
    }
  }
}

void setColor(int red, int green, int blue) {
  analogWrite(redPin, red);
  analogWrite(greenPin, green);
  analogWrite(bluePin, blue);
}

void Potentiometer() {

  if (millis() - previousMillisPot < potCooldown) return;
  previousMillisPot = millis();

  potValue = analogRead(A3);

  if (potValue < 200) potValueRounded = 1;
  else if (potValue < 400) potValueRounded = 2;
  else if (potValue < 600) potValueRounded = 3;
  else if (potValue < 800) potValueRounded = 4;
  else potValueRounded = 5;
}