// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyRestraintCheckBattle.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void EnemyRestraintCheckBattle::calc_() {
    auto* child = vcallGetCurrentChild();
    bool is_done = false;
    if (virtualCall<u32>(child, 0x0cu, 4u) != 0u || virtualCall<u32>(child, 0x0cu, 3u) != 0u) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x100f09e0u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 0u)
            is_done = true;
    }

    const u32 neg_one_bits = static_cast<u32>(botw::global_at<be<u32>, 0x100f098cu>());
    if (is_done) {
        const f32 interval = static_cast<f32>(static_cast<s32>(*rawPtr(mCheckInterval_s)));
        mIntervalTimer = interval;
        mIntervalDuration = interval;
        fieldAt<be<u32>>(&mIntervalSuspend, 0u) = neg_one_bits;

        const f32 rand_time = static_cast<f32>(static_cast<s32>(*rawPtr(mCheckRandTime_s)));
        mRandTimer = rand_time;
        mRandDuration = rand_time;
        fieldAt<be<u32>>(&mRandSuspend, 0u) = neg_one_bits;

        botw::abi::call<void>(0x025e1afcu, this);
        return;
    }

    auto* cur_child = vcallGetCurrentChild();
    bool can_check = false;
    if (virtualCall<u32>(cur_child, 0x0cu, 5u) != 0u) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x100f09e8u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 0u)
            can_check = true;
    }

    if (can_check) {
        if (static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) == 0u) {
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x100f0978u;
        }
        void* actor = rawPtr(mActor);
        if (actor != nullptr &&
            virtualCall<u32>(actor, 0xe8u, 0u, botw::global_ptr_at<u8, 0x104867b8u>()) != 0u &&
            *reinterpret_cast<const u8*>(rawPtr(mIsResetInterval_s)) != 0u && actor != nullptr &&
            !(static_cast<f32>(fieldAt<be<f32>>(actor, 0x9f4u)) >
              static_cast<f32>(botw::global_at<be<f32>, 0x100f09a8u>()))) {
            const f32 interval = static_cast<f32>(static_cast<s32>(*rawPtr(mCheckInterval_s)));
            mIntervalTimer = interval;
            mIntervalDuration = interval;
            fieldAt<be<u32>>(&mIntervalSuspend, 0u) = neg_one_bits;
        }
        if (botw::abi::call<u32>(0x025e1788u, this) != 0u) {
            botw::abi::call<void>(0x025e1a4cu, this);
            return;
        }
    }

    auto* target_child = vcallGetCurrentChild();
    void* target_pos = botw::abi::call<void*>(0x0294e940u, rawPtr(mActor));
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x100f09f0u));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter(ksys::act::ai::GhsPmf{0, -1, 0x025e23a8u});
    target_child->setDynamicParamImpl<0x025e2558u>(target_pos, key.ptr(), setter.ptr());
}

bool EnemyRestraintCheckBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be00u, 0x1048bdfcu, 0x100f0938u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f0928u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f0918u>>(type);
}

void EnemyRestraintCheckBattle::leave_() {}

void EnemyRestraintCheckBattle::loadParams_() {
    getStaticParam(&mCheckInterval_s, "CheckInterval");
    getStaticParam(&mCheckRandTime_s, "CheckRandTime");
    getStaticParam(&mCheckDist_s, "CheckDist");
    getStaticParam(&mCheckVmin_s, "CheckVmin");
    getStaticParam(&mCheckVmax_s, "CheckVmax");
    getStaticParam(&mCheckAngle_s, "CheckAngle");
    getStaticParam(&mIsResetInterval_s, "IsResetInterval");
}

BOTW_EXPORT(0x025e26ec, &EnemyRestraintCheckBattle::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025e1404, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025e1c64, &EnemyRestraintCheckBattle::calc_);
BOTW_EXPORT(0x025e2068, &EnemyRestraintCheckBattle::leave_);
BOTW_EXPORT(0x025e206c, &EnemyRestraintCheckBattle::loadParams_);

} // namespace uking::ai
