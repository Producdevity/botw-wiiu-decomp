#include "Game/Actor/AI/aiPartHaveSelect.h"

namespace uking::ai {

bool PartHaveSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cfccu, 0x1048cfd0u, 0x1013624cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013623cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013622cu>>(type);
}

bool PartHaveSelect::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool PartHaveSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x027e5630, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027e5b94, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027e5bd0, &aiPostLeave);
BOTW_EXPORT(0x027e5bdc, &PartHaveSelect::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027e5c98, &PartHaveSelect::isFinished);
BOTW_EXPORT(0x027e5cfc, &PartHaveSelect::isFailed);

} // namespace uking::ai
