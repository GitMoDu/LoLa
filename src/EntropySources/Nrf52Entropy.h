#ifndef _NRF52_ENTROPY_h
#define _NRF52_ENTROPY_h

#include "IEntropy.h"
#include <nrf.h>
#include <nrf_rng.h>

/// <summary>
/// Entropy source using nRF52 hardware RNG and unique MAC address.
/// </summary>
class Nrf52Entropy final : public IEntropy
{
public:
	Nrf52Entropy() : IEntropy()
	{}

    const uint8_t* GetUniqueId(uint8_t& idSize) final
	{
        // MAC address is 6 bytes: 4 from DEVICEADDR[0], 2 from DEVICEADDR[1]
        static uint8_t mac[6];
        uint32_t prefix = NRF_FICR->DEVICEADDR[0];
        uint32_t suffix = NRF_FICR->DEVICEADDR[1];

        mac[0] = (prefix >> 0) & 0xFF;
        mac[1] = (prefix >> 8) & 0xFF;
        mac[2] = (prefix >> 16) & 0xFF;
        mac[3] = (prefix >> 24) & 0xFF;
        mac[4] = (suffix >> 0) & 0xFF;
        mac[5] = (suffix >> 8) & 0xFF;

        idSize = 6;
        return mac;
	}

    uint32_t GetNoise() final
    {
        // Enable RNG if not already enabled
        NRF_RNG->TASKS_START = 1;
        // Wait for a value to be ready
        while (NRF_RNG->EVENTS_VALRDY == 0) { /* spin */ }
        NRF_RNG->EVENTS_VALRDY = 0;
        uint8_t b0 = NRF_RNG->VALUE;
        while (NRF_RNG->EVENTS_VALRDY == 0) { /* spin */ }
        NRF_RNG->EVENTS_VALRDY = 0;
        uint8_t b1 = NRF_RNG->VALUE;
        while (NRF_RNG->EVENTS_VALRDY == 0) { /* spin */ }
        NRF_RNG->EVENTS_VALRDY = 0;
        uint8_t b2 = NRF_RNG->VALUE;
        while (NRF_RNG->EVENTS_VALRDY == 0) { /* spin */ }
        NRF_RNG->EVENTS_VALRDY = 0;
        uint8_t b3 = NRF_RNG->VALUE;
        // Stop RNG to save power: NRF_RNG->TASKS_STOP = 1;
        return (uint32_t(b0) << 0) | (uint32_t(b1) << 8) | (uint32_t(b2) << 16) | (uint32_t(b3) << 24);
    }
};
#endif