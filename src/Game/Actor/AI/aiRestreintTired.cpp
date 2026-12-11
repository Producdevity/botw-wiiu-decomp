#include "Game/Actor/AI/aiRestreintTired.h"

namespace uking::ai {

bool RestreintTired::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d7c8u, 0x1048d7ccu, 0x1014ada8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014ad98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014ad88u>>(type);
}

void RestreintTired::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mCentralPos_d, "CentralPos");
    getAITreeVariable(&mIsTryingReturnRestreint_a, "IsTryingReturnRestreint");
}

BOTW_EXPORT(0x02873bac, &RestreintTired::loadParams_);
BOTW_EXPORT(0x02873740, (&constructAiZero<RestreintTired, kAiCtor, 0x1014ae2cu>));
BOTW_EXPORT(0x028737b4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02874310, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0287434c, &aiPostLeave);
BOTW_EXPORT(0x02874358, &RestreintTired::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
