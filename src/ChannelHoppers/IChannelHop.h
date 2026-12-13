// IChannelHop.h

#ifndef _I_CHANEL_HOP_h
#define _I_CHANEL_HOP_h

#include <stdint.h>

#include "Clock\LinkClock.h"

/// <summary>
/// Interface for generic channel hopper/manager.
/// </summary>
class IChannelHop
{
public:
	static constexpr uint16_t NOT_A_HOPPER = 0;

public:
	class IHopListener
	{
	public:
		virtual void OnChannelHopTime() = 0;
	};

public:
	virtual bool Setup(IChannelHop::IHopListener* listener, LinkClock* linkClock) = 0;

	/// General Channel Interfaces
public:
	/// <summary>
	/// Current channel.
	/// </summary>
	virtual uint8_t GetChannel() const = 0;

	virtual void SetChannel(const uint8_t channel) = 0;
	///

	/// Hopper Interfaces
public:
	virtual uint32_t GetHopPeriod() const { return NOT_A_HOPPER; }

	virtual uint32_t GetHopIndex(const uint32_t timestamp) const = 0;

	virtual uint32_t GetTimedHopIndex() const = 0;

	virtual void OnLinkStarted() = 0;
	virtual void OnLinkStopped() = 0;
	///
};

#endif