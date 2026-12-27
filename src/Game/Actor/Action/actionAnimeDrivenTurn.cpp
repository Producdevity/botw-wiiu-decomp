// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimeDrivenTurn.h"

#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

struct TurnMatrix34f {
    be<f32> m[3][4];
};
BOTW_CHECK_SIZE(TurnMatrix34f, 0x30);

void computeTurnAngleAndSign(void* ctrl, const sead::Vector3f* target_pos, f32& out_angle,
                             f32& out_sign) {
    botw::GuestLocal<sead::Vector3f> pos{};
    botw::abi::call<void>(0x0344c0b8u, ctrl, pos.ptr());

    const void* front = detail::fieldPtr(ctrl, 0x34);
    f32 dx = static_cast<f32>(target_pos->x) - static_cast<f32>(pos->x);
    f32 dy = 0.0f;
    f32 dz = static_cast<f32>(target_pos->z) - static_cast<f32>(pos->z);
    const f32 len_sq = std::fmaf(dx, dx, dz * dz);
    if (len_sq > 0.0f) {
        const f32 inv = detail::rsqrtFast(len_sq);
        dx *= inv;
        dy *= inv;
        dz *= inv;
    }

    if (std::isnan(dx) || std::isnan(dy) || std::isnan(dz) ||
        (dx == 0.0f && dy == 0.0f && dz == 0.0f)) {
        dx = detail::readField<f32>(front, 0x0);
        dy = detail::readField<f32>(front, 0x4);
        dz = detail::readField<f32>(front, 0x8);
    }

    const f32 fx = detail::readField<f32>(front, 0x0);
    const f32 fy = detail::readField<f32>(front, 0x4);
    const f32 fz = detail::readField<f32>(front, 0x8);
    f32 dot = std::fmaf(fz, dz, fx * dx + fy * dy);
    if (dot < -1.0f)
        dot = -1.0f;
    else if (dot > 1.0f)
        dot = 1.0f;

    out_angle = botw::abi::call<f32>(0x0200113cu, dot);
    const f32 cross_y = std::fmaf(fx, dz, -(fz * dx));
    out_sign = cross_y >= 0.0f ? 1.0f : -1.0f;
}

} // namespace

void AnimeDrivenTurn::loadParams_() {
    getStaticParam(&mAllowChangeableFrame_s, "AllowChangeableFrame");
    getStaticParam(&mAnimPlayRate_s, "AnimPlayRate");
    getStaticParam(&mFinishAngleRange_s, "FinishAngleRange");
    getStaticParam(&mRotateAngleMax_s, "RotateAngleMax");
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mIsAllowAnimeDrivenNoChangeAS_s, "IsAllowAnimeDrivenNoChangeAS");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool AnimeDrivenTurn::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void AnimeDrivenTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    void* as_comp = detail::readPtr(actor, 0x394);
    void* ctrl = botw::abi::call<void*>(0x037966a8u, actor);
    if (as_comp == nullptr || ctrl == nullptr) {
        setFailed();
        return;
    }

    botw::GuestLocal<TurnMatrix34f> mtx{};
    botw::abi::call<void>(0x0344e6bcu, ctrl, mtx.ptr());
    botw::GuestLocal<sead::Vector3f> forward{};
    forward->x = mtx->m[0][2];
    forward->y = mtx->m[1][2];
    forward->z = mtx->m[2][2];
    botw::abi::call<void>(0x0344a29cu, ctrl, forward.ptr());

    f32 angle = 0.0f;
    f32 sign = 0.0f;
    computeTurnAngleAndSign(ctrl, detail::ptrOf(mTargetPos_d), angle, sign);

    const f32 max_rot = static_cast<f32>(*mRotateAngleMax_s);
    const f32 finish_range = static_cast<f32>(*mFinishAngleRange_s);
    if (angle < 0.0f) {
        angle = 0.0f;
        if (!(angle > finish_range)) {
            if (angle > max_rot)
                angle = max_rot;
            if (!(angle > finish_range)) {
                setFinished();
                return;
            }
        }
    } else {
        if (angle > max_rot)
            angle = max_rot;
        if (!(angle > finish_range)) {
            setFinished();
            return;
        }
    }

    const f32 signed_angle = angle * sign;
    botw::abi::call<void>(0x03713060u, as_comp, 1u, 0u, 0.0f);
    botw::abi::call<void>(0x03713060u, as_comp, 2u, 0u, 0.0f);
    botw::abi::call<void>(0x03713060u, as_comp, 9u, 0u,
                          -(signed_angle * detail::readGlobal<f32>(0x1000a734u)));

    mIsReachedFinishAngle = 0u;
    const s32 allow_frame = static_cast<s32>(*mAllowChangeableFrame_s);
    if (allow_frame < 0) {
        const f32 f = static_cast<f32>(allow_frame);
        mTimerValue = f;
        mTimerPrev = f;
        mTimerReset = 0.0f;
    } else {
        const f32 f = static_cast<f32>(allow_frame) + 0.5f;
        mTimerValue = f;
        mTimerPrev = f;
        mTimerReset = -1.0f;
        if (f < 1.0f)
            mFlags.set(Flag_Changeable);
    }

    if (static_cast<u8>(mASKeyName_s.cstr()[0]) == detail::readGlobal<u8>(0x10263a00u)) {
        setFailed();
        return;
    }

    if (detail::readField<u8>(detail::ptrOf(mIsIgnoreSameAS_s), 0x0) != 0u) {
        auto* cur_as = botw::abi::call<sead::SafeString*>(0x0370e458u, as_comp, 0u, 0u);
        if (cur_as->isEqual(mASKeyName_s))
            return;
    }

    botw::abi::call<void>(0x0370dcf8u, as_comp, &mASKeyName_s, 0u, 0u, 1u, -1.0f, -1.0f);
    if (detail::readPtr(actor, 0x330) != nullptr)
        botw::abi::call<void>(0x0370e85cu, detail::readPtr(actor, 0x394), &mTargetBone_s);
}

void AnimeDrivenTurn::calc_() {
    void* actor = detail::ptrOf(mActor);
    void* as_comp = detail::readPtr(actor, 0x394);
    void* ctrl = botw::abi::call<void*>(0x037966a8u, actor);
    if (as_comp == nullptr || ctrl == nullptr) {
        setFailed();
        return;
    }

    detail::vcallAt<void>(this, 0x0c, 0x104);
    auto* cur_as = botw::abi::call<sead::SafeString*>(0x0370e458u, as_comp, 0u, 0u);
    if (mASKeyName_s.isEqual(*cur_as)) {
        if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u)
            setFinished();
    }

    if (detail::vcallAt<bool>(this, 0x0c, 0x2c) || detail::vcallAt<bool>(this, 0x0c, 0x24)) {
        botw::abi::call<void>(0x0330970cu, as_comp, ctrl, 1.0f);
        return;
    }

    f32 angle = 0.0f;
    f32 sign = 0.0f;
    computeTurnAngleAndSign(ctrl, detail::ptrOf(mTargetPos_d), angle, sign);

    const f32 max_rot = static_cast<f32>(*mRotateAngleMax_s);
    const f32 finish_range = static_cast<f32>(*mFinishAngleRange_s);
    f32 step = angle;
    if (angle < 0.0f)
        step = 0.0f;
    else if (angle > max_rot)
        step = max_rot;
    const f32 signed_step = step * sign;

    botw::GuestLocal<sead::SafeString> key{};
#if BOTW_GUEST_LAYOUT
    std::memcpy(key.ptr(), detail::globalPtr(0x1000a6e8u), sizeof(sead::SafeString));
#endif
    if (botw::abi::call<u32>(0x0370f324u, as_comp, 22u, 0u, 0u, 0u, key.ptr(), 1u) != 0u) {
        if (detail::readField<u8>(detail::ptrOf(mIsAllowAnimeDrivenNoChangeAS_s), 0x0) != 0u)
            botw::abi::call<void>(0x0330970cu, as_comp, ctrl, 1.0f);
        if (!(angle > finish_range))
            mIsReachedFinishAngle = 1u;
        return;
    }

    if (angle > finish_range && mIsReachedFinishAngle == 0u) {
        botw::abi::call<void>(0x03713060u, as_comp, 1u, 0u, 0.0f);
        botw::abi::call<void>(0x03713060u, as_comp, 2u, 0u, 0.0f);
        botw::abi::call<void>(0x03713060u, as_comp, 9u, 0u,
                              -(signed_step * detail::readGlobal<f32>(0x1000a734u)));
        botw::abi::call<void>(0x0330970cu, as_comp, ctrl, 1.0f);
        return;
    }

    botw::abi::call<void>(0x0330970cu, as_comp, ctrl, 1.0f);
    mIsReachedFinishAngle = 0u;
    setFinished();
}

void AnimeDrivenTurn::leave_() {}

bool AnimeDrivenTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486d50u, 0x10486d4cu, 0x1000a710u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000a700u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000a6f0u>>(type);
}

BOTW_EXPORT(0x020672cc, &AnimeDrivenTurn::loadParams_);

BOTW_EXPORT(0x0206671c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02066770, &AnimeDrivenTurn::init_);
BOTW_EXPORT(0x02066778, &AnimeDrivenTurn::enter_);
BOTW_EXPORT(0x02066cd4, &AnimeDrivenTurn::calc_);
BOTW_EXPORT(0x020672c8, &AnimeDrivenTurn::leave_);
BOTW_EXPORT(0x02067838, &AnimeDrivenTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
