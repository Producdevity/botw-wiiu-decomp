#include "Game/Actor/AI/aiMagneSliderBlockRootThunder.h"

namespace uking::ai {

void MagneSliderBlockRootThunder::loadParams_() { botw::abi::call<void>(0x027594c8u, this); }

BOTW_EXPORT(0x0275a0a4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0275a0e0, &aiPostLeave);

BOTW_EXPORT(0x02759f2c, &MagneSliderBlockRootThunder::loadParams_);

} // namespace uking::ai
