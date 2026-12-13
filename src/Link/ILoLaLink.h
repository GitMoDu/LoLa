// ILoLaLink.h

#ifndef _I_LOLA_LINK_h
#define _I_LOLA_LINK_h

#include <stdint.h>
#include <LoLaDefinitions.h>
#include "LoLaLinkStatus.h"

class ILinkListener
{
public:
	/// <summary>
	/// Notifies listener that link has been acquired/lost.
	/// </summary>
	/// <param name="hasLink">Same value as ILoLaLink::HasLink()</param>
	virtual void OnLinkStateUpdated(const bool hasLink) = 0;
};

class ILinkPacketListener
{
public:
	/// <summary>
	/// Notifies the listener of a received packet.
	/// </summary>
	/// <param name="timestamp">Timestamp of the receive start.</param>
	/// <param name="payload">Pointer to payload array.</param>
	/// <param name="payloadSize">Received payload size.</param>
	/// <param name="port">Which registered port was the packet sent to.</param>
	virtual void OnPacketReceived(const uint32_t timestamp, const uint8_t* payload, const uint8_t payloadSize, const uint8_t port) = 0;
};

class ILoLaLink
{
public:
	/// <summary>
	/// Start link. Wake up PHY.
	/// </summary>
	/// <returns></returns>
	virtual bool Start() = 0;

	/// <summary>
	/// Stop link. Disable PHY.
	/// </summary>
	/// <returns></returns>
	virtual bool Stop() = 0;

	/// <summary>
	/// Do we currently have a Link?
	/// </summary>
	/// <returns></returns>
	virtual bool HasLink() const = 0;

	/// <summary>
	/// Get the current link status.
	/// </summary>
	virtual void GetLinkStatus(LoLaLinkStatus& linkStatus) = 0;

	/// <summary>
	/// How long since the link started.
	/// Non-monotonic timestamp, synchronized with Link.
	/// Rolls over every ~71 minutes.
	/// </summary>
	/// <returns>Elapsed period in microseconds. Zero if link is not active.</returns>
	virtual uint32_t GetLinkElapsed() = 0;

	/// <summary>
	/// How long since last send was completed.
	/// </summary>
	/// <returns>Elapsed period in microseconds.</returns>
	virtual uint32_t GetSendElapsed() = 0;

	/// <summary>
	/// How long should a Link Service wait before re-sending a possibly unreplied packet.
	/// </summary>
	/// <returns>Throttle period in microseconds.</returns>
	virtual uint32_t GetPacketThrottlePeriod() const = 0;

	/// <summary>
	/// Can a Link time packet be sent now?
	/// Even on true result, SendPacket() might still fail afterwards.
	/// </summary>
	/// <param name="payloadSize"></param>
	/// <returns>True if a Link time packet be sent now.</returns>
	virtual bool CanSendPacket(const uint8_t payloadSize) = 0;

	/// <summary>
	/// Send packet through link using transceiver.
	/// </summary>
	/// <param name="payloadSize"></param>
	/// <returns>True on successfull transmission.</returns>
	virtual bool SendPacket(const uint8_t* data, const uint8_t payloadSize) = 0;


	/// <summary>
	/// Register link status listener.
	/// </summary>
	/// <param name="listener"></param>
	/// <returns>True if success. False if no more slots are available.</returns>
	virtual bool RegisterLinkListener(ILinkListener* listener) = 0;

	/// <summary>
	/// 
	/// </summary>
	/// <param name="listener"></param>
	/// <param name="port">Port number to register [0;UINT8_MAX].</param>
	/// <returns>True if success. False if no more slots are available or port is reserved.</returns>
	virtual bool RegisterPacketListener(ILinkPacketListener* listener, const uint8_t port) = 0;
};
#endif