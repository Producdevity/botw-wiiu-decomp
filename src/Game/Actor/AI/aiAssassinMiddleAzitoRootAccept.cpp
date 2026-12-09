#include "Game/Actor/AI/aiAssassinMiddleAzitoRootAccept.h"

namespace uking::ai {

bool AssassinMiddleAzitoRootAccept::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025008d0u, this, heap);
}

void AssassinMiddleAzitoRootAccept::leave_() { botw::abi::call<void>(0x02500a90u, this); }

BOTW_EXPORT(0x024fe14c, &AssassinMiddleAzitoRootAccept::init_);
BOTW_EXPORT(0x024fe158, &AssassinMiddleAzitoRootAccept::leave_);
BOTW_EXPORT(0x024feeb8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024feef4, &aiPostLeave);

} // namespace uking::ai
