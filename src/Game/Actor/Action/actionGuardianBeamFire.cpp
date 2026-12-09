// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianBeamFire.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GuardianBeamFire::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489298u, 0x10489294u, 0x10068150u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487958u, 0x10487954u, 0x10068140u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10068130u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10068120u>>(type);
}

BOTW_EXPORT(0x0226dcc8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021108f0u>);
BOTW_EXPORT(0x0226e228, &GuardianBeamFire::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0226dc58, &constructActionWithPad<GuardianBeamFire, 0x10068188u, 0x02110818u, 0x34u>);

} // namespace uking::action
