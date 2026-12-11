#include "Game/Actor/AI/aiSetTargetPosForAngryKokko.h"

namespace uking::ai {

bool SetTargetPosForAngryKokko::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048da0cu, 0x1048da08u, 0x10151e40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10151e30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10151e20u>>(type);
}

bool SetTargetPosForAngryKokko::isFailed() const { return forwardChildBool<0x24u>(this); }

bool SetTargetPosForAngryKokko::isFinished() const { return forwardChildBool<0x2cu>(this); }

void SetTargetPosForAngryKokko::loadParams_() {
    getStaticParam(&mUpdateTargetInterval_s, "UpdateTargetInterval");
    getStaticParam(&mMaxUpdateNum_s, "MaxUpdateNum");
    getStaticParam(&mAddLength_s, "AddLength");
    getStaticParam(&mHeightOffset_s, "HeightOffset");
    getStaticParam(&mRandRange_s, "RandRange");
    getStaticParam(&mRandRate_s, "RandRate");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x0289abf0, &SetTargetPosForAngryKokko::loadParams_);
BOTW_EXPORT(0x0289a214, (&constructAiZero<SetTargetPosForAngryKokko, kAiCtor, 0x10151f1cu>));
BOTW_EXPORT(0x0289a2e0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0289b330, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0289b36c, &aiPostLeave);
BOTW_EXPORT(0x0289b378, &SetTargetPosForAngryKokko::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0289b434, &SetTargetPosForAngryKokko::isFailed);
BOTW_EXPORT(0x0289b470, &SetTargetPosForAngryKokko::isFinished);

} // namespace uking::ai
