#include "Game/Actor/AI/aiNearCreateSelect.h"

namespace uking::ai {

bool NearCreateSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cdc0u, 0x1048cdc4u, 0x1012c44cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012c43cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012c42cu>>(type);
}

bool NearCreateSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool NearCreateSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x0278712c, (&constructAiZero<NearCreateSelect, kAiCtor, 0x1012c494u>));
BOTW_EXPORT(0x02787198, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02787390, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027873cc, &aiPostLeave);
BOTW_EXPORT(0x027873d8, &NearCreateSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02787494, &NearCreateSelect::isFinished);
BOTW_EXPORT(0x027874d0, &NearCreateSelect::isFailed);

} // namespace uking::ai
