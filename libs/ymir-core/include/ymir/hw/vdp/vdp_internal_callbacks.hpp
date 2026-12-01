#pragma once

/**
@file
@brief Internal callback definitions used by the VDP.
*/

#include <ymir/util/callback.hpp>

namespace ymir::vdp {

/// @brief Invoked when the HBlank signal changes.
using CBHBlankStateChange = util::RequiredCallback<void(bool hb, bool vb)>;

/// @brief Invoked when the VBlank signal changes.
using CBVBlankStateChange = util::RequiredCallback<void(bool vb)>;

/// @brief Invoked when specific events occur while processing.
using CBTriggerEvent = util::RequiredCallback<void()>;

/// @brief Invoked when the SCU DMA state affecting VDP1 changes.
using CBVDP1DMAStateChange = util::RequiredCallback<void(bool active)>;

} // namespace ymir::vdp
