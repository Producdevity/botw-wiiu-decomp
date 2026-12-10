// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkDrawWeaponAtEnter.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForkDrawWeaponAtEnter::loadParams_() { getStaticParam(&mWeaponIdx_s, "WeaponIdx"); }

bool ForkDrawWeaponAtEnter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488a18u, 0x10488a1cu, 0x10050824u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10050814u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10050804u>>(type);
}

void ForkDrawWeaponAtEnter::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mWeaponIdx_s), 0x0);
    botw::abi::tail_call<void>(0x02950b50u, detail::ptrOf(mActor), val_2);
}

BOTW_EXPORT(0x021fc7dc, &ForkDrawWeaponAtEnter::enter_);
BOTW_EXPORT(0x021fc714, &constructAction<ForkDrawWeaponAtEnter, 0x10050848u>);
BOTW_EXPORT(0x021fc780, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021fc804, &ForkDrawWeaponAtEnter::loadParams_);
BOTW_EXPORT(0x021fc938, &ForkDrawWeaponAtEnter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
