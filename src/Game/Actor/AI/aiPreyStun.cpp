#include "Game/Actor/AI/aiPreyStun.h"

namespace uking::ai {

bool PreyStun::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d0u, 0x1048d0d4u, 0x10139d00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10139cf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10139ce0u>>(type);
}

BOTW_EXPORT(0x027fe06c, (&constructAiZero<PreyStun, kAiCtor, 0x10139da4u>));
BOTW_EXPORT(0x027fe104, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027fe6b8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027fe6f4, &aiPostLeave);
BOTW_EXPORT(0x027fe700, &PreyStun::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
