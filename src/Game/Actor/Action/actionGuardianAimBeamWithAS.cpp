// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianAimBeamWithAS.h"

namespace uking::action {

bool GuardianAimBeamWithAS::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048927cu, 0x10489280u, 0x10067f50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489274u, 0x10489278u, 0x10067f40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10067f30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10067f20u>>(type);
}

BOTW_EXPORT(0x0226d7dc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0226cf70u>);
BOTW_EXPORT(0x0226dabc, &GuardianAimBeamWithAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
