#ifndef _I_LOLA_TRANSCEIVER_h
#define _I_LOLA_TRANSCEIVER_h

#include "Link\LoLaPacketDefinition.h"

class ILoLaTransceiverListener
{
public:
	/// <summary>
	/// Transceiver has a received packet to deliver.
	/// </summary>
	/// <param name="data">Raw packet data.</param>
	/// <param name="receiveTimestamp">Accurate timestamp (micros()) of incoming packet start.</param>
	/// <param name="packetSize">[MIN_PACKET_SIZE;MAX_PACKET_TOTAL_SIZE]</param>
	/// <param name="rssi">Normalized RX RSSI [0;255].</param>
	/// <returns>True if packet was successfully consumed. False, try again later.</returns>
	virtual bool OnRx(const uint8_t* data, const uint32_t timestamp, const uint8_t packetSize, const uint8_t rssi) { return false; }

	/// <summary>
	/// Transceiver has finished transmitting a packet.
	/// </summary>
	virtual void OnTx() {}

	virtual void OnTransceiverError(const uint8_t errorCode) {}
	virtual void OnTransceiverFail(const uint8_t failCode) {}
};


struct ILoLaTransceiver
{
	/// <summary>
	/// Maps the abstract channel to the limited physical channels.
	/// </summary>
	/// <typeparam name="ChannelCount">[1;255]</typeparam>
	/// <param name="abstractChannel">[0;UINT8_MAX</param>
	/// <returns>Index of real channel to use.</returns>
	template<uint8_t ChannelCount>
	static constexpr uint8_t GetRealChannel(const uint8_t abstractChannel)
	{
		return ((uint16_t)abstractChannel * (ChannelCount - 1)) / UINT8_MAX;
	}


	/// <summary>
	/// Set up the transceiver listener that will handle all packet events.
	/// </summary>
	/// <param name="listener"></param>
	/// <returns>True on success.</returns>
	virtual bool SetupListener(ILoLaTransceiverListener* listener) = 0;

	/// <summary>
	/// Boot up the device and start in working mode.
	/// </summary>
	/// <returns>True on success.</returns>
	virtual bool Start() = 0;

	/// <summary>
	/// Stop the device and turn off power if possible.
	/// </summary>
	/// <returns>True if transceiver was running.</returns>
	virtual bool Stop() = 0;

	/// <summary>
	/// Inform the caller if the transceiver can currently perform a Tx.
	/// </summary>
	/// <returns>True if yes.</returns>
	virtual bool TxAvailable() = 0;

	/// <summary>
	/// Tx/Transmit a packet at the indicated channel.
	/// After OnTx(), Rx() or Tx() will be always called.
	/// </summary>
	/// <param name="data">Raw packet data.</param>
	/// <param name="packetSize">Packet size.</param>
	/// <param name="channel">Normalized channel [0:255].</param>
	/// <returns>True if success.</returns>
	virtual bool Tx(const uint8_t* data, const uint8_t packetSize, const uint8_t channel) = 0;

	/// <summary>
	/// Set to RX mode on the indicated channel.
	/// If Transceiver doesn't support channels, this can be safely ignored.
	/// Caller is unaware of transceiver internal state.
	/// If the transceiver has already auto set to RX after a transmit, skip.
	/// If the transceiver has a fast RX_HOP mode, do a fast hop to new channel,
	///  otherwise set new channel in RX mode.
	/// </summary>
	/// <param name="channel">Abstract channel [0:255].</param>
	virtual void Rx(const uint8_t channel) = 0;

	/// <summary>
	/// How long transmiting will take from Tx request to start In-Air.
	/// This includes memory copies and SPI transactions,
	///	 but does not include framing medium delay (ex: lightspeed).
	/// </summary>
	/// <param name="packetSize"></param>
	/// <returns>Duration In microseconds.</returns>
	virtual uint16_t GetTimeToAir(const uint8_t packetSize) = 0;

	/// <summary>
	/// How long transmitting will take from start to end of In-Air.
	/// In microseconds.
	/// </summary>
	/// <param name="packetSize"></param>
	/// <returns>Duration In microseconds.</returns>
	virtual uint16_t GetDurationInAir(const uint8_t packetSize) = 0;

	/// <summary>
	///	Unique id for Transceiver type.
	/// Should also change with configuration parameters such as:
	/// - Channel count.
	/// - Baud-rate.
	/// - Modulation.
	/// - Encoding.
	/// - Framing.
	/// - CRC.
	/// </summary>
	/// <returns>32 Bit unique id.</returns>
	virtual uint32_t GetTransceiverCode() = 0;

	/// <summary>
	/// Optional interface used for debug/display purposes only.
	/// Not required for operation.
	/// </summary>
	/// <returns>How many channels does the transceiver support.</returns>
	virtual uint8_t GetChannelCount() = 0;

	/// <summary>
	/// Optional interface used for debug/display purposes only.
	/// Not required for operation.
	/// </summary>
	/// <returns></returns>
	virtual uint8_t GetCurrentChannel() = 0;

	/// <summary>
	/// Locks half-duplex transceivers into Tx mode,
	/// ignoring Rx and other events in the transceiver to ensure
	/// no interruptions and a consistent time-to-air.
	/// </summary>
	/// <param name="channel"></param>
	virtual void PrepareForTx(const uint8_t channel) {}
};
#endif