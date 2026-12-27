// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelRoam.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

void startIntervalTimer(void* timer_ptr, s32 min_val, s32 max_val, u32 step_bits) {
    const u32 r = botw::abi::call<u32>(0x030c499cu, globalRandom());
    const u32 span = static_cast<u32>(max_val - min_val);
    const s32 picked =
        static_cast<s32>((static_cast<u64>(r) * static_cast<u64>(span)) >> 32) + min_val;
    const f32 ft = static_cast<f32>(picked);
    fieldAt<be<f32>>(timer_ptr, 0x0u) = ft;
    fieldAt<be<f32>>(timer_ptr, 0x4u) = ft;
    fieldAt<be<u32>>(timer_ptr, 0x8u) = step_bits;
}

void startNoMoveTimer(LynelRoam* self, s32 no_move_time, u32 step_bits) {
    const f32 ft = static_cast<f32>(no_move_time);
    fieldAt<be<f32>>(self, 0x68u) = ft;
    fieldAt<be<f32>>(self, 0x6cu) = ft;
    fieldAt<be<u32>>(self, 0x70u) = step_bits;
}

void triggerRepeatAttack(LynelRoam* self) {
    botw::GuestLocal<sead::Vector3f> pos;
    botw::abi::call<void>(0x0274e8bcu, self, pos.ptr());
    botw::abi::call<void>(0x0274eb7cu, self, pos.ptr());
}

void handleCombatEnd(LynelRoam* self, s32 no_move_time, u32 step_bits, bool block_repeat) {
    startNoMoveTimer(self, no_move_time, step_bits);
    if (botw::abi::call<u32>(0x0274e5ecu, self) != 0u && !block_repeat) {
        triggerRepeatAttack(self);
        return;
    }
    botw::abi::call<void>(0x0274e8a0u, self);
}

bool tryStartMoveChild(LynelRoam* self) {
    botw::GuestLocal<sead::Vector3f> pos;
    if (botw::abi::call<u32>(0x0274d820u, self, pos.ptr()) != 0u ||
        botw::abi::call<u32>(0x0274dd78u, self, pos.ptr()) != 0u ||
        botw::abi::call<u32>(0x0274ec30u, self, pos.ptr()) != 0u) {
        botw::abi::call<void>(0x0274df9cu, self, pos.ptr());
        return true;
    }
    return false;
}

void restartFreeMove(LynelRoam* self, s32 min_free, s32 max_free, u32 step_bits, f32 f_thresh) {
    startIntervalTimer(reinterpret_cast<u8*>(self) + 0x74u, min_free, max_free, step_bits);
    if (!(static_cast<f32>(fieldAt<be<f32>>(self, 0x68u)) <= f_thresh && tryStartMoveChild(self)))
        botw::abi::call<void>(0x0274e0c8u, self);
}

} // namespace

void LynelRoam::loadParams_() {
    getStaticParam(&mFreeIntervalMin_s, "FreeIntervalMin");
    getStaticParam(&mFreeIntervalMax_s, "FreeIntervalMax");
    getStaticParam(&mFreePer_s, "FreePer");
    getStaticParam(&mMoveIntervalMin_s, "MoveIntervalMin");
    getStaticParam(&mMoveIntervalMax_s, "MoveIntervalMax");
    getStaticParam(&mNoMoveTime_s, "NoMoveTime");
    getStaticParam(&mNoSpAttackMoveTime_s, "NoSpAttackMoveTime");
    getStaticParam(&mSpAttackServiceTime_s, "SpAttackServiceTime");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mTerritory_s, "Territory");
    getStaticParam(&mTargetDistMin_s, "TargetDistMin");
    getStaticParam(&mTargetDistMax_s, "TargetDistMax");
    getStaticParam(&mSpAttackServiceDist_s, "SpAttackServiceDist");
    getStaticParam(&mSpAttackServiceAngle_s, "SpAttackServiceAngle");
    getDynamicParam(&mCentralPos_d, "CentralPos");
}

bool LynelRoam::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void LynelRoam::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const s32 no_sp_time = static_cast<s32>(*rawPtr(mNoSpAttackMoveTime_s));
    fieldAt<be<s32>>(this, 0x60u) = no_sp_time;
    fieldAt<be<s32>>(this, 0x64u) = no_sp_time;
    fieldAt<be<f32>>(this, 0x5cu) = static_cast<f32>(no_sp_time);

    const u32 step_bits = static_cast<u32>(botw::global_at<be<u32>, 0x10123bc0u>());
    startIntervalTimer(reinterpret_cast<u8*>(this) + 0x74u,
                       static_cast<s32>(*rawPtr(mFreeIntervalMin_s)),
                       static_cast<s32>(*rawPtr(mFreeIntervalMax_s)), step_bits);
    startNoMoveTimer(this, static_cast<s32>(*rawPtr(mNoMoveTime_s)), step_bits);

    botw::GuestLocal<sead::Vector3f> pos;
    if (botw::abi::call<u32>(0x0274d820u, this, pos.ptr()) == 0u &&
        botw::abi::call<u32>(0x0274dd78u, this, pos.ptr()) == 0u) {
        botw::abi::call<void>(0x0274e0c8u, this);
        return;
    }
    botw::abi::call<void>(0x0274df9cu, this, pos.ptr());
}

void LynelRoam::calc_() {
    const u32 step_bits = static_cast<u32>(botw::global_at<be<u32>, 0x10123bc0u>());
    const f32 step_val = static_cast<f32>(botw::global_at<be<f32>, 0x10123bc0u>());
    const f32 f_thresh_a8 = static_cast<f32>(botw::global_at<be<f32>, 0x10123ba8u>());

    bool block_repeat = false;
    if (botw::abi::call<u32>(0x0274e318u, this) != 0u) {
        botw::abi::call<void>(0x0379241cu, reinterpret_cast<u8*>(this) + 0x5cu, step_val);
        block_repeat = static_cast<f32>(fieldAt<be<f32>>(this, 0x5cu)) > f_thresh_a8;
    } else {
        const s32 min_val = static_cast<s32>(fieldAt<be<s32>>(this, 0x60u));
        const s32 max_val = static_cast<s32>(fieldAt<be<s32>>(this, 0x64u));
        if (min_val == max_val) {
            fieldAt<be<f32>>(this, 0x5cu) = static_cast<f32>(min_val);
        } else {
            const u32 r = botw::abi::call<u32>(0x030c499cu, globalRandom());
            const s32 picked =
                static_cast<s32>(
                    (static_cast<u64>(r) * static_cast<u64>(static_cast<u32>(max_val - min_val))) >>
                    32) +
                min_val;
            fieldAt<be<f32>>(this, 0x5cu) = static_cast<f32>(picked);
        }
    }

    const f32 f_thresh_b4 = static_cast<f32>(botw::global_at<be<f32>, 0x10123bb4u>());
    if (static_cast<f32>(fieldAt<be<f32>>(this, 0x68u)) > f_thresh_b4)
        botw::abi::call<void>(0x037924b4u, reinterpret_cast<u8*>(this) + 0x68u);
    if (static_cast<f32>(fieldAt<be<f32>>(this, 0x74u)) > f_thresh_b4)
        botw::abi::call<void>(0x037924b4u, reinterpret_cast<u8*>(this) + 0x74u);

    auto* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x10123c2cu>(""))) {
            handleCombatEnd(this, static_cast<s32>(*rawPtr(mNoMoveTime_s)), step_bits,
                            block_repeat);
        } else if (aiIsCurrentChildRaw(this, rodataStr<0x10123c34u>(""))) {
            botw::abi::call<void>(0x0274e8a0u, this);
        } else if (aiIsCurrentChildRaw(this, rodataStr<0x10123c44u>(""))) {
            restartFreeMove(this, static_cast<s32>(*rawPtr(mFreeIntervalMin_s)),
                            static_cast<s32>(*rawPtr(mFreeIntervalMax_s)), step_bits, f_thresh_b4);
        } else if (aiIsCurrentChildRaw(this, rodataStr<0x10123c3cu>(""))) {
            if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x68u)) <= f_thresh_b4 &&
                  tryStartMoveChild(this))) {
                triggerRepeatAttack(this);
            }
        } else {
            restartFreeMove(this, static_cast<s32>(*rawPtr(mFreeIntervalMin_s)),
                            static_cast<s32>(*rawPtr(mFreeIntervalMax_s)), step_bits, f_thresh_b4);
        }
    } else if (aiIsChildChangeable(child)) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x10123c2cu>(""))) {
            if (static_cast<f32>(fieldAt<be<f32>>(this, 0x8cu)) <= f_thresh_b4) {
                handleCombatEnd(this, static_cast<s32>(*rawPtr(mNoMoveTime_s)), step_bits,
                                block_repeat);
            }
        } else if (!aiIsCurrentChildRaw(this, rodataStr<0x10123c34u>("")) &&
                   !aiIsCurrentChildRaw(this, rodataStr<0x10123c44u>("")) &&
                   aiIsCurrentChildRaw(this, rodataStr<0x10123c3cu>(""))) {
            if (static_cast<f32>(fieldAt<be<f32>>(this, 0x68u)) <= f_thresh_b4 &&
                static_cast<f32>(fieldAt<be<f32>>(this, 0x80u)) <= f_thresh_b4) {
                botw::GuestLocal<sead::Vector3f> pos;
                botw::abi::call<void>(0x0274d820u, this, pos.ptr());
                botw::abi::call<void>(0x0274df9cu, this, pos.ptr());
                return;
            }
            if (static_cast<f32>(fieldAt<be<f32>>(this, 0x74u)) <= f_thresh_b4) {
                if (botw::abi::call<u32>(0x0274ee78u, this) != 0u) {
                    botw::abi::call<void>(0x0274f1b8u, this);
                    return;
                }
                botw::abi::call<void>(0x0274e834u, this);
                return;
            }
        }
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x10123c2cu>(""))) {
        botw::abi::call<void>(0x037924b4u, reinterpret_cast<u8*>(this) + 0x8cu);
        botw::abi::call<void>(0x0274f854u, this);
    }
}

void LynelRoam::leave_() {}

bool LynelRoam::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cb48u, 0x1048cb44u, 0x10123b88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10123b78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10123b68u>>(type);
}

BOTW_EXPORT(0x02750158, &LynelRoam::loadParams_);

BOTW_EXPORT(0x0274d7c4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0274d818, &LynelRoam::init_);
BOTW_EXPORT(0x0274e0d8, &LynelRoam::enter_);
BOTW_EXPORT(0x0274fa4c, &LynelRoam::calc_);
BOTW_EXPORT(0x02750154, &LynelRoam::leave_);
BOTW_EXPORT(0x02750864, &LynelRoam::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
