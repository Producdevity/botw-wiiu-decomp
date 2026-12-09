// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWeaponTrueFormEftCtrl.h"

namespace uking::action {

bool WeaponTrueFormEftCtrl::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aff0u, 0x1048aff4u, 0x100bc7b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bc7a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bc790u>>(type);
}

bool WeaponTrueFormEftCtrl::init_(sead::Heap* heap) { return true; }

void WeaponTrueFormEftCtrl::loadParams_() {
    getStaticParam(&mTransformKey_s, "TransformKey");
    getStaticParam(&mTrueFormKey_s, "TrueFormKey");
}

BOTW_EXPORT(0x02463c28, &WeaponTrueFormEftCtrl::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02463564, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x024635b8, &WeaponTrueFormEftCtrl::init_);
BOTW_EXPORT(0x024638e8, &WeaponTrueFormEftCtrl::loadParams_);

} // namespace uking::action
