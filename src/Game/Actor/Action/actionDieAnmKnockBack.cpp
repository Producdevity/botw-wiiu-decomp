// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDieAnmKnockBack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool DieAnmKnockBack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487ee0u, 0x10487ee4u, 0x10031e48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487528u, 0x1048752cu, 0x10031e38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487520u, 0x10487524u, 0x10031e28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10031e18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10031e08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10031df8u>>(type);
}

void DieAnmKnockBack::loadParams_() {
    botw::abi::call<void>(0x022c4d7cu, this);
    getStaticParam(&mWeaponDropSpeedY_s, "WeaponDropSpeedY");
    getStaticParam(&mIsDropWeapon_s, "IsDropWeapon");
    getStaticParam(&mASName_s, "ASName");
}

void DieAnmKnockBack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022c539cu, this);
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0x64);
    botw::abi::call<void>(0x037946f0u, this, val_1, 0u, 0u, 0u, -1.0f);
    botw::abi::call<void>(0x02b62e04u, detail::ptrOf(mActor));
    u8 val_2 = detail::readField<u8>(detail::ptrOf(mIsDropWeapon_s), 0x0);
    if (val_2 == 0) {
        return;
    }
    botw::abi::call<void>(0x021606a0u, this);
}

void DieAnmKnockBack::calc_() {
    botw::abi::call<void>(0x022c53a0u, this);
    u32 res_1 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_1 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x02160714, &DieAnmKnockBack::enter_);
BOTW_EXPORT(0x02160794, &DieAnmKnockBack::calc_);
BOTW_EXPORT(0x021607e4, &DieAnmKnockBack::loadParams_);
BOTW_EXPORT(0x02160988, &DieAnmKnockBack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
