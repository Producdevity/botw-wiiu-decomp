// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkWeaponAttackWithAtkBody.h"

namespace uking::action {

bool ForkWeaponAttackWithAtkBody::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488e8cu, 0x10488e90u, 0x1005bbc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488e84u, 0x10488e88u, 0x1005bbb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488e7cu, 0x10488e80u, 0x1005bba8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488978u, 0x1048897cu, 0x1005bb98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005bb88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005bb78u>>(type);
}

BOTW_EXPORT(0x0222903c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02228630u>);
BOTW_EXPORT(0x0222952c, &ForkWeaponAttackWithAtkBody::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
