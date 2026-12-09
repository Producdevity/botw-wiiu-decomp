#include "Game/Actor/AI/aiPauseMenuPlayerRoot.h"

namespace uking::ai {

bool PauseMenuPlayerRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cfecu, 0x1048cff0u, 0x10136810u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10136800u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101367f0u>>(type);
}

BOTW_EXPORT(0x027e6ddc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027e7790, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027e77cc, &aiPostLeave);
BOTW_EXPORT(0x027e77d8, &PauseMenuPlayerRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
