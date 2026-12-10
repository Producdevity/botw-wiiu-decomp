// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWeaponTrueFormEftCtrl.h"

#include "Game/Actor/Action/actionCommon.h"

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

void WeaponTrueFormEftCtrl::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 res_1 = botw::abi::call<u32>(0x024635c0u, this);
    if (res_1 != 0) {
        botw::abi::call<void>(0x0383ec68u, detail::ptrOf(mActor), 0x1cu, 1u, 0u);
        mFlags.set(Flag_Changeable);
        return;
    }
    u32 res_3 = botw::abi::call<u32>(0x030ea2f4u, this);
    if (res_3 != 0) {
        detail::vcallAt<void>(&mTrueFormKey_s, 0x4, 0x1c);
        botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x0383ec68u, detail::ptrOf(mActor), 0x1cu, 1u, 0u);
        mFlags.set(Flag_Changeable);
        return;
    } else {
        detail::vcallAt<void>(&mTransformKey_s, 0x4, 0x1c);
        botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor));
        detail::vcallAt<void>(&mTrueFormKey_s, 0x4, 0x1c);
        botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x0383ec68u, detail::ptrOf(mActor), 0x1cu, 1u, 0u);
        mFlags.set(Flag_Changeable);
        return;
    }
}

BOTW_EXPORT(0x02463688, &WeaponTrueFormEftCtrl::enter_);
BOTW_EXPORT(0x02463c28, &WeaponTrueFormEftCtrl::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02463564, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x024635b8, &WeaponTrueFormEftCtrl::init_);
BOTW_EXPORT(0x024638e8, &WeaponTrueFormEftCtrl::loadParams_);

} // namespace uking::action
