# FastInOut (v2.1.0)

Bibliothèque Arduino C++ permettant un **accès rapide et portable aux entrées/sorties numériques** par manipulation directe des registres matériels, tout en conservant la simplicité de la syntaxe orientée objet et un repli automatique sur `digitalWrite()` / `digitalRead()` si la carte n'est pas reconnue.

## Fonctionnalités

* **Résolution unique à l'initialisation** : les adresses de registres et masques binaires sont calculés une seule fois dans le constructeur `FastInOut(pin, mode)`.
* **Écriture atomique sans interruption parasite** : utilisation des registres dédiés (`POSR`/`PORR`, `BSRR`, `OUTSET`/`OUTCLR`, `W1TS`/`W1TC`, `GPOS`/`GPOC`, `SIO`) ou section critique sur AVR (`cli()` / `SREG`).
* **Reconfiguration dynamique (`changeMode()`)** : changement rapide entre `INPUT`, `INPUT_PULLUP` et `OUTPUT` (optimisé sur AVR et Renesas RA4M1 via `R_PFS`).

## Architectures supportées

| Famille / Architecture | Cartes exemples | Registres utilisés (`set` / `reset` / `read`) |
| :--- | :--- | :--- |
| **AVR** (`__AVR__`) | Arduino Uno, Nano, Mega, Leonardo | `PORTx` / `PINx` |
| **Renesas RA4M1** (`ARDUINO_ARCH_RENESAS`) | Arduino UNO R4 Minima, UNO R4 WiFi, Nano R4 | `POSR` / `PORR` / `PIDR` + `PmnPFS` (`changeMode`) |
| **SAMD** (`_SAMD_INCLUDED_`) | Arduino Zero, MKR, Seeed XIAO SAMD21 | `OUTSET` / `OUTCLR` / `IN` |
| **SAM / ARM** (`_SAM_INCLUDED_`) | Arduino Due | `PIO_SODR` / `PIO_CODR` / `PIO_PDSR` |
| **NRF5** (`NRF_H`) | BBC micro:bit, nRF52 | `OUTSET` / `OUTCLR` / `IN` |
| **ESP32** (`ESP32`) | ESP32, ESP32-S2/S3/C3 | `out_w1ts` / `out_w1tc` / `in` (et `*1` pour GPIO >= 32) |
| **ESP8266** (`ESP8266`) | NodeMCU, Wemos D1 Mini | `GPOS` / `GPOC` / `GPI` |
| **STM32** (`ARDUINO_ARCH_STM32`) | Nucleo, BluePill | `BSRR` / `IDR` |
| **RP2040** (`ARDUINO_ARCH_RP2040`) | Raspberry Pi Pico, Pico W | `gpio_set` / `gpio_clr` / `gpio_in` |
| **Générique** (repli automatique) | Toute autre carte Arduino | `digitalWrite()` / `digitalRead()` / `pinMode()` |

## Exemples inclus

1. **`FastInOut_Demo`** : Lecture d'un bouton (`INPUT_PULLUP`) et commande rapide d'une LED (`set()` / `reset()` / `write()`).
2. **`FastInOut_Benchmark`** : Mesure comparative sur le moniteur série (`115200 bauds`) entre `FastInOut` (`set`/`reset`, `read`, `changeMode`) et les fonctions standard `digitalWrite`/`digitalRead`/`pinMode`.
3. **`freq_generator`** : Générateur de signaux carrés comparant la fréquence maximale atteinte entre `digitalWrite` et `FastInOut`.

## Référence de l'API

* `FastInOut(uint8_t pin, uint8_t mode)` : Initialise la broche (`INPUT`, `INPUT_PULLUP`, `OUTPUT`).
* `void set()` : Force la sortie à l'état haut (`HIGH`).
* `void reset()` : Force la sortie à l'état bas (`LOW`).
* `void write(bool state)` : Écrit `HIGH` si `true`, `LOW` si `false`.
* `bool read() const` : Retourne `true` si l'entrée est à l'état haut, `false` sinon.
* `void changeMode(uint8_t mode)` : Modifie dynamiquement la direction/configuration de la broche.

## Auteur et ressources

* **Auteur** : Cordier Yves (2020–2026)
* **Site web** : [http://altituduino.com](http://altituduino.com)
* **Dépôt Git** : `https://github.com/yvescordier/FastInOut.git`
* **Licence** : GNU General Public License (GPL v3)
