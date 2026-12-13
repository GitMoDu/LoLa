#ifndef _I_LOLA_LINKS_INCLUDE_h
#define _I_LOLA_LINKS_INCLUDE_h

/// Entropy Sources
#if defined(ARDUINO)
#include "EntropySources/ArduinoEntropy.h"
#endif

#if defined(ARDUINO_ARCH_AVR)
#include "EntropySources/AvrEntropy.h"
#elif defined(ARDUINO_ARCH_STM32F1) || defined(STM32F1)
#include "EntropySources/Stm32F1Entropy.h"
#elif defined(ARDUINO_ARCH_STM32F4) || defined(STM32F4)
#include "EntropySources/Stm32F4Entropy.h"
#elif defined(ARDUINO_ARCH_RP2040) || defined(PICO_RP2350)
#include "EntropySources/Rp2040Entropy.h"
#elif defined(ARDUINO_ARCH_ESP8266)
#include "EntropySources/Esp8266Entropy.h"
#elif defined(ARDUINO_ARCH_ESP32)
#include "EntropySources/Esp32Entropy.h"
#elif defined(ARDUINO_ARCH_NRF52)
#include "EntropySources/Nrf52Entropy.h"
#endif 
///

/// Duplex Options
#include "Duplexes/Duplexes.h"
///

/// Channel Hopper Options
#include "ChannelHoppers/FixedHoppers.h"
#include "ChannelHoppers/TimedHoppers.h"
///

/// Clock Timer Sources
#if defined(ARDUINO)
#include "ClockSources/ArduinoCycles.h"
#endif
#if defined(ARDUINO_ARCH_AVR)
//#include "TimerSources/AvrTimer1Source.h"
#endif
#if defined(ARDUINO_ARCH_STM32F1) || defined(ARDUINO_ARCH_STM32F4) || defined(STM32F1)  || defined(STM32F4)
#include "ClockSources/Stm32SystemCycles.h"
#endif
#if defined(ARDUINO_ARCH_ESP8266)
#endif
#if defined(ARDUINO_ARCH_ESP32)
#include "ClockSources/Esp32TimerCycles.h"
#endif
///


/// Available Link Modules
#include "LoLaLinks\LolaAddressMatchLink/LoLaAddressMatchLinkServer.h"
#include "LoLaLinks\LolaAddressMatchLink/LoLaAddressMatchLinkClient.h"
///
#endif