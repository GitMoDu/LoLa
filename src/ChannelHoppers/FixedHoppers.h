// FixedHoppers.h

#ifndef _FIXED_HOPPERS_h
#define _FIXED_HOPPERS_h

#include "ChannelHoppers/IChannelHop.h"

template<const uint8_t BroadcastChannel,
	const uint8_t PermanentChannel>
class TemplateFixedChannelNoHop : public IChannelHop
{
public:
	TemplateFixedChannelNoHop() : IChannelHop()
	{}

	bool Setup(IChannelHop::IHopListener* listener, LinkClock* linkClock) final
	{
		return listener != nullptr && linkClock != nullptr;
	}

	uint8_t GetChannel() const final
	{
		return PermanentChannel;
	}

	void SetChannel(const uint8_t channel) final
	{}

	uint32_t GetHopPeriod() const final
	{
		return IChannelHop::NOT_A_HOPPER;
	}

	uint32_t GetHopIndex(const uint32_t timestamp) const  final { return 0; }

	uint32_t GetTimedHopIndex() const final { return 0; }

	void OnLinkStarted() final { }

	void OnLinkStopped() final { }
};

/// <summary>
/// Permanent Fixed channel.
/// </summary>
/// <typeparam name="PermanentChannel">Single channel used for all purposes.</typeparam>
template<const uint8_t PermanentChannel>
class NoHopFixedChannel final : public TemplateFixedChannelNoHop<PermanentChannel, PermanentChannel>
{
public:
	NoHopFixedChannel() : IChannelHop()
	{}
};

/// <summary>
/// For use when PHY layer doesn't support multiple channels.
/// </summary>
class NoHopNoChannel final : public TemplateFixedChannelNoHop<0, 0>
{
public:
	NoHopNoChannel() : TemplateFixedChannelNoHop<0, 0>()
	{}
};
#endif