#include "Game/Actor/AI/aiAssassinMiddleAzitoDlcRoot.h"

namespace uking::ai {

bool AssassinMiddleAzitoDlcRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x024fb288u, this, heap);
}

void AssassinMiddleAzitoDlcRoot::leave_() { botw::abi::call<void>(0x024fb8b8u, this); }

void AssassinMiddleAzitoDlcRoot::loadParams_() { botw::abi::call<void>(0x024fb9e0u, this); }

BOTW_EXPORT(0x024f9350, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024fb1c4u>);
BOTW_EXPORT(0x024f93a4, &AssassinMiddleAzitoDlcRoot::init_);
BOTW_EXPORT(0x024f944c, &AssassinMiddleAzitoDlcRoot::leave_);
BOTW_EXPORT(0x024f9e74, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024f9eb0, &aiPostLeave);

BOTW_EXPORT(0x024f9450, &AssassinMiddleAzitoDlcRoot::loadParams_);

} // namespace uking::ai
