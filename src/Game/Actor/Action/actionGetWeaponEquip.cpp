// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGetWeaponEquip.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GetWeaponEquip::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104890b0u, 0x104890b4u, 0x100632a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489048u, 0x1048904cu, 0x10063298u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10063288u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10063278u>>(type);
}

BOTW_EXPORT(0x0225778c, &GetWeaponEquip::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0225788c, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02257584, &constructActionWithPad<GetWeaponEquip, 0x100632e0u, 0x02253254u, 0x0u>);

} // namespace uking::action
