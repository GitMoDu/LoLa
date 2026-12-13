// TemplateSurface.h

#ifndef _TEMPLATE_SURFACE_h
#define _TEMPLATE_SURFACE_h


#include "ISurface.h"

///*
//* https://github.com/GitMoDu/BitTracker
//*/
#include <BitTracker.h>


/// <summary>
/// Abstract Template class implements
///		Static allocation of the bit tracker.
///		Block data can be statically or dinamically allocated.
///		Bit tracking for each block.
///		Interface listeners management.
/// </summary>
/// <param name="BlockCount">[0 ; UINT8_MAX]</param>
template<const uint8_t BlockCount>
class TemplateSurface : public ISurface
{
private:
	uint8_t* BlockData;

	TemplateBitTracker<uint8_t, BlockCount> BlockTracker{};

	ISurfaceListener* Listener = nullptr;

	bool Hot = false;

public:
	TemplateSurface(uint8_t* blockData)
		: ISurface()
		, BlockData(blockData)
	{
	}

	/// <summary>
	/// Notifies the block tracker that a data block has been updated.
	/// </summary>
	/// <param name="blockIndex">Index  [0 ; BlockCount-1]</param>
	/// <param name="notify">If true, will fire NotifyUpdated.
	/// False is used when updating more than one block and only firing the event at the last one.</param>
	void OnBlockUpdated(const uint8_t blockIndex, const bool notify = true)
	{
		BlockTracker.SetBit(blockIndex);

		if (notify)
		{
			NotifyUpdated();
		}
	}

	/// <summary>
	/// ISurface implementation.
	/// </summary>
public:
	uint8_t GetBlockCount() const final
	{
		return BlockCount;
	}

	uint8_t* GetBlockData() final
	{
		return BlockData;
	}

	bool IsHot() const final
	{
		return Hot;
	}

	void SetHot(const bool hot) final
	{
		Hot = hot;
	}

	void SetAllBlocksPending() final
	{
		BlockTracker.SetAll();
	}

	void ClearAllBlocksPending() final
	{
		BlockTracker.ClearAll();
	}

	void ClearBlockPending(const uint8_t blockIndex) final
	{
		BlockTracker.ClearBit(blockIndex);
	}

	void SetBlockPending(const uint8_t blockIndex) final
	{
		BlockTracker.SetBit(blockIndex);
	}

	bool IsBlockPending(const uint8_t blockIndex)const  final
	{
		return BlockTracker.IsBitSet(blockIndex);
	}

	bool HasBlockPending() const final
	{
		return BlockTracker.HasSet();
	}

	uint8_t GetNextBlockPendingIndex(const uint8_t startingIndex) const final
	{
		return BlockTracker.GetNextSetIndex(startingIndex);
	}

	bool AttachSurfaceListener(ISurfaceListener* listener) final
	{
		if (listener != nullptr)
		{
			Listener = listener;

			return true;
		}
		else
		{
			return false;
		}
	}

	void NotifyUpdated() final
	{
		if (Listener != nullptr)
		{
			Listener->OnSurfaceUpdated(Hot);
		}
	}

#if defined(DEBUG_TRACKED_SURFACE)
	void Debug(Stream* serial) final
	{
		serial->print(F("|||"));
		for (uint_fast8_t i = 0; i < BlockCount; i++)
		{
			for (uint_fast8_t j = 0; j < BytesPerBlock; j++)
			{
				serial->print(BlockData[(i * BytesPerBlock) + j]);
				serial->print(F("|"));
			}
			serial->print(F("|"));
		}
		serial->print(F("|"));
		serial->println();
	}
#endif
};
#endif