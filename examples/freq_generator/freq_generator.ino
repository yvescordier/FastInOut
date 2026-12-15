/**
 * @file freq_generator.ino
 * @brief Générateur de signaux carrés et banc d'essai de performance d'entrées/sorties (E/S).
 * @author Cordier Yves (http://altituduino.com)
 */

#include <FastInOut.h>

#define _pin (4)
#define _nb (10000)

FastInOut Pin = FastInOut(_pin, OUTPUT);

uint32_t Time1;
uint32_t Time2;
uint32_t Time3;

float f1;
float f2;

void setup() {
  pinMode(_pin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  Time1 = micros();
  for (uint32_t i = 0; i < _nb; i++) {
    digitalWrite(_pin, HIGH);
    digitalWrite(_pin, LOW);
  }
  Time2 = micros();

  for (uint32_t i = 0; i < _nb; i++) {
    Pin.set();
    Pin.reset();
  }
  Time3 = micros();

  Serial.println(F("******************************************"));

  Serial.println(F("fonctions standard"));
  Serial.print(F("brut :"));
  Serial.print((float)(Time2 - Time1) / _nb);
  Serial.println("us");

  Serial.print(F("Frequence :"));
  Serial.print(f1 = 1E6 / (Time2 - Time1) * _nb * 1E-3);
  Serial.print(" kHz = ");
  Serial.print(f1 / 1E3);
  Serial.println("MHz");
  Serial.println();

  Serial.println(F("fonctions accelerées"));
  Serial.print(F("brut :"));
  Serial.print((float)(Time3 - Time2) / _nb);
  Serial.println("us");

  Serial.print(F("Frequence :"));
  Serial.print(f2 = 1E6 / (Time3 - Time2) * _nb * 1E-3);
  Serial.print(" kHz = ");
  Serial.print(f2 / 1E3);
  Serial.println("MHz");
  Serial.println();

  Serial.print(F("facteur acceleration :"));
  Serial.println(f2 / f1);
}
