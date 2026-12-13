#ifndef _STM32F1_ENTROPY_h
#define _STM32F1_ENTROPY_h

#if defined(ARDUINO_ARCH_STM32F1) || defined(STM32F1)
#include "IEntropy.h"
#if defined(ARDUINO_ARCH_STM32F1)
#include <libmaple/adc.h>
#endif

/// <summary>
/// Uses the internal temperature sensor as an analog entropy source.
/// STM32 unique ID is read straight from the IC.
/// TODO: Use shortest possible ADC sampling period.
/// </summary>
class Stm32F1Entropy final : public Abstract1BitEntropy
{
private:
	static constexpr uint32_t ID_ADDRESS_POINTER = 0x1FFFF7E8;
	static constexpr uint8_t STM32_ID_LENGTH = 12;
	static constexpr uint8_t ADC_CHANNEL_TEMPERATURE = 16;

public:
	Stm32F1Entropy() : Abstract1BitEntropy()
	{
	}

	const uint8_t* GetUniqueId(uint8_t& idSize) final
	{
		idSize = STM32_ID_LENGTH;

		return (uint8_t*)ID_ADDRESS_POINTER;
	}

protected:
	/// <summary>
	/// Follows example ATempSensor.
	/// </summary>
	void OpenEntropy() final
	{
		// Set the TSVREFE bit in the ADC control register 2 (ADC_CR2).
		// Wakes up the temperature sensor from power down mode.
#if defined(ARDUINO_ARCH_STM32F1)
		ADC1->regs->CR2 |= ADC_CR2_TSVREFE;
#else
		ADC1->CR2 |= ADC_CR2_TSVREFE;
#endif

		// Select a short sample time of a few cycles.
#if defined(ARDUINO_ARCH_STM32F1)
		ADC1->regs->SMPR1 = (0b111 << (3 * 6));
#else
		ADC1->SMPR1 = (0b111 << (3 * 6));
#endif

		// According to the Datasheet section 5.3.21 it takes from 4 to 10 uS to power up the sensor.
		delayMicroseconds(10);
	}

	void CloseEntropy() final
	{
		// Clear the TSVREFE bit in the ADC control register 2 (ADC_CR2).
		// Return the temperature sensor to power down mode.
#if defined(ARDUINO_ARCH_STM32F1)
		ADC1->regs->CR2 &= ~ADC_CR2_TSVREFE;
#else
		ADC1->CR2 &= ~ADC_CR2_TSVREFE;
#endif
		// Select channel 16 (temperature sensor)
		ADC1->SQR3 = 16;
	}

	/// <summary>
	/// The ADC's least significant bit is the source of entropy.
	/// </summary>
	/// <returns>1 bit of entropy.</returns>
	bool Get1BitEntropy() final
	{
#if defined(ARDUINO_ARCH_STM32F1)
		return (adc_read(ADC1, ADC_CHANNEL_TEMPERATURE) & 0x01) > 0;
#else
		// Start conversion
		ADC1->CR2 |= ADC_CR2_SWSTART;

		// Wait for conversion to complete
		while (!(ADC1->SR & ADC_SR_EOC)) {}

		// Read result and return LSB as entropy bit
		uint16_t value = ADC1->DR;
		return (value & 0x01) != 0;
#endif
	}
};
#endif
#endif