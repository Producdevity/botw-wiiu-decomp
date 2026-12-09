// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkLynelDrawWeapon.h"

namespace uking::action {

bool ForkLynelDrawWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488c08u, 0x10488c0cu, 0x10055900u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100558f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100558e0u>>(type);
}

bool ForkLynelDrawWeapon::init_(sead::Heap* heap) { return true; }

void ForkLynelDrawWeapon::leave_() {}

void ForkLynelDrawWeapon::loadParams_() {
    getStaticParam(&mWeaponIdx0_s, "WeaponIdx0");
    getStaticParam(&mWeaponIdx1_s, "WeaponIdx1");
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getStaticParam(&mASWeaponIdx_s, "ASWeaponIdx");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x022126e0, &ForkLynelDrawWeapon::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022120f0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02212144, &ForkLynelDrawWeapon::init_);
BOTW_EXPORT(0x02212320, &ForkLynelDrawWeapon::leave_);
BOTW_EXPORT(0x02212324, &ForkLynelDrawWeapon::loadParams_);

} // namespace uking::action
