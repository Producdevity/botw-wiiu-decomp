#include "Game/Actor/AI/aiTargetPosDynParamRotFromCtrPos.h"

namespace uking::ai {

bool TargetPosDynParamRotFromCtrPos::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0292bed8u, this, heap);
}

void TargetPosDynParamRotFromCtrPos::leave_() { botw::abi::call<void>(0x0292bee4u, this); }

bool TargetPosDynParamRotFromCtrPos::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetPosDynParamRotFromCtrPos::isFailed() const { return forwardChildBool<0x24u>(this); }

void TargetPosDynParamRotFromCtrPos::loadParams_() {
    botw::abi::call<void>(0x0292bee8u, this);
    getDynamicParam(&mCenterPos_d, "CenterPos");
}

BOTW_EXPORT(0x0292b824, &TargetPosDynParamRotFromCtrPos::loadParams_);
BOTW_EXPORT(0x0292b7c0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0292be84u>);
BOTW_EXPORT(0x0292b814, &TargetPosDynParamRotFromCtrPos::init_);
BOTW_EXPORT(0x0292b820, &TargetPosDynParamRotFromCtrPos::leave_);
BOTW_EXPORT(0x0292bbd8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0292bc14, &aiPostLeave);
BOTW_EXPORT(0x0292bc20, &TargetPosDynParamRotFromCtrPos::isFinished);
BOTW_EXPORT(0x0292bc5c, &TargetPosDynParamRotFromCtrPos::isFailed);

} // namespace uking::ai
