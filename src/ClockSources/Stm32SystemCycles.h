#ifndef _STM32_SYSTEM_CLOCK_CYCLES_h
#define _STM32_SYSTEM_CLOCK_CYCLES_h

#if defined(ARDUINO_ARCH_STM32F1) || defined(STM32F1)

#include "ICycles.h"

/// <summary>
/// Uses STM32 System Clock Tick as the cycle counter.
/// </summary>
#if defined(LOLA_UNIT_TESTING)
/// <typeparam name="TestOffset">Starting offset in us.</typeparam>
template<const uint32_t TestOffset = 0>
#endif
class Stm32SystemCycles final : public ICycles
{
private:
	static constexpr uint8_t COUNTER_SCALE = 2;

public:
	Stm32SystemCycles() : ICycles()
	{
	}

public:
	/// <summary>
	/// System Clock cycles counter.
	/// Value is scaled by COUNTER_SCALE.
	/// </summary>
	/// <returns>Current scaled cycle count.</returns>
	uint32_t GetCycles() final
	{
#if defined(LOLA_UNIT_TESTING)
		return GetCycleCount() + TestOffset;
#else
		return GetCycleCount();
#endif
	}

	/// <summary>
	/// </summary>
	/// <returns>How many cycles until an overflow occurs.</returns>
	uint32_t GetCyclesOverflow() const final
	{
		return UINT32_MAX / COUNTER_SCALE;
	}

	/// <summary>
	/// </summary>
	/// <returns>How many cycles in one second.</returns>
	uint32_t GetCyclesOneSecond() const  final
	{
#if defined(F_CPU)
		return F_CPU / COUNTER_SCALE;
#elif defined(CLOCK_SPEED_HZ)
		return CLOCK_SPEED_HZ / COUNTER_SCALE;
#endif
	}

	/// <summary>
	/// Systick is always running under Arduino core.
	/// Start does nothing.
	/// </summary>
	void StartCycles() final
	{
	}

	/// <summary>
	/// Systick is always running under Arduino core.
	/// Stop does nothing.
	/// </summary>
	void StopCycles() final
	{
	}

private:
#if defined(ARDUINO_ARCH_STM32F1)
	/// <summary>
	/// Following reference micros() implementation, 
	/// but returns COUNTER_SCALE factored counter instead of microseconds.
	/// </summary>
	/// <returns>Current Cycles [0;UINT32_MAX].</returns>
	const uint32_t GetCycleCount()
	{
		uint32_t ms;
		uint32_t cycle_cnt;

		do {
			ms = systick_uptime();
#if defined(F_CPU)
			cycle_cnt = SYSTICK_BASE->CNT;
#elif defined(CLOCK_SPEED_HZ)
			cycle_cnt = SYSTICK_BASE->VAL;
#endif
			asm volatile("nop"); //allow interrupt to fire
			asm volatile("nop");
		} while (ms != systick_uptime());

		return ((uint32_t)(ms * (ONE_MILLI_MICROS / COUNTER_SCALE) * CYCLES_PER_MICROSECOND) + ((SYSTICK_RELOAD_VAL + 1 - cycle_cnt)) / COUNTER_SCALE);
	}
#else
	const uint32_t GetCycleCount()
	{
		// STM32 HAL/LL: Use SysTick and millisecond counter
		extern volatile uint32_t uwTick; // HAL tick counter (ms)
		uint32_t ms, cycle_cnt, reload;
		do {
			ms = uwTick;
			cycle_cnt = SysTick->VAL;
			reload = SysTick->LOAD;
		} while (ms != uwTick);

		// SysTick is a downcounter
		uint32_t ticks_per_us = (SystemCoreClock / 1000000UL);
		return (ms * 1000UL) + ((reload - cycle_cnt) / ticks_per_us);
	}
};
#endif
#endif
#endif
