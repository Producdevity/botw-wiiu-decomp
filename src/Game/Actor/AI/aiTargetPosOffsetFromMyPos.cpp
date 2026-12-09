#include "Game/Actor/AI/aiTargetPosOffsetFromMyPos.h"

namespace uking::ai {

bool TargetPosOffsetFromMyPos::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027e0ab4u, this, heap);
}

void TargetPosOffsetFromMyPos::leave_() { botw::abi::call<void>(0x027e0ac0u, this); }

bool TargetPosOffsetFromMyPos::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetPosOffsetFromMyPos::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x0292d5dc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027e0a60u>);
BOTW_EXPORT(0x0292d630, &TargetPosOffsetFromMyPos::init_);
BOTW_EXPORT(0x0292d63c, &TargetPosOffsetFromMyPos::leave_);
BOTW_EXPORT(0x0292d9f4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0292da30, &aiPostLeave);
BOTW_EXPORT(0x0292da3c, &TargetPosOffsetFromMyPos::isFinished);
BOTW_EXPORT(0x0292da78, &TargetPosOffsetFromMyPos::isFailed);

} // namespace uking::ai
