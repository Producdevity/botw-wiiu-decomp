#include "Game/Actor/AI/aiNPCSearch.h"

namespace uking::ai {

bool NPCSearch::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ceb8u, 0x1048cebcu, 0x10131b1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10131b0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10131afcu>>(type);
}

void NPCSearch::loadParams_() {
    getDynamicParam(&mIsHearing_d, "IsHearing");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTarget_d, "Target");
}

BOTW_EXPORT(0x027c6518, &NPCSearch::loadParams_);
BOTW_EXPORT(0x027c6114, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027c76a0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027c76dc, &aiPostLeave);
BOTW_EXPORT(0x027c76e8, &NPCSearch::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
