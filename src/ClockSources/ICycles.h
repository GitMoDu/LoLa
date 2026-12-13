// ICycles.h
#ifndef _I_CYCLE_SOURCE_h
#define _I_CYCLE_SOURCE_h

#include "Clock\Time.h"


/// <summary>
/// Interface for system cycle count source.
/// </summary>
struct ICycles
{
	/// <summary>
	/// 
	/// </summary>
	/// <returns>Current cycle count.</returns>
	virtual uint32_t GetCycles() = 0;

	/// <summary>
	/// Fixed value.
	/// </summary>
	/// <returns>How many cycles until an overflow occurs.</returns>
	virtual uint32_t GetCyclesOverflow() const = 0;

	/// <summary>
	/// Fixed value.
	/// </summary>
	/// <returns>How many cycles in one second.</returns>
	virtual uint32_t GetCyclesOneSecond()  const = 0;

	/// <summary>
	/// Start the timer source.
	/// </summary>
	virtual void StartCycles() = 0;

	/// <summary>
	/// Stop the timer source.
	/// </summary>
	virtual void StopCycles() = 0;
};
#endif