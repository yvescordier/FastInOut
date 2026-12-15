/**
 * @file FastInOut_Demo.ino
 * @brief Exemple d'utilisation de la bibliothèque `FastInOut` (v2.1) illustrant la lecture
 * rapide d'une entrée et la commande rapide (`set()`, `reset()`, `write()`) d'une sortie.
 *
 * @author Cordier Yves (http://altituduino.com)
 * @date 2020-2026
 */

#include <FastInOut.h>

FastInOut ledSortie(LED_BUILTIN, OUTPUT);
FastInOut boutonEntree(2, INPUT_PULLUP);

bool etatLed = false;

void setup()
{
  ledSortie.set();
  delay(250);
  ledSortie.reset();
  delay(250);
}

void loop()
{
  if (!boutonEntree.read())
  {
    etatLed = !etatLed;
    ledSortie.write(etatLed);
    delay(200);
  }
}
