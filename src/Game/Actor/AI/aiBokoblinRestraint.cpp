#include "Game/Actor/AI/aiBokoblinRestraint.h"

namespace uking::ai {

bool BokoblinRestraint::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b67cu, 0x1048b680u, 0x100d5b50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d5b40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d5b30u>>(type);
}

void BokoblinRestraint::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mLostVMin_s, "LostVMin");
    getStaticParam(&mLostVMax_s, "LostVMax");
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mLostRange_s, "LostRange");
}

BOTW_EXPORT(0x0251d0f8, &BokoblinRestraint::loadParams_);
BOTW_EXPORT(0x0251d824, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0251d860, &aiPostLeave);
BOTW_EXPORT(0x0251d86c, &BokoblinRestraint::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
