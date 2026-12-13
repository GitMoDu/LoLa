#ifndef _STM32F4_ENTROPY_h
#define _STM32F4_ENTROPY_h

#if defined(ARDUINO_ARCH_STM32F4) || defined(STM32F4)

#include "IEntropy.h"

/// <summary>
/// Includes fallback version for Blackpill with Maple core.
/// </summary>
class Stm32F4Entropy final : public Abstract1BitEntropy
{
private:
	static constexpr uintptr_t UNIQUE_ID_BASE = 0x1FFF7A10UL;
	static constexpr size_t UNIQUE_ID_WORDS = 3;
	static constexpr size_t UNIQUE_ID_SIZE = UNIQUE_ID_WORDS * sizeof(uint32_t);

public:
	Stm32F4Entropy() : Abstract1BitEntropy() {}

	const uint8_t* GetUniqueId(uint8_t& idSize) final
	{
		static uint8_t uid[UNIQUE_ID_SIZE];
		const uint32_t* uid_reg = reinterpret_cast<const uint32_t*>(UNIQUE_ID_BASE);
		for (size_t i = 0; i < UNIQUE_ID_WORDS; ++i)
		{
			uid[i * 4 + 0] = (uid_reg[i] >> 0) & 0xFF;
			uid[i * 4 + 1] = (uid_reg[i] >> 8) & 0xFF;
			uid[i * 4 + 2] = (uid_reg[i] >> 16) & 0xFF;
			uid[i * 4 + 3] = (uid_reg[i] >> 24) & 0xFF;
		}
		idSize = UNIQUE_ID_SIZE;
		return uid;
	}

protected:
	/// <summary>
	/// Follows example ATempSensor.
	/// </summary>
	void OpenEntropy() final
	{
#if !defined(ARDUINO_ARCH_STM32F4)
		// Wake up the ADC from power down mode.
		RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;

		// Enable ADC1
		ADC1->CR2 |= ADC_CR2_ADON;

		// Set sample time for channel 16 (temperature sensor) to maximum (480 cycles)
		// Bits 18:20 in SMPR1 correspond to channel 16.
		ADC1->SMPR1 &= ~(0x7 << 18);
		ADC1->SMPR1 |= (0x7 << 18);
		ADC1->SQR3 = 16; // Select channel 16 (temperature sensor)
#endif
	}

	void CloseEntropy() final
	{
		// Nothing to do on STM32F4: temp sensor always enabled.
	}

	/// <summary>
	/// The ADC's least significant bit is the source of entropy.
	/// </summary>
	/// <returns>1 bit of entropy.</returns>
	bool Get1BitEntropy() final
	{
#if defined(ARDUINO_ARCH_STM32F4)
		return (random() & 0x01) != 0;
#else
		// Read the temperature sensor (ADC channel 16)
		// Start conversion
		ADC1->CR2 |= ADC_CR2_SWSTART;

		// Wait for conversion to complete
		while (!(ADC1->SR & ADC_SR_EOC)) {}

		// Read result and return LSB as entropy bit
		const uint16_t value = ADC1->DR;
		return (value & 0x01) != 0;
#endif
	}
};

#if defined(STM32F405xx) || defined(STM32F407xx) || defined(STM32F415xx) || defined(STM32F417xx) || \
    defined(STM32F42_9xx) || defined(STM32F43_7xx) || defined(STM32F446xx) || defined(STM32F469xx) || defined(STM32F479xx)
class Stm32F4HardwareEntropy final : public IEntropy
{
private:
	struct RngRegisters {
		volatile uint32_t CR;
		volatile uint32_t SR;
		volatile uint32_t DR;
	};

	static constexpr uintptr_t RNG_BASE = 0x50060800UL;
	static constexpr uintptr_t RCC_BASE = 0x40023800UL;
	static constexpr uintptr_t RCC_AHB2ENR_OFFSET = 0x34;
	static constexpr uint32_t RNG_CR_RNGEN = (1U << 2);
	static constexpr uint32_t RNG_SR_DRDY = (1U << 0);
	static constexpr uint32_t RCC_AHB2ENR_RNGEN = (1U << 6);

	// Unique ID constants
	static constexpr uintptr_t UNIQUE_ID_BASE = 0x1FFF7A10UL;
	static constexpr size_t UNIQUE_ID_WORDS = 3;
	static constexpr size_t UNIQUE_ID_SIZE = UNIQUE_ID_WORDS * sizeof(uint32_t);

	static RngRegisters* rng() {
		return reinterpret_cast<RngRegisters*>(RNG_BASE);
	}
	static volatile uint32_t& rcc_ahb2enr() {
		return *reinterpret_cast<volatile uint32_t*>(RCC_BASE + RCC_AHB2ENR_OFFSET);
	}

public:
	Stm32F4HardwareEntropy() : IEntropy() {}

	const uint8_t* GetUniqueId(uint8_t& idSize) final
	{
		static uint8_t uid[UNIQUE_ID_SIZE];
		const uint32_t* uid_reg = reinterpret_cast<const uint32_t*>(UNIQUE_ID_BASE);
		for (size_t i = 0; i < UNIQUE_ID_WORDS; ++i)
		{
			uid[i * 4 + 0] = (uid_reg[i] >> 0) & 0xFF;
			uid[i * 4 + 1] = (uid_reg[i] >> 8) & 0xFF;
			uid[i * 4 + 2] = (uid_reg[i] >> 16) & 0xFF;
			uid[i * 4 + 3] = (uid_reg[i] >> 24) & 0xFF;
		}
		idSize = UNIQUE_ID_SIZE;
		return uid;
	}

	uint32_t GetNoise() final
	{
		// Enable RNG clock and peripheral
		rcc_ahb2enr() |= RCC_AHB2ENR_RNGEN;
		rng()->CR |= RNG_CR_RNGEN;

		// Wait for a random number to be ready
		while ((rng()->SR & RNG_SR_DRDY) == 0) {}
		uint32_t noise = rng()->DR;

		// Disable RNG peripheral and clock to save power
		rng()->CR &= ~RNG_CR_RNGEN;
		rcc_ahb2enr() &= ~RCC_AHB2ENR_RNGEN;

		return noise;
	}
};
#endif
#endif
#endif