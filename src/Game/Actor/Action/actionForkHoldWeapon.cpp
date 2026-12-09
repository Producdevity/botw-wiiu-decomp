// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkHoldWeapon.h"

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

BOTW_EXPORT(0x0220d908, &constructAction<ForkHoldWeapon, 0x10054680u>);
BOTW_EXPORT(0x0220d994, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0220da64, &ForkHoldWeapon::loadParams_);
BOTW_EXPORT(0x0220dbec, &ForkHoldWeapon::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
