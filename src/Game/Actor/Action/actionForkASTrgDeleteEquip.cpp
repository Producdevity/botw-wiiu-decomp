// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASTrgDeleteEquip.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkASTrgDeleteEquip::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104888c4u, 0x104888c8u, 0x1004d758u>,
        sead::RuntimeTypeInfo::TypeNode<0x104888b4u, 0x104888b8u, 0x1004d748u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004d738u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004d728u>>(type);
}

void ForkASTrgDeleteEquip::loadParams_() {
    botw::abi::call<void>(0x021ec8dcu, this);
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
}

BOTW_EXPORT(0x021ece90, &ForkASTrgDeleteEquip::loadParams_);
BOTW_EXPORT(0x021ece3c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021ec7f0u>);
BOTW_EXPORT(0x021ed1e8, &ForkASTrgDeleteEquip::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021ecdd0,
            &constructActionWithPad<ForkASTrgDeleteEquip, 0x1004d788u, 0x021ec78cu, 0x0u>);

} // namespace uking::action
