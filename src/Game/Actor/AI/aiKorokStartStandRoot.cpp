#include "Game/Actor/AI/aiKorokStartStandRoot.h"

namespace uking::ai {

bool KorokStartStandRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c80cu, 0x1048c810u, 0x10118d84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10118d74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10118d64u>>(type);
}

BOTW_EXPORT(0x026eff68, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026f00d4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026f0110, &aiPostLeave);
BOTW_EXPORT(0x026f011c, &KorokStartStandRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
