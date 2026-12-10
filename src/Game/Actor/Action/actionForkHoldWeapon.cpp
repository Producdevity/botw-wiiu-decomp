// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkHoldWeapon.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForkHoldWeapon::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
}

bool ForkHoldWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488b80u, 0x10488b84u, 0x10054648u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10054638u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10054628u>>(type);
}

void ForkHoldWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

void ForkHoldWeapon::calc_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mTargetBone_s), 0x0);
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mSeqBank_s), 0x0);
    u32 res_3 = botw::abi::call<u32>(0x02953498u, detail::ptrOf(mActor), 0x54u, 0u, val_1, val_2);
    if (res_3 == 0) {
        return;
    }
    u32 val_4 = detail::readField<u32>(detail::ptrOf(mWeaponIdx_s), 0x0);
    botw::abi::call<void>(0x02950cacu, detail::ptrOf(mActor), val_4);
}

BOTW_EXPORT(0x0220d9f0, &ForkHoldWeapon::enter_);
BOTW_EXPORT(0x0220da00, &ForkHoldWeapon::calc_);
BOTW_EXPORT(0x0220d908, &constructAction<ForkHoldWeapon, 0x10054680u>);
BOTW_EXPORT(0x0220d994, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0220da64, &ForkHoldWeapon::loadParams_);
BOTW_EXPORT(0x0220dbec, &ForkHoldWeapon::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
