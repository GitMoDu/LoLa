#ifndef _STM32_TIMER_CYCLES_h
#define _STM32_TIMER_CYCLES_h

#define _TASK_OO_CALLBACKS
#include <TSchedulerDeclarations.hpp>

#include "ICycles.h"
//#include <Arduino.h>



/// <summary>
/// Abstracts a 16 bit (~65 ms overflow) timer as a 32 bit timer without using interrupts.
/// </summary>
class Template16BitTaskCycles : public TS::Task, public virtual ICycles
{

};

class Abstract16BitCycles : public ICycles
{
private:
	void (*TimerInterrupt)(void) = nullptr;

	uint32_t Accumulated = 0;

public:
	Abstract16BitCycles() : ICycles()
	{
	}

	void OnInterrupt()
	{
		Accumulated += UINT16_MAX;
		Accumulated += 1;
	}

	void Setup(void (*onTimerInterrupt)(void))
	{
		TimerInterrupt = onTimerInterrupt;
	}

	//const uint32_t GetMicros()
	//{
	//	return Accumulated + GetCounter();
	//}
};

/// <summary>
/// STM32 timer cycle counter.
/// </summary>
template<const uint8_t TimerIndex, const uint8_t TimerChannel>
class Stm32TimerCycles : public virtual ICycles
{
private:
	static constexpr uint32_t TICKS_ONE_SECOND = ONE_SECOND_MICROS;

public:
	Stm32TimerCycles() : ICycles()
	{
	}

public:
	/// <summary>
	/// 
	/// </summary>
	/// <returns>Current cycle count.</returns>
	uint32_t GetCycles() final
	{
		//TODO: return TimerInstance->count();
		return 0;
	}

	/// <summary>
	/// Fixed value.
	/// </summary>
	/// <returns>How many cycles until an overflow occurs.</returns>
	uint32_t GetCyclesOverflow() const final
	{
		return UINT16_MAX;
	}

	/// <summary>
	/// </summary>
	/// <returns>How many cycles in one second.</returns>
	uint32_t GetCyclesOneSecond() const final
	{
		return TICKS_ONE_SECOND;
	}

	/// <summary>
	/// Start the timer source.
	/// </summary>
	void StartCycles() final
	{
		//TODO: Start timer.
	}

	/// <summary>
	/// Stop the timer source.
	/// </summary>
	void StopCycles() final
	{
		//TODO: Stop timer.
	}
};
#endif