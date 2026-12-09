// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStoneBall_BRoot.h"

namespace uking::ai {

bool StoneBall_BRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dcb0u, 0x1048dcacu, 0x1015f440u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015f430u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015f420u>>(type);
}

void StoneBall_BRoot::enter_(ksys::act::ai::InlineParamPack* params) {}

void StoneBall_BRoot::leave_() {}

void StoneBall_BRoot::loadParams_() {
    getStaticParam(&mWeaponImpulseAmplifyPower_s, "WeaponImpulseAmplifyPower");
    getStaticParam(&mBombImpulseAmplifyPower_s, "BombImpulseAmplifyPower");
    getStaticParam(&mDoubleBombImpulseAmplifyPower_s, "DoubleBombImpulseAmplifyPower");
}

BOTW_EXPORT(0x0290091c, &StoneBall_BRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028fffac, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x029000d8, &StoneBall_BRoot::enter_);
BOTW_EXPORT(0x02900104, &StoneBall_BRoot::leave_);
BOTW_EXPORT(0x02900108, &StoneBall_BRoot::loadParams_);

} // namespace uking::ai
