#ifndef _LOLA_LINK_SESSION_h
#define _LOLA_LINK_SESSION_h

#include <stdint.h>
#include "LoLaLinkDefinition.h"

/// <summary>
/// Base session with Id.
/// </summary>
class LoLaLinkSession
{
protected:
	/// <summary>
	/// Ephemeral session Id.
	/// </summary>
	uint8_t SessionId[LoLaLinkDefinition::SESSION_ID_SIZE];

public:
	LoLaLinkSession()
	{
	}

	void SetSessionId(const uint8_t sessionId[LoLaLinkDefinition::SESSION_ID_SIZE])
	{
		memcpy(SessionId, sessionId, LoLaLinkDefinition::SESSION_ID_SIZE);
	}

	void CopySessionIdTo(uint8_t* target)
	{
		memcpy(target, SessionId, LoLaLinkDefinition::SESSION_ID_SIZE);
	}

	bool SessionIdMatches(const uint8_t sessionId[LoLaLinkDefinition::SESSION_ID_SIZE]) const
	{
		return memcmp(sessionId, SessionId, LoLaLinkDefinition::SESSION_ID_SIZE) == 0;
	}
};
#endif