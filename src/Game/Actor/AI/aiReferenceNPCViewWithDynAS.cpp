#include "Game/Actor/AI/aiReferenceNPCViewWithDynAS.h"

namespace uking::ai {

void ReferenceNPCViewWithDynAS::loadParams_() {
    getDynamicParam(&mDynASKey_d, "DynASKey");
    getStaticParam(&mTurnStartAngle_s, "TurnStartAngle");
    getStaticParam(&mCheckOnce_s, "CheckOnce");
    getDynamicParam(&mDynASKey_d, "DynASKey");
}

bool ReferenceNPCViewWithDynAS::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d6c4u, 0x1048d6c0u, 0x10146ad8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10146ac8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10146ab8u>>(type);
}

bool ReferenceNPCViewWithDynAS::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x028545b4, &ReferenceNPCViewWithDynAS::loadParams_);
BOTW_EXPORT(0x02854da8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02854de4, &aiPostLeave);
BOTW_EXPORT(0x02854df0, &ReferenceNPCViewWithDynAS::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02854f3c, &ReferenceNPCViewWithDynAS::isFailed);

} // namespace uking::ai
