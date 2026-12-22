// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordMove.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

struct Matrix34Buf {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(Matrix34Buf, 0x30);

void normalizeVec3(sead::Vector3f& v) {
    const f32 x = static_cast<f32>(v.x);
    const f32 y = static_cast<f32>(v.y);
    const f32 z = static_cast<f32>(v.z);
    const f32 len_sq = std::fmaf(z, z, std::fmaf(x, x, y * y));
    if (len_sq > 0.0f) {
        const f32 inv = detail::rsqrtFast(len_sq);
        v.x = x * inv;
        v.y = y * inv;
        v.z = z * inv;
    }
}

} // namespace

SiteBossSwordMove* SiteBossSwordMove::construct(SiteBossSwordMove* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<SiteBossSwordMove*>(detail::allocObject(0x90u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x100a5990u);
    for (s32 off = 0x10; off <= 0x34; off += 4)
        detail::writeField<u32>(self, off, 0u);
    const u32 init_val = detail::readGlobal<u32>(0x100a58c4u);
    for (s32 off = 0x38; off <= 0x58; off += 4)
        detail::writeField<u32>(self, off, init_val);
    detail::writeField<u8>(self, 0x5c, 0u);
    return self;
}

void SiteBossSwordMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (!body) {
        detail::setFailed(this);
        return;
    }

    {
        botw::GuestLocal<be<u32>> mask(4u);
        botw::abi::call<void>(0x0344ba94u, body, mask.ptr());
    }
    {
        botw::GuestLocal<be<u32>> mask(13u);
        botw::abi::call<void>(0x0344ba94u, body, mask.ptr());
    }
    {
        botw::GuestLocal<be<u32>> mask(0u);
        botw::abi::call<void>(0x0344ba94u, body, mask.ptr());
    }
    {
        botw::GuestLocal<be<u32>> mask(2u);
        botw::abi::call<void>(0x0344ba94u, body, mask.ptr());
    }
    botw::abi::call<void>(0x03448a68u, body, 0u);
    botw::abi::call<void>(0x0344e9e0u, body, 0u);

    void* actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> fwd{};
    fwd->x = detail::readField<f32>(actor, 0x200);
    fwd->y = 0.0f;
    fwd->z = detail::readField<f32>(actor, 0x220);
    const f32 fwd_sq = std::fmaf(static_cast<f32>(fwd->x), static_cast<f32>(fwd->x),
                                 static_cast<f32>(fwd->z) * static_cast<f32>(fwd->z));
    if (fwd_sq > 0.0f) {
        const f32 inv = detail::rsqrtFast(fwd_sq);
        fwd->x = static_cast<f32>(fwd->x) * inv;
        fwd->y = static_cast<f32>(fwd->y) * inv;
        fwd->z = static_cast<f32>(fwd->z) * inv;
    }

    botw::GuestLocal<sead::Vector3f> pos{};
    pos->x = detail::readField<f32>(actor, 0x204);
    pos->y = detail::readField<f32>(actor, 0x214);
    pos->z = detail::readField<f32>(actor, 0x224);

    botw::GuestLocal<sead::Vector3f> ey{};
    ey->x = detail::readGlobal<f32>(0x10549de8u);
    ey->y = detail::readGlobal<f32>(0x10549decu);
    ey->z = detail::readGlobal<f32>(0x10549df0u);

    botw::GuestLocal<sead::Vector3f> to_dst{};
    to_dst->x = static_cast<f32>(mMoveDstPos_d->x) - static_cast<f32>(pos->x);
    to_dst->y = static_cast<f32>(mMoveDstPos_d->y) - static_cast<f32>(pos->y);
    to_dst->z = static_cast<f32>(mMoveDstPos_d->z) - static_cast<f32>(pos->z);
    botw::abi::call<void>(0x037cfcc4u, to_dst.ptr(), to_dst.ptr(), ey.ptr());
    normalizeVec3(*to_dst);

    botw::GuestLocal<sead::Vector3f> rot_axis{};
    botw::GuestLocal<be<f32>> rot_angle{};
    botw::abi::call<void>(0x037cd9b8u, rot_axis.ptr(), rot_angle.ptr(), fwd.ptr(), to_dst.ptr(),
                          detail::globalPtr(0x10549de8u));

    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100a58dcu), 0u, 0u, 0u, -1.0f);
    botw::abi::call<void>(0x02b7f998u, mTurnMtx, detail::ptrOf(mActor));

    const f32 cur = static_cast<f32>(*mCurrentFrame_d);
    mTimer0Current = cur;
    mTimer0Duration = cur;
    mTimer0Rate = 1.0f;

    const f32 a0 = static_cast<f32>(*mAfterImage0AppearFrame_s);
    mTimer1Current = a0;
    mTimer1Duration = a0;
    mTimer1Rate = -1.0f;

    const f32 a1 = static_cast<f32>(*mAfterImage1AppearFrame_s);
    mTimer2Current = a1;
    mTimer2Duration = a1;
    mTimer2Rate = -1.0f;
    mEffectFlags = 0u;

    botw::abi::call<void>(0x02c1a484u, detail::ptrOf(mActor));

    if (static_cast<f32>(*mCurrentFrame_d) < static_cast<f32>(*mAfterImage0AppearFrame_s)) {
        if (detail::readGlobal<u32>(0x10487aa4u) == 0u) {
            detail::writeGlobal<u32>(0x10487aa4u, 1u);
            detail::writeGlobal<u32>(0x10487aa0u, 0x100a58b4u);
        }
        void* cur_actor = detail::ptrOf(mActor);
        if (cur_actor != nullptr &&
            detail::vcallAt<u32>(cur_actor, 0xe8, 0x0c, detail::globalPtr(0x10487aa0u)) != 0u) {
            const bool is_close = detail::readBool(*mIsCloseMove_d);
            const bool flag_bit = ((detail::readField<u16>(cur_actor, 0xea4) >> 2) & 1u) != 0u;
            const u32 effect_id = is_close ? (flag_bit ? 1u : 0u) : (flag_bit ? 6u : 5u);
            botw::abi::call<void>(0x023e09e0u, this, effect_id, pos.ptr(), pos.ptr(), 0.0f);
        }
    }

    mStartPos = *pos;
    mDelayFrames = 2;
}

void SiteBossSwordMove::calc_() {
    void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (!body) {
        detail::setFailed(this);
        return;
    }

    if (static_cast<s32>(mDelayFrames) > 0) {
        const s32 next = static_cast<s32>(mDelayFrames) - 1;
        mDelayFrames = next;
        if (next == 0) {
            void* actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x364, detail::readField<u32>(actor, 0x364) | 0x20u);
            botw::abi::call<void>(0x02c1a5fcu, detail::ptrOf(mActor));
        }
        return;
    }

    botw::abi::call<void>(0x02b7f8a0u, mTurnMtx, detail::ptrOf(mActor));

    void* cur_actor = detail::ptrOf(mActor);
    volatile u32 mtx_probe = detail::readField<u32>(cur_actor, 0x1f8);
    (void)mtx_probe;

    botw::GuestLocal<sead::Vector3f> ey{};
    ey->x = detail::readGlobal<f32>(0x10549de8u);
    ey->y = detail::readGlobal<f32>(0x10549decu);
    ey->z = detail::readGlobal<f32>(0x10549df0u);

    botw::GuestLocal<sead::Vector3f> to_target{};
    to_target->x = static_cast<f32>(mTargetPos_d->x) - static_cast<f32>(mMoveDstPos_d->x);
    to_target->y = static_cast<f32>(mTargetPos_d->y) - static_cast<f32>(mMoveDstPos_d->y);
    to_target->z = static_cast<f32>(mTargetPos_d->z) - static_cast<f32>(mMoveDstPos_d->z);
    botw::abi::call<void>(0x037cfcc4u, to_target.ptr(), to_target.ptr(), ey.ptr());
    normalizeVec3(*to_target);

    botw::abi::call<void>(0x02b7fe28u, mTurnMtx, to_target.ptr(), ey.ptr(), 1u, 0.6600000262260437f,
                          0.36000001430511475f, 0.0010000000474974513f);

    botw::abi::call<void>(0x037924b4u, &mTimer0Current);
    if (!(static_cast<f32>(mTimer0Current) < static_cast<f32>(*mAppearFrame_s))) {
        detail::setFinished(this);
    } else {
        botw::GuestLocal<Matrix34Buf> mtx{};
        for (s32 r = 0; r < 3; ++r) {
            mtx->m[r][0] = mTurnMtx[r][0];
            mtx->m[r][1] = mTurnMtx[r][1];
            mtx->m[r][2] = mTurnMtx[r][2];
        }
        mtx->m[0][3] = mMoveDstPos_d->x;
        mtx->m[1][3] = mMoveDstPos_d->y;
        mtx->m[2][3] = mMoveDstPos_d->z;
        botw::abi::call<void>(0x0344b07cu, body, mtx.ptr());
    }

    {
        const f32 cur = static_cast<f32>(*mCurrentFrame_d);
        const f32 appear0 = static_cast<f32>(*mAfterImage0AppearFrame_s);
        if (cur < appear0 && ((static_cast<u8>(mEffectFlags) >> 2) & 1u) == 0u &&
            !(static_cast<f32>(mTimer0Current) < appear0 - 5.0f)) {
            botw::abi::call<void>(0x023e09e0u, this, 2u, &mStartPos,
                                  detail::ptrOf(mAfterImage0Pos_d),
                                  appear0 - static_cast<f32>(mTimer0Current));
        }
    }
    {
        const f32 cur = static_cast<f32>(*mCurrentFrame_d);
        const f32 appear1 = static_cast<f32>(*mAfterImage1AppearFrame_s);
        if (cur < appear1 && ((static_cast<u8>(mEffectFlags) >> 3) & 1u) == 0u &&
            !(static_cast<f32>(mTimer0Current) < appear1 - 5.0f)) {
            botw::abi::call<void>(0x023e09e0u, this, 3u, detail::ptrOf(mAfterImage0Pos_d),
                                  detail::ptrOf(mAfterImage1Pos_d), appear1 - cur);
        }
    }
    {
        const f32 cur = static_cast<f32>(*mCurrentFrame_d);
        const f32 appear = static_cast<f32>(*mAppearFrame_s);
        if (cur < appear && ((static_cast<u8>(mEffectFlags) >> 4) & 1u) == 0u &&
            !(static_cast<f32>(mTimer0Current) < appear - 5.0f)) {
            botw::abi::call<void>(0x023e09e0u, this, 4u, detail::ptrOf(mAfterImage1Pos_d),
                                  detail::ptrOf(mMoveDstPos_d), appear - cur);
        }
    }
}

void SiteBossSwordMove::loadParams_() {
    getStaticParam(&mAfterImage0AppearFrame_s, "AfterImage0AppearFrame");
    getStaticParam(&mAfterImage1AppearFrame_s, "AfterImage1AppearFrame");
    getStaticParam(&mAppearFrame_s, "AppearFrame");
    getDynamicParam(&mCurrentFrame_d, "CurrentFrame");
    getDynamicParam(&mIsCloseMove_d, "IsCloseMove");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mMoveDstPos_d, "MoveDstPos");
    getDynamicParam(&mAfterImage0Pos_d, "AfterImage0Pos");
    getDynamicParam(&mAfterImage1Pos_d, "AfterImage1Pos");
}

bool SiteBossSwordMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a7fcu, 0x1048a7f8u, 0x100a5864u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a5854u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a5844u>>(type);
}

bool SiteBossSwordMove::isFinished() const {
    f32 fval_1 = detail::readField<f32>(this, 0x38);
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mAppearFrame_s), 0x0);
    if (!(fval_1 < fval_2)) {
        return true;
    }
    u8 val_3 = detail::readField<u8>(this, 0xb);
    return ((val_3 & 1u)) != 0;
}

void SiteBossSwordMove::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x364);
        detail::writeField<u32>(detail::ptrOf(mActor), 0x364,
                                static_cast<u32>((val_2 & 0xffffffdfu)));
        auto* gval_3 = detail::readGlobalPtr(0x10487aa4u);
        if (gval_3 != nullptr) {
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10487aa0u));
            return;
        } else {
            detail::writeGlobal<u32>(0x10487aa4u, static_cast<u32>(1u));
            detail::writeGlobal<u32>(0x10487aa0u, static_cast<u32>(0x100a58b4u));
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10487aa0u));
            return;
        }
    } else {
        botw::abi::call<void>(0x0344bafcu, res_1);
        botw::abi::call<void>(0x03448a68u, res_1, 1u);
        botw::abi::call<void>(0x0344e9e0u, res_1, 1u);
        u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0x364);
        detail::writeField<u32>(detail::ptrOf(mActor), 0x364,
                                static_cast<u32>((val_4 & 0xffffffdfu)));
        auto* gval_5 = detail::readGlobalPtr(0x10487aa4u);
        if (gval_5 != nullptr) {
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10487aa0u));
            return;
        } else {
            detail::writeGlobal<u32>(0x10487aa4u, static_cast<u32>(1u));
            detail::writeGlobal<u32>(0x10487aa0u, static_cast<u32>(0x100a58b4u));
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10487aa0u));
            return;
        }
    }
}

BOTW_EXPORT(0x023e07ec, &SiteBossSwordMove::construct);
BOTW_EXPORT(0x023e09b0, &SiteBossSwordMove::isFinished);
BOTW_EXPORT(0x023e0bf4, &SiteBossSwordMove::enter_);
BOTW_EXPORT(0x023e10d4, &SiteBossSwordMove::calc_);
BOTW_EXPORT(0x023e156c, &SiteBossSwordMove::leave_);
BOTW_EXPORT(0x023e095c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023e1628, &SiteBossSwordMove::loadParams_);
BOTW_EXPORT(0x023e25a0, &SiteBossSwordMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
