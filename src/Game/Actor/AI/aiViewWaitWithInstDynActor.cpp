#include "Game/Actor/AI/aiViewWaitWithInstDynActor.h"

namespace uking::ai {

bool ViewWaitWithInstDynActor::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool ViewWaitWithInstDynActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e178u, 0x1048e17cu, 0x1016ebc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c4fcu, 0x1048c500u, 0x1016ebb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016eba8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016eb98u>>(type);
}

BOTW_EXPORT(0x029630d0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x029634f8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02963534, &aiPostLeave);
BOTW_EXPORT(0x02963540, &ViewWaitWithInstDynActor::isChangeable);
BOTW_EXPORT(0x0296362c, &ViewWaitWithInstDynActor::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
