#include "Game/Actor/AI/aiEnemyRangeKeepSwimMove.h"
#include "Game/Actor/AI/aiGuest.h"
#include "botw/globals.h"

namespace uking::ai {

void EnemyRangeKeepSwimMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const u32 randVal =
        botw::abi::call<u32>(0x030c499cu, rawPtr(botw::global_at<gptr<void>, 0x1046c948u>()));
    const f32 baseTimer =
        static_cast<f32>(static_cast<s32>(((static_cast<u64>(randVal) * 12u) >> 32) + 8u));
    mTimer4C = baseTimer;
    mTimerMax50 = baseTimer;
    mTimerStep54 = -1.0f;

    if (botw::abi::call<s32>(0x025dc62cu, this) != 0) {
        botw::abi::call<void>(0x025dc758u, this);
    } else if (botw::abi::call<s32>(0x025dc808u, this) != 0 &&
               botw::abi::call<s32>(0x025dc934u, this) == 0) {
        botw::abi::call<void>(0x025dcbd8u, this);
    } else if (const u32 dir = botw::abi::call<u32>(0x025dbfc4u, this); dir != 0u) {
        botw::abi::call<void>(0x025dcc88u, this, dir);
    } else {
        botw::abi::call<void>(0x025dcd70u, this);
    }

    const f32 subTimer = static_cast<f32>(static_cast<s32>(*mInterval_s));
    mSubTimer58 = subTimer;
    mSubTimerMax5C = subTimer;
    mSubTimerStep60 = -1.0f;
}

bool EnemyRangeKeepSwimMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bdf0u, 0x1048bdecu, 0x100f0114u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f0104u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f00f4u>>(type);
}

BOTW_EXPORT(0x025dce20, &EnemyRangeKeepSwimMove::enter_);
BOTW_EXPORT(0x025ddf34, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025ddf70, &aiPostLeave);
BOTW_EXPORT(0x025ddf7c, &EnemyRangeKeepSwimMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025de038, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
