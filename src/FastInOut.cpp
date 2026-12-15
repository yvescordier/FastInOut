/**
 * @file FastInOut.cpp
 * @brief Implémentation de la classe `FastInOut` pour l'accès rapide aux entrées/sorties
 * numériques selon l'architecture matérielle détectée.
 *
 * @author Cordier Yves (http://altituduino.com) - conception initiale 28/02/2020
 * @version 2.1
 * @date 2020-2026
 * @note Licence : GNU General Public License (GPL).
 *
 * @details
 * Maintenance : chaque opération (`read()`, `set()`, `reset()`, `changeMode()`) comporte
 * une branche dédiée par famille de microcontrôleur et un repli sur les fonctions Arduino standard
 * (`digitalRead()`, `digitalWrite()`, `pinMode()`) lorsque le pointeur de port n'est pas
 * initialisé ou lorsque la cible est générique.
 */

#include "FastInOut.h"

#if defined(_board_ESP32_find_)
  #include "soc/gpio_struct.h" /**< Définitions matérielles de la structure `GPIO` (in/in1/out_w1ts/out_w1tc) */
#endif

/**
 * @brief Initialise l'objet `FastInOut`, précalcule les masques/registres matériels et applique `mode`.
 * @param[in] pin  Numéro de broche Arduino.
 * @param[in] mode Mode initial de la broche (`INPUT`, `INPUT_PULLUP`, `OUTPUT`, etc.).
 */
FastInOut::FastInOut(uint8_t pin, uint8_t mode)
  : attachedPin(pin)
{
#if defined(_board_AVR_find_)
  bitMasqReadWrite = digitalPinToBitMask(pin);
  unsigned int p = digitalPinToPort(pin);
  port_In_Adress = portInputRegister(p);
  port_Out_Adress = portOutputRegister(p);
  port_Ddr_Adress = portModeRegister(p);
#elif defined(_board_SAMD_find_)
  attachedPort = g_APinDescription[pin].ulPort;
  attachedPinPort = g_APinDescription[pin].ulPin;
  bitMasqReadWrite = (1UL << attachedPinPort);
#elif defined(_board_ARM_find_)
  bitMasqReadWrite = g_APinDescription[pin].ulPin;
  port_Adress = g_APinDescription[pin].pPort;
#elif defined(_board_NRF_find_)
  bitMasqReadWrite = (1UL << g_ADigitalPinMap[pin]);
#elif defined(_board_ESP32_find_)
  isHighGpio = (pin >= 32);
  bitMasqReadWrite = (1UL << (pin & 0x1F));
#elif defined(_board_ESP8266_find_)
  bitMasqReadWrite = (1UL << pin);
#elif defined(_board_STM32_find_)
  PinName pn = digitalPinToPinName(pin);
  port_Adress = get_GPIO_Port(STM_PORT(pn));
  bitMasqReadWrite = STM_LL_GPIO_PIN(pn);
#elif defined(_board_RP2040_find_)
  if (pin < 30)
  {
    bitMasqReadWrite = (1UL << pin);
  }
#elif defined(_board_RA4M1_find_)
  static constexpr R_PORT0_Type* const RA4M1_PORTS[] = {
    R_PORT0, R_PORT1, R_PORT2, R_PORT3, R_PORT4,
    R_PORT5, R_PORT6, R_PORT7, R_PORT8, R_PORT9
  };

  if (pin < PINS_COUNT)
  {
    bsp_io_port_pin_t raw_pin = g_pin_cfg[pin].pin;
    uint8_t p_idx = raw_pin >> 8;
    uint8_t p_bit = raw_pin & 0xFF;

    if (p_idx < 10 && p_bit < 16)
    {
      port_idx = p_idx;
      pin_bit = p_bit;
      port_Adress = RA4M1_PORTS[port_idx];
      bitMasqReadWrite = (1U << pin_bit);
    }
  }
#endif

  changeMode(mode);
}

/**
 * @brief Change le mode de la broche (`INPUT`, `INPUT_PULLUP`, `OUTPUT` ou autre mode supporté).
 */
void FastInOut::changeMode(uint8_t mode)
{
#if defined(_board_AVR_find_)
  if (bitMasqReadWrite != 0 && port_Ddr_Adress != nullptr && port_Out_Adress != nullptr)
  {
    uint8_t oldSREG = SREG;
    cli();
    if (mode == INPUT_PULLUP)
    {
      *port_Ddr_Adress &= ~bitMasqReadWrite;
      *port_Out_Adress |= bitMasqReadWrite;
      SREG = oldSREG;
      return;
    }
    if (mode == INPUT)
    {
      *port_Ddr_Adress &= ~bitMasqReadWrite;
      *port_Out_Adress &= ~bitMasqReadWrite;
      SREG = oldSREG;
      return;
    }
    if (mode == OUTPUT)
    {
      *port_Ddr_Adress |= bitMasqReadWrite;
      SREG = oldSREG;
      return;
    }
    SREG = oldSREG;
  }
#elif defined(_board_RA4M1_find_)
  if (port_Adress != nullptr)
  {
    R_PMISC->PWPR = 0;
    R_PMISC->PWPR = 0x40;

    if (mode == OUTPUT)
    {
      R_PFS->PORT[port_idx].PIN[pin_bit].PmnPFS = (1U << 2);
      R_PMISC->PWPR = 0x80;
      return;
    }
    if (mode == INPUT)
    {
      R_PFS->PORT[port_idx].PIN[pin_bit].PmnPFS = 0;
      R_PMISC->PWPR = 0x80;
      return;
    }
    if (mode == INPUT_PULLUP)
    {
      R_PFS->PORT[port_idx].PIN[pin_bit].PmnPFS = (1U << 4);
      R_PMISC->PWPR = 0x80;
      return;
    }

    R_PMISC->PWPR = 0x80;
  }
#endif

  pinMode(attachedPin, mode);
}

/**
 * @brief Lit l'état logique courant de la broche via le registre d'entrée matériel.
 * @return `true` si la broche est à l'état haut, `false` si elle est à l'état bas.
 */
bool FastInOut::read() const
{
#if defined(_board_AVR_find_)
  return ((*port_In_Adress & bitMasqReadWrite) != 0);
#elif defined(_board_SAMD_find_)
  return ((PORT->Group[attachedPort].IN.reg & bitMasqReadWrite) != 0);
#elif defined(_board_ARM_find_)
  return (((port_Adress->PIO_PDSR) & bitMasqReadWrite) != 0);
#elif defined(_board_NRF_find_)
  return ((NRF_GPIO->IN & bitMasqReadWrite) != 0);
#elif defined(_board_ESP32_find_)
  if (isHighGpio)
  {
    return ((GPIO.in1.val & bitMasqReadWrite) != 0);
  }
  return ((GPIO.in & bitMasqReadWrite) != 0);
#elif defined(_board_ESP8266_find_)
  return ((GPI & bitMasqReadWrite) != 0);
#elif defined(_board_STM32_find_)
  return (((port_Adress->IDR) & bitMasqReadWrite) != 0);
#elif defined(_board_RP2040_find_)
  if (bitMasqReadWrite != 0)
  {
    return ((sio_hw->gpio_in & bitMasqReadWrite) != 0);
  }
  return (digitalRead(attachedPin) != LOW);
#elif defined(_board_RA4M1_find_)
  if (port_Adress != nullptr)
  {
    return ((port_Adress->PIDR & bitMasqReadWrite) != 0);
  }
  return (digitalRead(attachedPin) != LOW);
#else
  return (digitalRead(attachedPin) != LOW);
#endif
}

/**
 * @brief Écrit l'état logique `state` sur la broche.
 * @param[in] state `true` pour forcer à l'état haut (`set()`), `false` pour forcer à l'état bas (`reset()`).
 */
void FastInOut::write(bool state)
{
  if (state)
  {
    set();
  }
  else
  {
    reset();
  }
}

/**
 * @brief Force la sortie de la broche à l'état bas (`LOW` / `0`).
 */
void FastInOut::reset()
{
#if defined(_board_AVR_find_)
  uint8_t oldSREG = SREG;
  cli();
  *port_Out_Adress &= ~bitMasqReadWrite;
  SREG = oldSREG;
#elif defined(_board_SAMD_find_)
  PORT->Group[attachedPort].OUTCLR.reg = bitMasqReadWrite;
#elif defined(_board_ARM_find_)
  port_Adress->PIO_CODR = bitMasqReadWrite;
#elif defined(_board_NRF_find_)
  NRF_GPIO->OUTCLR = bitMasqReadWrite;
#elif defined(_board_ESP32_find_)
  if (isHighGpio)
  {
    GPIO.out1_w1tc.val = bitMasqReadWrite;
  }
  else
  {
    GPIO.out_w1tc = bitMasqReadWrite;
  }
#elif defined(_board_ESP8266_find_)
  GPOC = bitMasqReadWrite;
#elif defined(_board_STM32_find_)
  port_Adress->BSRR = (bitMasqReadWrite << 16);
#elif defined(_board_RP2040_find_)
  if (bitMasqReadWrite != 0)
  {
    sio_hw->gpio_clr = bitMasqReadWrite;
  }
  else
  {
    digitalWrite(attachedPin, LOW);
  }
#elif defined(_board_RA4M1_find_)
  if (port_Adress != nullptr)
  {
    port_Adress->PORR = bitMasqReadWrite;
  }
  else
  {
    digitalWrite(attachedPin, LOW);
  }
#else
  digitalWrite(attachedPin, LOW);
#endif
}

/**
 * @brief Force la sortie de la broche à l'état haut (`HIGH` / `1`).
 */
void FastInOut::set()
{
#if defined(_board_AVR_find_)
  uint8_t oldSREG = SREG;
  cli();
  *port_Out_Adress |= bitMasqReadWrite;
  SREG = oldSREG;
#elif defined(_board_SAMD_find_)
  PORT->Group[attachedPort].OUTSET.reg = bitMasqReadWrite;
#elif defined(_board_ARM_find_)
  port_Adress->PIO_SODR = bitMasqReadWrite;
#elif defined(_board_NRF_find_)
  NRF_GPIO->OUTSET = bitMasqReadWrite;
#elif defined(_board_ESP32_find_)
  if (isHighGpio)
  {
    GPIO.out1_w1ts.val = bitMasqReadWrite;
  }
  else
  {
    GPIO.out_w1ts = bitMasqReadWrite;
  }
#elif defined(_board_ESP8266_find_)
  GPOS = bitMasqReadWrite;
#elif defined(_board_STM32_find_)
  port_Adress->BSRR = bitMasqReadWrite;
#elif defined(_board_RP2040_find_)
  if (bitMasqReadWrite != 0)
  {
    sio_hw->gpio_set = bitMasqReadWrite;
  }
  else
  {
    digitalWrite(attachedPin, HIGH);
  }
#elif defined(_board_RA4M1_find_)
  if (port_Adress != nullptr)
  {
    port_Adress->POSR = bitMasqReadWrite;
  }
  else
  {
    digitalWrite(attachedPin, HIGH);
  }
#else
  digitalWrite(attachedPin, HIGH);
#endif
}

/**
 * @brief Détruit l'instance `FastInOut`.
 */
FastInOut::~FastInOut()
{
}
