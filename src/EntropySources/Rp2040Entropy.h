#ifndef _RP2040_ENTROPY_h
#define _RP2040_ENTROPY_h

#include "IEntropy.h"
#include <hardware/structs/rosc.h>
#include <pico/unique_id.h>

/// <summary>
/// Entropy source using the Raspberry Pi Pico ring oscillator and unique board ID.
/// </summary>
class Rp2040Entropy final : public IEntropy
{
private:
	pico_unique_board_id_t UniqueId{};

public:
	Rp2040Entropy() : IEntropy()
	{
		pico_get_unique_board_id(&UniqueId);
	}

	const uint8_t* GetUniqueId(uint8_t& idSize) final
	{
		idSize = PICO_UNIQUE_BOARD_ID_SIZE_BYTES;
		return UniqueId.id;
	}

	uint32_t GetNoise() final
	{
		uint32_t noise = 0;
		for (uint8_t i = 0; i < sizeof(uint32_t) * 8; i++)
		{
			noise |= (rosc_hw->randombit & 0x01u) << i;
		}
		return noise;
	}
};
#endif
