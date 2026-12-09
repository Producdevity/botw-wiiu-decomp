// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkDrawWeapon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForkDrawWeapon::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
}

bool ForkDrawWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488a10u, 0x10488a14u, 0x100506ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100506bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100506acu>>(type);
}

BOTW_EXPORT(0x021fc374, &constructAction<ForkDrawWeapon, 0x10050704u>);
BOTW_EXPORT(0x021fc400, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021fc4d0, &ForkDrawWeapon::loadParams_);
BOTW_EXPORT(0x021fc658, &ForkDrawWeapon::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
