// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLandOnCeil.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

struct LandOnCeilGlobalView {
    BOTW_PAD(0x00, 0x28);
    be<f32> mVecX{};
    be<f32> mVecY{};
    be<f32> mVecZ{};
};
BOTW_CHECK_OFFSET(LandOnCeilGlobalView, mVecX, 0x28);
BOTW_CHECK_OFFSET(LandOnCeilGlobalView, mVecY, 0x2c);
BOTW_CHECK_OFFSET(LandOnCeilGlobalView, mVecZ, 0x30);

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

void readNormalizedActorAxis(const void* actor, s32 x_off, sead::Vector3f& out) {
    out.x = detail::readField<f32>(actor, x_off);
    out.y = detail::readField<f32>(actor, x_off + 0x10);
    out.z = detail::readField<f32>(actor, x_off + 0x20);
    normalizeVec3(out);
}

} // namespace

bool LandOnCeil::init_(sead::Heap* heap) {
    (void)heap;
    const auto* src = detail::readGlobalPtr<LandOnCeilGlobalView>(0x1047c3d8u);
    mInitPosX = static_cast<f32>(static_cast<f64>(static_cast<f32>(src->mVecX)));
    mInitPosY = static_cast<f32>(static_cast<f64>(static_cast<f32>(src->mVecY)));
    mInitPosZ = static_cast<f32>(static_cast<f64>(static_cast<f32>(src->mVecZ)));
    return true;
}

void LandOnCeil::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    void* body = botw::abi::call<void*>(0x037966a8u, actor);
    if (!body) {
        detail::setFailed(this);
        return;
    }

    const f32 ey_x = detail::readGlobal<f32>(0x10549de8u);
    const f32 ey_y = detail::readGlobal<f32>(0x10549decu);
    const f32 ey_z = detail::readGlobal<f32>(0x10549df0u);

    botw::GuestLocal<sead::Vector3f> start_pos{};
    start_pos->x = detail::readField<f32>(actor, 0x204);
    start_pos->y = detail::readField<f32>(actor, 0x214);
    start_pos->z = detail::readField<f32>(actor, 0x224);

    botw::GuestLocal<sead::Vector3f> end_pos{};
    end_pos->x = ey_x * 2.0f + static_cast<f32>(start_pos->x);
    end_pos->y = ey_y * 2.0f + static_cast<f32>(start_pos->y);
    end_pos->z = (ey_z + ey_z) + static_cast<f32>(start_pos->z);

    mInitPosX = detail::readField<f32>(body, 0x40);
    mInitPosY = detail::readField<f32>(body, 0x44);
    mInitPosZ = detail::readField<f32>(body, 0x48);
    mSavedRadius = detail::readField<f32>(body, 0xe0);

    if (botw::abi::call<u32>(0x02b67984u, start_pos.ptr(), end_pos.ptr(), 0u, &mHitPos, &mHitNormal,
                             0u, 0.0f) == 0u) {
        detail::setFailed(this);
        return;
    }

    mTangent.x = detail::readField<f32>(actor, 0x200) * -1.0f;
    mTangent.y = detail::readField<f32>(actor, 0x210) * -1.0f;
    mTangent.z = -detail::readField<f32>(actor, 0x220);

    botw::GuestLocal<sead::Vector3f> cross_tmp{};
    botw::abi::call<void>(0x03c6fc8cu, &mTangent, &mHitNormal, cross_tmp.ptr());
    botw::abi::call<void>(0x03c6fc8cu, &mHitNormal, cross_tmp.ptr(), &mTangent);
    normalizeVec3(mTangent);

    botw::abi::call<void>(0x02b7f998u, mTurnCtrl, actor);
    botw::abi::call<void>(0x03448a5cu, body, 0u);
    botw::abi::call<void>(0x0344a420u, body, 360.0f);
    detail::writeField<u32>(detail::readPtr(body, 0x24), 0x7c, 2u);

    if (botw::abi::call<u32>(0x022cab80u, this) == 0u) {
        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100765d8u), 0u, 0u, 0u, -1.0f);
        mState = 0;
        return;
    }

    const f32 grav_mag = -botw::abi::call<f32>(0x03c6fcf0u, &mInitPosX);
    botw::GuestLocal<sead::Vector3f> grav{};
    grav->x = static_cast<f32>(mHitNormal.x) * grav_mag;
    grav->y = static_cast<f32>(mHitNormal.y) * grav_mag;
    grav->z = static_cast<f32>(mHitNormal.z) * grav_mag;
    botw::abi::call<void>(0x0344a2fcu, body, grav.ptr());

    botw::GuestLocal<be<u32>> mode(1u);
    botw::abi::call<void>(0x0344a898u, body, mode.ptr());

    botw::GuestLocal<sead::Vector3f> fwd{};
    readNormalizedActorAxis(actor, 0x200, *fwd);
    botw::GuestLocal<Matrix34Buf> mtx{};
    botw::abi::call<void>(0x037d045cu, mtx.ptr(), fwd.ptr(), &mHitNormal, &mHitPos, 0u);
    botw::abi::call<void>(0x0344b07cu, body, mtx.ptr());

    mState = 3;
    detail::writeField<u32>(actor, 0x364, detail::readField<u32>(actor, 0x364) | 1u);

    botw::GuestLocal<sead::Vector3f> neg_ey{};
    neg_ey->x = -ey_x;
    neg_ey->y = -ey_y;
    neg_ey->z = -ey_z;
    botw::abi::call<void>(0x0344a2d0u, body, neg_ey.ptr());
}

void LandOnCeil::calc_() {
    void* actor = detail::ptrOf(mActor);
    botw::abi::call<void>(0x02b7f8a0u, mTurnCtrl, actor);
    void* body = botw::abi::call<void*>(0x037966a8u, actor);
    if (!body) {
        detail::setFailed(this);
        return;
    }

    if (static_cast<s32>(mState) == 3) {
        if (botw::abi::call<u32>(0x02c1b6c0u, actor, 0u) != 0u) {
            botw::abi::call<void>(0x02b73a54u, body, 0.0f);
            botw::abi::call<void>(0x02b744a0u, body, 0.0f);
            botw::GuestLocal<sead::Vector3f> fwd{};
            readNormalizedActorAxis(actor, 0x200, *fwd);
            botw::abi::call<void>(0x02b63230u, body, fwd.ptr());
            detail::writeField<u32>(actor, 0x364, detail::readField<u32>(actor, 0x364) & ~1u);
            detail::setFinished(this);
        } else {
            botw::GuestLocal<sead::Vector3f> fwd{};
            readNormalizedActorAxis(actor, 0x200, *fwd);
            botw::GuestLocal<Matrix34Buf> mtx{};
            botw::abi::call<void>(0x037d045cu, mtx.ptr(), fwd.ptr(), &mHitNormal, &mHitPos, 0u);
            botw::abi::call<void>(0x0344b07cu, body, mtx.ptr());
        }
        return;
    }

    void* as_list = detail::readPtr(actor, 0x394);
    if (!as_list) {
        detail::setFailed(this);
        return;
    }

    botw::GuestLocal<sead::SafeString> event_str(sead::SafeString::fromGuestAddr(0x10263a00u));
    if (static_cast<s32>(mState) != 2) {
        botw::GuestLocal<ksys::act::ai::GhsPmf> pmf{};
        pmf->delta = 0;
        pmf->index = -1;
        pmf->fn_or_vptr_off = 0x037165dcu;
        if (botw::abi::call<u32>(0x0370f324u, as_list, 68u, event_str.ptr(), 0u, 0u, pmf.ptr(),
                                 1u) != 0u) {
            botw::GuestLocal<be<f32>> parsed{};
            if (botw::abi::call<u32>(0x030b3e24u, parsed.ptr(), event_str.ptr()) != 0u) {
                mState = 1;
                botw::abi::call<void>(0x022cb02cu, this, body, static_cast<f32>(*parsed));
            } else {
                mState = 1;
                *parsed = 1.0f;
                botw::abi::call<void>(0x022cb02cu, this, body, 1.0f);
            }
        }
    }

    if (botw::abi::call<u32>(0x02953354u, actor, 41u, 0u, 0u, 0u) != 0u) {
        botw::GuestLocal<be<u32>> mode(1u);
        botw::abi::call<void>(0x0344a898u, body, mode.ptr());
        mState = 2;
        botw::abi::call<void>(0x0344a37cu, body, static_cast<f32>(*mGravityScale_s));
    }

    if (static_cast<s32>(mState) == 2)
        botw::abi::call<void>(0x022cb124u, this, actor, body);

    if (static_cast<s32>(mState) == 0) {
        botw::abi::call<void>(0x02b73a54u, body, 0.20000000298023224f);
        botw::abi::call<void>(0x02b744a0u, body, 0.20000000298023224f);
    } else {
        botw::GuestLocal<sead::Vector3f> neg_ey{};
        neg_ey->x = -detail::readGlobal<f32>(0x10549de8u);
        neg_ey->y = -detail::readGlobal<f32>(0x10549decu);
        neg_ey->z = -detail::readGlobal<f32>(0x10549df0u);
        botw::abi::call<void>(0x02b73c60u, body, neg_ey.ptr(), 0.20000000298023224f);
    }
}

bool LandOnCeil::isFinished() const {
    const void* actor = detail::ptrOf(mActor);
    sead::Vector3f up{};
    readNormalizedActorAxis(actor, 0x1fc, up);

    if (mFlags.isOn(Flag_Finished))
        return true;
    if (static_cast<s32>(mState) != 2)
        return false;
    if (botw::abi::call<u32>(0x02c1b5c4u, actor, 0u) == 0u &&
        botw::abi::call<u32>(0x02c1b6c0u, actor, 0u) == 0u) {
        return false;
    }

    const f32 xy_dot = static_cast<f32>(up.x) * static_cast<f32>(mHitNormal.x) +
                       static_cast<f32>(up.y) * static_cast<f32>(mHitNormal.y);
    const f32 dot = std::fmaf(static_cast<f32>(up.z), static_cast<f32>(mHitNormal.z), xy_dot);
    const f32 threshold = botw::abi::call<f32>(0x04210d48u, 0.01745329238474369f);
    return !(dot < threshold);
}

void LandOnCeil::loadParams_() {
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mGravityScale_s, "GravityScale");
    getMapUnitParam(&mIsCreateOnFace_m, "IsCreateOnFace");
}

bool LandOnCeil::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048989cu, 0x10489898u, 0x100765acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007659cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007658cu>>(type);
}

BOTW_EXPORT(0x022cab04, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022cab58, &LandOnCeil::init_);
BOTW_EXPORT(0x022cabb4, &LandOnCeil::enter_);
BOTW_EXPORT(0x022cb48c, &LandOnCeil::calc_);
BOTW_EXPORT(0x022cb95c, &LandOnCeil::loadParams_);
BOTW_EXPORT(0x022cb9f0, &LandOnCeil::isFinished);
BOTW_EXPORT(0x022cbc14, &LandOnCeil::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
