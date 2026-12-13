// IDuplex.h

#ifndef _I_DUPLEX_h
#define _I_DUPLEX_h

#include <stdint.h>

/// <summary>
/// Duplex interface.
/// </summary>
class IDuplex
{
public:
	/// <summary>
	/// </summary>
	/// <param name="timestamp"></param>
	/// <param name="duration"></param>
	/// <returns>True when the duplex is in transmission range, for the given start and duration.</returns>
	virtual bool IsInRange(const uint32_t timestamp, const uint16_t duration) const = 0;

	/// <summary>
	/// </summary>
	/// <returns>Usable range in microseconds.</returns>
	virtual uint16_t GetRange() const = 0;

	/// <summary>
	/// </summary>
	/// <returns>Duplex period in microseconds otherwise.</returns>
	virtual uint16_t GetPeriod() const = 0;
};
#endif