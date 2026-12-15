/**
 * @file FastInOut.h
 * @brief Déclaration de la classe `FastInOut` pour l'accès rapide et portable aux entrées/sorties
 * numériques sur microcontrôleurs (AVR, SAMD, SAM/Due, NRF5, ESP32, ESP8266, STM32, RP2040, RA4M1).
 *
 * @author Cordier Yves (http://altituduino.com) - conception initiale 28/02/2020
 * @version 2.1
 * @date 2020-2026
 * @note Licence : GNU General Public License (GPL).
 *
 * @details
 * Encapsule l'accès aux entrées/sorties numériques dans un objet `FastInOut` afin d'éviter la
 * surcharge d'appel et les conversions de `digitalWrite()` / `digitalRead()` tout en conservant
 * un repli générique automatique lorsque la cible matérielle n'est pas reconnue.
 *
 * @warning
 * Maintenance : les macros internes `_board_find_` et `_board_<ARCH>_find_` garantissent qu'une
 * seule famille matérielle est sélectionnée par unité de compilation (`#if defined(...) && !defined(_board_find_)`).
 * Toute modification de l'ordre des blocs de détection doit être vérifiée sur les cibles concernées.
 *
 * ============================================================================
 * HISTORIQUE DES VERSIONS
 * ============================================================================
 * - v1.0 (28/02/2020) : Conception initiale par Cordier Yves, encapsulant l'accès rapide aux
 *   entrées/sorties numériques dans un objet `FastInOut`.
 * - v1.1 (04/07/2020) : Ajout de la méthode `changeMode()` pour reconfigurer dynamiquement
 *   le mode d'une broche et optimisation sur microcontrôleurs `__avr__`.
 * - v1.2 (07/07/2020) : Ajout de la prise en charge des processeurs NRF (NRF5), testé sur
 *   carte micro:bit.
 * - v1.3 (08/12/2020) : Ajout d'un destructeur à la classe `FastInOut`.
 * - v1.4 (09/01/2021 - 30/01/2021) : Ajout du support des processeurs SAMD (testé sur
 *   SAMD21 Mini le 19/01/2021 et sur Seeed Studio XIAO SAMD21 le 30/01/2021) et révision
 *   de la détection du processeur.
 * - v1.5 (11/12/2026) : Correction de la lecture SAMD (`attachedPort` au lieu d'`attachedPin`)
 *   et de l'inversion dans le repli par défaut, ajout des familles ESP32, ESP8266, STM32 et
 *   RP2040, structuration en `src/` avec métadonnées (`library.properties`, `keywords.txt`,
 *   `LICENSE`, `README.md`) et exemple.
 * - v1.6 (11/12/2026) : Ajout du support des registres GPIO rapides pour le microcontrôleur
 *   Renesas RA4M1 (`ARDUINO_ARCH_RENESAS`, cartes UNO R4 Minima / UNO R4 WiFi / Nano R4) et
 *   intégration des commentaires de gains mesurés et estimés.
 * - v2.0 (11/12/2026) : Harmonisation de la documentation Doxygen et des commentaires de
 *   maintenance sur l'ensemble de la bibliothèque, simplification de l'adressage RA4M1 sans
 *   `reinterpret_cast`, configuration rapide via `R_PFS` dans `changeMode()` et sécurisation
 *   des broches RP2040.
 * - v2.1 (14/12/2026) : Version courante v2.1 ; ajout d'un exemple de benchmark et nettoyage
 *   de l'API (`set()`, `reset()`, `write()`, `read()`, `changeMode()`).
 *
 * ============================================================================
 * PERFORMANCES MESURÉES AVEC L'EXEMPLE `freq_generator`
 * (CLASSÉES DU MOINS RAPIDE AU PLUS RAPIDE EN FASTINOUT)
 * ============================================================================
 * Les mesures ci-dessous ont été réalisées à l'aide de l'exemple fourni `freq_generator`.
 * Les colonnes `Fréq. Carré Std` et `Fréq. Carré FastInOut` indiquent la fréquence maximale
 * d'un signal carré pouvant être généré. Les colonnes `E/S Std` et `E/S Fast` correspondent
 * aux valeurs brutes divisées par 2 (deux sorties) soit le temps pour 1 sortie.
 *
 * | Carte / Indication       | Processeur exact                       | Horloge         | E/S Std | E/S Fast | Accél. | Fréq. Carré Std         | Fréq. Carré FastInOut    |
 * |--------------------------|----------------------------------------|-----------------|---------|----------|--------|-------------------------|--------------------------|
 * | Arduino standard         | ATmega328P / ATmega2560 (AVR 8 bits)   | 16 MHz          | 3,42 µs | 1,04 µs  | x 3,30 | 146,21 kHz (0,15 MHz)   | 481,79 kHz (0,48 MHz)    |
 * | Arduino M0 SAMD21        | Microchip ATSAMD21G18 (Cortex-M0+)     | 48 MHz          | 1,62 µs | 0,51 µs  | x 3,21 | 309,07 kHz (0,31 MHz)   | 990,69 kHz (0,99 MHz)    |
 * | Arduino Due              | Microchip ATSAM3X8E (Cortex-M3)        | 84 MHz          | 2,20 µs | 0,28 µs  | x 8,00 | 227,73 kHz (0,23 MHz)   | 1 821,49 kHz (1,82 MHz)  |
 * | NRF5 (micro:bit v1/v2)   | Nordic nRF51822 / nRF52833 (M0 / M4)   | 16 / 64 MHz     | 0,66 µs | 0,28 µs  | x 2,40 | 762,08 kHz (0,76 MHz)   | 1 830,50 kHz (1,83 MHz)  |
 * | ESP32                    | Espressif ESP32 (Xtensa LX6 Dual-Core) | 240 MHz         | 0,53 µs | 0,11 µs  | x 4,80 | 940,82 kHz (0,94 MHz)   | 4 512,64 kHz (4,51 MHz)  |
 * | Raspberry Pico           | Raspberry Pi RP2040 (Dual Cortex-M0+)  | 133 MHz (125)   | 0,41 µs | 0,11 µs  | x 3,71 | 1 222,05 kHz (1,22 MHz) | 4 533,09 kHz (4,53 MHz)  |
 *
 * ============================================================================
 * GAINS ESTIMÉS (CARTES / FAMILLES NON TESTÉES AVEC `freq_generator`)
 * ============================================================================
 * Les valeurs suivantes sont des estimations théoriques (non mesurées avec l'exemple
 * `freq_generator`) reposant sur l'accès direct aux registres matériels par rapport à
 * `digitalWrite`/`digitalRead` :
 * - Renesas RA4M1 (UNO R4 Minima / UNO R4 WiFi / Nano R4) : gain estimé d'un facteur ~5x à 15x
 *   selon la boucle et le contexte (à valider au cas par cas sur matériel).
 * - ESP8266 / STM32 : gain estimé notable (typiquement plusieurs fois plus rapide que les appels
 *   génériques) grâce aux registres dédiés (GPOS/GPOC, BSRR), à vérifier expérimentalement selon
 *   le cœur et la fréquence CPU.
 * - Repli générique (`#ifndef _board_find_`) : pas de gain d'accès registre (appel direct à
 *   `digitalWrite` / `digitalRead` / `pinMode`).
 */

#ifndef _FastInOut_h_
#define _FastInOut_h_

#include <Arduino.h>

/**
 * @class FastInOut
 * @brief Encapsule une broche numérique (entrée ou sortie tout ou rien) avec accès direct
 * aux registres matériels lorsque la famille cible est reconnue, et repli sécurisé sur
 * `digitalWrite` / `digitalRead` sinon.
 */
class FastInOut
{
public:
  /**
   * @brief Numéro de broche Arduino associé à l'instance.
   */
  uint8_t attachedPin = 0;

  /* --------------------------------------------------------------------------
   * Détection 1 : Microcontrôleurs AVR 8 bits (`__AVR__`)
   * -------------------------------------------------------------------------- */
#if defined(__AVR__)
  #if defined(FASTINOUT_DEBUG)
    #pragma message("FastInOut: AVR detected (Uno, Nano, Mega, Leonardo, etc.)")
  #endif
  uint8_t bitMasqReadWrite = 0;                /**< Masque binaire du registre de port AVR */
  volatile uint8_t *port_Out_Adress = nullptr; /**< Adresse du registre de sortie `PORTx` */
  volatile uint8_t *port_In_Adress = nullptr;  /**< Adresse du registre d'entrée `PINx` */
  volatile uint8_t *port_Ddr_Adress = nullptr; /**< Adresse du registre de direction `DDRx` */
  uint8_t stoReg = 0;                          /**< Registre de sauvegarde temporaire (réservé) */
  #define _board_find_
  #define _board_AVR_find_
#endif

  /* --------------------------------------------------------------------------
   * Détection 2 : Famille Microchip SAMD (`_SAMD_INCLUDED_`, ARM Cortex-M0+)
   * -------------------------------------------------------------------------- */
#if defined(_SAMD_INCLUDED_) && !defined(_board_find_)
  #if defined(FASTINOUT_DEBUG)
    #pragma message("FastInOut: SAMD detected (Arduino M0, Zero, MKR, XIAO SAMD21)")
  #endif
  EPortType attachedPort = PORTA; /**< Groupe de port SAMD (`PORTA`, `PORTB`, ...) */
  uint32_t attachedPinPort = 0;   /**< Numéro de broche dans le groupe de port SAMD */
  uint32_t bitMasqReadWrite = 0;   /**< Masque 32 bits `(1UL << attachedPinPort)` */
  #define _board_find_
  #define _board_SAMD_find_
#endif

  /* --------------------------------------------------------------------------
   * Détection 3 : Famille Atmel / Microchip SAM (`_SAM_INCLUDED_`, ARM Cortex-M3)
   * -------------------------------------------------------------------------- */
#if defined(_SAM_INCLUDED_) && !defined(_board_find_)
  #if defined(FASTINOUT_DEBUG)
    #pragma message("FastInOut: SAM / Cortex-M3 detected (Arduino Due)")
  #endif
  uint32_t bitMasqReadWrite = 0; /**< Masque de broche PIO sur SAM / Arduino Due */
  Pio *port_Adress = nullptr;    /**< Pointeur vers le contrôleur PIO (`PIOA`, `PIOB`, ...) */
  #define _board_find_
  #define _board_ARM_find_
#endif

  /* --------------------------------------------------------------------------
   * Détection 4 : Famille Nordic nRF5 (`NRF_H`, ARM Cortex-M0 / Cortex-M4F)
   * -------------------------------------------------------------------------- */
#if defined(NRF_H) && !defined(_board_find_)
  #if defined(FASTINOUT_DEBUG)
    #pragma message("FastInOut: NRF5 detected (BBC micro:bit v1/v2, Nano 33 BLE)")
  #endif
  uint32_t bitMasqReadWrite = 0; /**< Masque 32 bits issu de `g_ADigitalPinMap[pin]` */
  #define _board_find_
  #define _board_NRF_find_
#endif

  /* --------------------------------------------------------------------------
   * Détection 5 : Famille Espressif ESP32 (`ESP32`, Xtensa LX6 / RISC-V selon cœur)
   * -------------------------------------------------------------------------- */
#if defined(ESP32) && !defined(_board_find_)
  #if defined(FASTINOUT_DEBUG)
    #pragma message("FastInOut: ESP32 detected (ESP32 DevKit, Wemos/LOLIN D32, etc.)")
  #endif
  uint32_t bitMasqReadWrite = 0; /**< Masque sur 32 bits (`pin & 0x1F`) pour GPIO 0..31 ou 32..39 */
  bool isHighGpio = false;       /**< `true` si `pin >= 32` (registres `in1` / `out1_w1ts` / `out1_w1tc`) */
  #define _board_find_
  #define _board_ESP32_find_
#endif

  /* --------------------------------------------------------------------------
   * Détection 6 : Famille Espressif ESP8266 (`ESP8266`, Tensilica L106)
   * -------------------------------------------------------------------------- */
#if defined(ESP8266) && !defined(_board_find_)
  #if defined(FASTINOUT_DEBUG)
    #pragma message("FastInOut: ESP8266 detected (Wemos D1 Mini, NodeMCU ESP8266)")
  #endif
  uint32_t bitMasqReadWrite = 0; /**< Masque binaire sur le registre GPIO ESP8266 */
  #define _board_find_
  #define _board_ESP8266_find_
#endif

  /* --------------------------------------------------------------------------
   * Détection 7 : Famille STMicroelectronics STM32 (`ARDUINO_ARCH_STM32`)
   * -------------------------------------------------------------------------- */
#if defined(ARDUINO_ARCH_STM32) && !defined(_board_find_)
  #if defined(FASTINOUT_DEBUG)
    #pragma message("FastInOut: STM32 detected (Blue Pill, Black Pill, Nucleo, etc.)")
  #endif
  GPIO_TypeDef *port_Adress = nullptr; /**< Pointeur vers la structure du port GPIO STM32 */
  uint32_t bitMasqReadWrite = 0;       /**< Masque LL de la broche STM32 */
  #define _board_find_
  #define _board_STM32_find_
#endif

  /* --------------------------------------------------------------------------
   * Détection 8 : Famille Raspberry Pi RP2040 (`ARDUINO_ARCH_RP2040`, Dual Cortex-M0+)
   * -------------------------------------------------------------------------- */
#if defined(ARDUINO_ARCH_RP2040) && !defined(_board_find_)
  #if defined(FASTINOUT_DEBUG)
    #pragma message("FastInOut: RP2040 / Cortex-M0+ detected (Raspberry Pi Pico, Nano RP2040)")
  #endif
  uint32_t bitMasqReadWrite = 0; /**< Masque binaire sur les registres SIO du RP2040 (0 si repli requis) */
  #define _board_find_
  #define _board_RP2040_find_
#endif

  /* --------------------------------------------------------------------------
   * Détection 9 : Famille Renesas RA4M1 (`ARDUINO_ARCH_RENESAS`, ARM Cortex-M4)
   * -------------------------------------------------------------------------- */
#if defined(ARDUINO_ARCH_RENESAS) && !defined(_board_find_)
  #if defined(FASTINOUT_DEBUG)
    #pragma message("FastInOut: Renesas RA4M1 detected (UNO R4 Minima, UNO R4 WiFi, Nano R4)")
  #endif
  R_PORT0_Type *port_Adress = nullptr; /**< Pointeur vers le bloc de registres du port RA4M1 */
  uint16_t bitMasqReadWrite = 0;       /**< Masque 16 bits `(1U << pin_bit)` dans le port RA4M1 */
  uint8_t port_idx = 0xFF;             /**< Index du port (0..9) pour accès rapide à `R_PFS` */
  uint8_t pin_bit = 0xFF;              /**< Numéro de broche dans le port (0..15) pour `R_PFS` */
  #define _board_find_
  #define _board_RA4M1_find_
#endif

#ifndef _board_find_
  #if defined(FASTINOUT_DEBUG)
    #pragma message("FastInOut: generic fallback (digitalWrite/digitalRead)")
  #endif
#endif

public:
  /**
   * @brief Construit un objet `FastInOut` sur la broche `pin` avec le mode initial `mode`.
   * @details Résout une seule fois à la construction l'adresse de port et le masque matériel
   * correspondant à `pin`, puis applique `mode` via `changeMode()`.
   * @param[in] pin  Numéro de broche Arduino.
   * @param[in] mode Mode initial (`INPUT`, `INPUT_PULLUP`, `OUTPUT`, etc.).
   */
  FastInOut(uint8_t pin, uint8_t mode);

  /**
   * @brief Modifie dynamiquement le mode de la broche (`INPUT`, `INPUT_PULLUP`, `OUTPUT`).
   * @details Sur AVR, met à jour directement `DDRx` et `PORTx` sous section critique
   * (`cli()` / restauration de `SREG`). Sur RA4M1, configure directement le registre `PmnPFS`.
   * @param[in] mode Nouveau mode de fonctionnement.
   */
  void changeMode(uint8_t mode);

  /**
   * @brief Lit l'état logique courant de la broche.
   * @return `true` si la broche est à l'état haut (`!= 0` / `!= LOW`), `false` sinon.
   */
  bool read() const;

  /**
   * @brief Écrit l'état logique `state` sur la broche.
   * @details Délègue à `set()` si `state` est `true`, et à `reset()` si `state` est `false`.
   * @param[in] state `true` pour niveau haut, `false` pour niveau bas.
   */
  void write(bool state);

  /**
   * @brief Force la broche à l'état bas (`0` / `LOW`).
   */
  void reset();

  /**
   * @brief Force la broche à l'état haut (`1` / `HIGH`).
   */
  void set();

  /**
   * @brief Destructeur de la classe `FastInOut`.
   * @note Aucune ressource dynamique n'est allouée par `FastInOut` ; destruction triviale.
   */
  ~FastInOut();
};

#endif
