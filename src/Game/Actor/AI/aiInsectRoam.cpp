#include "Game/Actor/AI/aiInsectRoam.h"

namespace uking::ai {

bool InsectRoam::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c6e0u, 0x1048c6dcu, 0x10113c18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10113c08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10113bf8u>>(type);
}

BOTW_EXPORT(0x026d325c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026d41a8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026d41e4, &aiPostLeave);
BOTW_EXPORT(0x026d41f0, &InsectRoam::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
