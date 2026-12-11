// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLandHumEnemyFindBait.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "botw/globals.h"
#include <cstring>

namespace uking::ai {

void LandHumEnemyFindBait::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0277e918u, this, params);
    mWaitMin6C = 10;
    mWaitMax70 = 45;
    const u32 randVal =
        botw::abi::call<u32>(0x030c499cu, rawPtr(botw::global_at<gptr<void>, 0x1046c948u>()));
    const s32 frames = static_cast<s32>(((static_cast<u64>(randVal) * 35u) >> 32) + 10u);
    mWaitTimer68 = static_cast<f32>(frames);

    u8 isNotice = 0u;
    std::memcpy(&isNotice, rawPtr(mIsNotice_d), 1);
    if (isNotice != 0u)
        botw::abi::call<void>(0x026f354cu, this);
    else
        vcallSelf<void, 0x12cu>(this);
}

void LandHumEnemyFindBait::loadParams_() {
    botw::abi::call<void>(0x0277eed4u, this); // base::loadParams_
    getStaticParam(&mRepathTime_s, "RepathTime");
    getDynamicParam(&mTargetBait_d, "TargetBait");
    getDynamicParam(&mIsNotice_d, "IsNotice");
    getStaticParam(&mIsDropWeapon_s, "IsDropWeapon");
    getStaticParam(&mIsValidForceNeck_s, "IsValidForceNeck");
}

bool LandHumEnemyFindBait::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool LandHumEnemyFindBait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c838u, 0x1048c834u, 0x10119400u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bc40u, 0x1048bc44u, 0x101193f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101193e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101193d0u>>(type);
}

BOTW_EXPORT(0x026f3744, &LandHumEnemyFindBait::enter_);
BOTW_EXPORT(0x026f4aa4, &LandHumEnemyFindBait::loadParams_);

BOTW_EXPORT(0x026f3510, &LandHumEnemyFindBait::isChangeable);
BOTW_EXPORT(0x026f64b4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026f6500, &LandHumEnemyFindBait::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
