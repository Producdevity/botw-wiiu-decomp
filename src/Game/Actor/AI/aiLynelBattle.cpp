// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelBattle.h"

#include "Game/Actor/AI/aiBossCommon.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

u32 readOrInitNavNanBits() {
#if BOTW_GUEST_LAYOUT
    auto& initialized = botw::global_at<be<u32>, 0x10485d38u>();
    auto& nan_bits = botw::global_at<be<u32>, 0x10486b1cu>();
    if (static_cast<u32>(initialized) == 0u) {
        nan_bits = 0x7fc00000u;
        initialized = 1u;
    }
    return static_cast<u32>(nan_bits);
#else
    return 0x7fc00000u;
#endif
}

} // namespace

void LynelBattle::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mCloseBattleRepeatMax_s, "CloseBattleRepeatMax");
    getStaticParam(&mThroughAttackRepeatNum_s, "ThroughAttackRepeatNum");
    getStaticParam(&mCloseBattleStartDist_s, "CloseBattleStartDist");
    getStaticParam(&mCloseBattleStartAngle_s, "CloseBattleStartAngle");
    getStaticParam(&mHornAttackRate_s, "HornAttackRate");
    getStaticParam(&mRoarRate_s, "RoarRate");
    getStaticParam(&mBreathStartLifeRate_s, "BreathStartLifeRate");
    getStaticParam(&mRoarStartLifeRate_s, "RoarStartLifeRate");
    getStaticParam(&mBattleEndDist_s, "BattleEndDist");
    getStaticParam(&mSkipBreathRoarRate_s, "SkipBreathRoarRate");
    getStaticParam(&mRoarFlamePartsKey_s, "RoarFlamePartsKey");
    getStaticParam(&mBreathPartsKey0_s, "BreathPartsKey0");
    getStaticParam(&mBreathPartsKey1_s, "BreathPartsKey1");
    getStaticParam(&mBreathPartsKey2_s, "BreathPartsKey2");
    getAITreeVariable(&mLynelAIFlags_a, "LynelAIFlags");
}

bool LynelBattle::init_(sead::Heap* heap) { return true; }

void LynelBattle::leave_() {}

void LynelBattle::calc_() {
    auto* cur_child = vcallGetCurrentChild();
    const f32 dist_threshold = static_cast<f32>(botw::global_at<be<f32>, 0x10121614u>());

    if (aiIsChildFinished(cur_child) || aiIsChildFailed(cur_child)) {
        s32 through_flag = 0;
        if (aiIsChildFailed(cur_child) && aiIsCurrentChildRaw(this, rodataStr<0x1012165cu>(""))) {
            through_flag = 1;
            mThroughAttackRepeatCount = static_cast<s32>(*rawPtr(mThroughAttackRepeatNum_s));
        }

        void* actor = rawPtr(mActor);
        const void* target_pos = botw::abi::call<const void*>(0x0294e940u, actor);
        if (botw::abi::call<u32>(0x02b6733cu, actor, target_pos, dist_threshold) == 0u) {
            if (botw::abi::call<u32>(0x0273d70cu, this) != 0u) {
                aiChangeChildRaw(this, rodataStr<0x10121638u>(""), nullptr);
                return;
            }
            setFailed();
            return;
        }

        if (botw::abi::call<u32>(0x0273d88cu, this) != 0u) {
            setFailed();
            return;
        }
        if (botw::abi::call<u32>(0x0273d1d0u, this) != 0u)
            return;
        if (botw::abi::call<u32>(0x02b67270u, rawPtr(mActor)) == 0u) {
            setFailed();
            return;
        }

        bool do_backstep = false;
        if (botw::abi::call<u32>(0x0273d2a4u, this) != 0u &&
            botw::abi::call<u32>(0x0273d394u, this) != 0u &&
            botw::abi::call<u32>(0x0273d934u, this) == 0u) {
            const s32 repeat_max = static_cast<s32>(*rawPtr(mCloseBattleRepeatMax_s));
            if (repeat_max < 1 || static_cast<s32>(mCloseBattleRepeatCount) < repeat_max) {
                if (!aiIsCurrentChildRaw(this, rodataStr<0x1012166cu>("")) ||
                    !aiIsChildFailed(cur_child)) {
                    const u32 nan_bits = readOrInitNavNanBits();
                    botw::GuestLocal<sead::Vector3f> pos_nan;
                    fieldAt<be<u32>>(pos_nan.ptr(), 0x0u) = nan_bits;
                    fieldAt<be<u32>>(pos_nan.ptr(), 0x4u) = nan_bits;
                    fieldAt<be<u32>>(pos_nan.ptr(), 0x8u) = nan_bits;
                    void* cur_actor = rawPtr(mActor);
                    const void* cur_target_pos =
                        botw::abi::call<const void*>(0x0294e940u, cur_actor);
                    const f32 reach = botw::abi::call<f32>(0x02b6bce4u, rawPtr(mActor),
                                                           static_cast<s32>(*rawPtr(mWeaponIdx_s)));
                    if (botw::abi::call<u32>(0x02b67f54u, cur_actor, pos_nan.ptr(), cur_target_pos,
                                             0u, 0xffffffffu, reach) != 0u) {
                        do_backstep = true;
                    }
                }
            }
        }

        if (do_backstep) {
            botw::abi::call<void>(0x0273d540u, this);
            return;
        }

        mCloseBattleRepeatCount = 0;
        if (through_flag != 0) {
            void* cur_actor = rawPtr(mActor);
            const void* cur_target_pos = botw::abi::call<const void*>(0x0294e940u, cur_actor);
            if (botw::abi::call<u32>(0x02b66eecu, cur_actor, cur_target_pos, 0u, 0xffffffffu) ==
                0u) {
                setFailed();
                return;
            }
        }
        virtualCall<void>(this, 0x0cu, 33u, through_flag);
        return;
    }

    if (aiIsChildChangeable(cur_child) && !aiIsCurrentChildRaw(this, rodataStr<0x1012166cu>(""))) {
        const void* pos = botw::abi::call<const void*>(0x0294e940u, rawPtr(mActor));
        if (botw::abi::call<u32>(0x02b671f8u, pos, dist_threshold) == 0u) {
            if (botw::abi::call<u32>(0x0273d70cu, this) != 0u) {
                aiChangeChildRaw(this, rodataStr<0x10121638u>(""), nullptr);
                return;
            }
            setFailed();
            return;
        }
    }

    auto* target_child = vcallGetCurrentChild();
    const auto* target_pos = botw::abi::call<const sead::Vector3f*>(0x0294e940u, rawPtr(mActor));
    boss::propagateVec3Param<0x10121644u, 0x0273ec9cu, 0x0273ee5cu>(target_child, "", target_pos);

    auto* linked_child = vcallGetCurrentChild();
    const auto* linked_pos = botw::abi::call<const sead::Vector3f*>(0x0294eb44u, rawPtr(mActor));
    boss::propagateVec3Param<0x10121650u, 0x0273ec9cu, 0x0273ee5cu>(linked_child, "", linked_pos);
}

bool LynelBattle::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b73cu, 0x1048b740u, 0x101215b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101215a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10121590u>>(type);
}

BOTW_EXPORT(0x0273da78, &LynelBattle::calc_);
BOTW_EXPORT(0x0273e07c, &LynelBattle::loadParams_);

BOTW_EXPORT(0x0273ca60, &LynelBattle::init_);
BOTW_EXPORT(0x0273e078, &LynelBattle::leave_);
BOTW_EXPORT(0x0273efa8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0273eff0, &LynelBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
