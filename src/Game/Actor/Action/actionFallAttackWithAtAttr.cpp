// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFallAttackWithAtAttr.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void FallAttackWithAtAttr::loadParams_() {
    botw::abi::call<void>(0x021cffb4u, this); // base::loadParams_
    getStaticParam(&mAtAttr_s, "AtAttr");
    getStaticParam(&mAtAttrNoWeapon_s, "AtAttrNoWeapon");
}

bool FallAttackWithAtAttr::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486f24u, 0x10486f28u, 0x1000da14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486f1cu, 0x10486f20u, 0x1000da04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000d9f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000d9e4u>>(type);
}

BOTW_EXPORT(0x0207a758, &FallAttackWithAtAttr::loadParams_);

BOTW_EXPORT(0x0207a6f4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021cf834u>);
BOTW_EXPORT(0x0207a8a8, &FallAttackWithAtAttr::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0207a684,
            &constructActionWithPad<FallAttackWithAtAttr, 0x1000da44u, 0x021cf6f8u, 0x38u>);

} // namespace uking::action
