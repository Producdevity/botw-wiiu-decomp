#include "Game/Actor/AI/aiMagneShaftRoot.h"

namespace uking::ai {

void MagneShaftRoot::loadParams_() { botw::abi::call<void>(0x027594c8u, this); }

BOTW_EXPORT(0x02759278, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027592b4, &aiPostLeave);

BOTW_EXPORT(0x027590fc, &MagneShaftRoot::loadParams_);

} // namespace uking::ai
