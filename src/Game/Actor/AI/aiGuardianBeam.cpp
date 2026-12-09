#include "Game/Actor/AI/aiGuardianBeam.h"

namespace uking::ai {

bool GuardianBeam::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c34cu, 0x1048c350u, 0x101066d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101066c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101066b8u>>(type);
}

BOTW_EXPORT(0x02675820, (&constructAiZero<GuardianBeam, kAiCtor, 0x1010679cu>));
BOTW_EXPORT(0x02675894, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0267643c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02676478, &aiPostLeave);
BOTW_EXPORT(0x02676484, &GuardianBeam::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
