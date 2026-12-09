#include "Game/Actor/AI/aiPlayerClimb.h"

namespace uking::ai {

bool PlayerClimb::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool PlayerClimb::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901f4u, 0x1049119cu, 0x101deb18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101deb08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101deaf8u>>(type);
}

BOTW_EXPORT(0x02d01c9c, (&constructAiZero<PlayerClimb, kAiCtor, 0x101debf0u>));
BOTW_EXPORT(0x02d01e38, &PlayerClimb::isChangeable);
BOTW_EXPORT(0x02d02fcc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02d03008, &aiPostLeave);
BOTW_EXPORT(0x02d03014, &PlayerClimb::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d030d0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
