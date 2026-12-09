// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkNoWeaponAttackDirectParam.h"

namespace uking::action {

bool ForkNoWeaponAttackDirectParam::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ca8u, 0x10488cacu, 0x10057398u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488c98u, 0x10488c9cu, 0x10057388u>,
        sead::RuntimeTypeInfo::TypeNode<0x104889c8u, 0x104889ccu, 0x10057378u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488978u, 0x1048897cu, 0x10057368u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10057358u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10057348u>>(type);
}

BOTW_EXPORT(0x02218168, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0221688cu>);
BOTW_EXPORT(0x02218408, &ForkNoWeaponAttackDirectParam::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
