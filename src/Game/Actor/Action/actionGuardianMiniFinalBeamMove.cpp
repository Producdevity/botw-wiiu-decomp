// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMiniFinalBeamMove.h"

namespace uking::action {

bool GuardianMiniFinalBeamMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104892b0u, 0x104892b4u, 0x100686f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489298u, 0x10489294u, 0x100686e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487958u, 0x10487954u, 0x100686d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100686c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100686b0u>>(type);
}

BOTW_EXPORT(0x0226fabc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0226dcc8u>);
BOTW_EXPORT(0x02270414, &GuardianMiniFinalBeamMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
