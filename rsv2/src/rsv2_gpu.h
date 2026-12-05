#pragma once

#include <cstdint>
#include <memory>

#include <rex/system/interfaces/graphics.h>

namespace rsv2::gpu {

std::unique_ptr<rex::system::IGraphicsSystem> CreateGraphicsSystem();
void PonerRampaGamma(const uint8_t* rampa_be);

}  // namespace rsv2::gpu
