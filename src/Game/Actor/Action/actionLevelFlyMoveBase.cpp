// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLevelFlyMoveBase.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

constexpr f32 kEpsilon = 1.1920928955078125e-07f;
constexpr f32 kMaxFinite = 3.4028234663852886e+38f;
constexpr f32 kNegMaxFinite = -3.4028234663852886e+38f;

void* castVibrateChecker(void* obj) {
    if (detail::readGlobal<u32>(0x104877e8u) == 0u) {
        detail::writeGuestPtr(detail::globalPtr(0x104877e4u), 0x00, 0x100792e8u);
        detail::writeGlobal<u32>(0x104877e8u, 1u);
    }
    if (obj != nullptr &&
        detail::vcallAt<u32>(obj, 0x00, 0x0c, detail::globalPtr(0x104877e4u)) != 0u) {
        return obj;
    }
    return nullptr;
}

void releaseRefPosHolder(gptr<gptr<void>>* holder) {
    gptr<void>* inner = detail::ptrOf(*holder);
    if (inner == nullptr)
        return;
    void* obj = castVibrateChecker(detail::ptrOf(*inner));
    if (obj != nullptr) {
        s32 ref_count = detail::readField<s32>(obj, 0xac);
        if (ref_count > 0) {
            --ref_count;
            detail::writeField<s32>(obj, 0xac, ref_count);
            if (ref_count <= 0) {
                *detail::ptrOf(*holder) = nullptr;
                detail::vcallAt<void>(obj, 0x00, 0x1c, 3u);
            }
        }
    }
    *holder = nullptr;
}

} // namespace

void LevelFlyMoveBase::destroy(LevelFlyMoveBase* self, u32 flags) {
    if (self == nullptr)
        return;
    detail::setVtable(self, 0x0cu, 0x1007943cu);
    releaseRefPosHolder(&self->mRefPosHolder);
    botw::abi::call<void>(0x02b14d4cu, &self->mFlyHelper, 2u);
    botw::abi::call<void>(0x02b61568u, self->mMoveSub, 2u);
    releaseRefPosHolder(&self->mRefPosHolder);
    botw::abi::call<void>(0x030eb73cu, detail::fieldPtr(self, 0x04), 2u);
    if ((flags & 1u) != 0u) {
        detail::freeObject(self);
    }
}

void LevelFlyMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    void* char_ctrl = botw::abi::call<void*>(0x037966a8u, actor);
    if (char_ctrl == nullptr) {
        detail::setFailed(this);
        return;
    }

    mFlags.set(Flag_Changeable);
    botw::GuestLocal<be<u32>> mode(3u);
    botw::abi::call<void>(0x02b61634u, mMoveSub, char_ctrl, mode.ptr());

    if (detail::vcallAt<u32>(this, 0x0c, 0x104) != 0u) {
        detail::setFinished(this);
    }

    f32 ux = -detail::readField<f32>(char_ctrl, 0x40);
    f32 uy = -detail::readField<f32>(char_ctrl, 0x44);
    f32 uz = -detail::readField<f32>(char_ctrl, 0x48);
    const f32 ulen_sq = std::fmaf(uz, uz, std::fmaf(ux, ux, uy * uy));
    f32 ulen = ulen_sq;
    if (ulen_sq > 0.0f) {
        const f32 inv = detail::invSqrt(ulen_sq);
        ux *= inv;
        uy *= inv;
        uz *= inv;
        ulen = ulen_sq * inv;
    }
    if (ulen < kEpsilon) {
        ux = detail::readGlobal<f32>(0x10549de8u);
        uy = detail::readGlobal<f32>(0x10549decu);
        uz = detail::readGlobal<f32>(0x10549df0u);
    }

    botw::GuestLocal<sead::Vector3f> up;
    up->x = ux;
    up->y = uy;
    up->z = uz;

    const f32 vx = detail::readField<f32>(actor, 0x25c);
    const f32 vz = detail::readField<f32>(actor, 0x264);
    const f32 hsq = std::fmaf(vx, vx, vz * vz);
    const f32 hspeed = (hsq > 0.0f) ? (hsq * detail::invSqrt(hsq)) : (0.0f * hsq);
    mSpeedA = hspeed;
    mSpeedB = hspeed;

    const f32 vy = detail::readField<f32>(actor, 0x260);
    mHeightA = vy;
    mHeightB = vy;

    const f32 dot = botw::abi::call<f32>(0x037cfd58u, detail::fieldPtr(actor, 0x268), up.ptr());
    mDotA = dot;
    mDotB = dot;
    botw::abi::call<void>(0x02b7f998u, mRotState, actor);

    mMat[0] = 0.0f;
    mMat[1] = 0.0f;
    mMat[2] = 1.0f;
    mMat[3] = 0.0f;
    mMat[4] = 0.0f;
    mMat[5] = 1.0f;

    if (static_cast<f32>(*detail::ptrOf(mVibrateMemoryStep_s)) > 0.0f &&
        static_cast<f32>(*detail::ptrOf(mVibrateCheckFrame_s)) > 0.0f) {
        gptr<void>* holder_ptr = detail::ptrOf(mRefPosHolder);
        void* obj = castVibrateChecker(detail::ptrOf(*holder_ptr));
        if (obj != nullptr) {
            void* checker = detail::fieldPtr(obj, 0x04);
            if (checker != nullptr) {
                const f32 step = static_cast<f32>(*detail::ptrOf(mVibrateMemoryStep_s));
                if (step > 0.0f) {
                    detail::writeField<f32>(checker, 0x84, step);
                }
                const f32 frame = static_cast<f32>(*detail::ptrOf(mVibrateCheckFrame_s));
                if (frame > 0.0f) {
                    detail::writeField<f32>(checker, 0x88, frame);
                    detail::writeField<f32>(checker, 0x78, frame);
                } else {
                    detail::writeField<f32>(checker, 0x78, detail::readField<f32>(checker, 0x88));
                }
                detail::writeField<f32>(checker, 0x80, 0.0f);
                detail::writeField<u32>(checker, 0x7c, 0u);
                detail::writeField<u8>(checker, 0x8c, 0u);
                detail::writeField<f32>(checker, 0x90, kMaxFinite);
                detail::writeField<f32>(checker, 0x94, kMaxFinite);
                detail::writeField<f32>(checker, 0x98, kMaxFinite);
                detail::writeField<f32>(checker, 0x9c, kNegMaxFinite);
                detail::writeField<f32>(checker, 0xa0, kNegMaxFinite);
                detail::writeField<f32>(checker, 0xa4, kNegMaxFinite);
            }
        }
    }

    botw::abi::call<void>(0x02b14ea8u, &mFlyHelper);
}

bool LevelFlyMoveBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489698u, 0x1048969cu, 0x10079288u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10079278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10079268u>>(type);
}

void LevelFlyMoveBase::leave_() {
    botw::abi::call<void>(0x02b616f0u, detail::fieldPtr(this, 0xb8), detail::ptrOf(mActor));
    u32 res_1 =
        botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0xb8), detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0xb8), res_1);
    botw::abi::call<void>(0x02b1512cu, &mFlyHelper);
}

void LevelFlyMoveBase::loadParams_() {
    getStaticParam(&mXZSpeed_s, "XZSpeed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mHorizontalFinRadius_s, "HorizontalFinRadius");
    getStaticParam(&mVerticalFinLength_s, "VerticalFinLength");
    getStaticParam(&mTargetHeightOffset_s, "TargetHeightOffset");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mRiseSpeed_s, "RiseSpeed");
    getStaticParam(&mDownSpeed_s, "DownSpeed");
    getStaticParam(&mCheckStopSpeed_s, "CheckStopSpeed");
    getStaticParam(&mVibrateMemoryStep_s, "VibrateMemoryStep");
    getStaticParam(&mVibrateCheckFrame_s, "VibrateCheckFrame");
    getStaticParam(&mVibrateStopCheck_s, "VibrateStopCheck");
    getStaticParam(&mIsOverRise_s, "IsOverRise");
    getStaticParam(&mIsSlowDownNearGoal_s, "IsSlowDownNearGoal");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    botw::abi::call<void>(0x02b14ec0u, &mFlyHelper);
    getAITreeVariable(&mRefPosVibrateChecker_a, "RefPosVibrateChecker");
}

BOTW_EXPORT(0x022e176c, &LevelFlyMoveBase::destroy);
BOTW_EXPORT(0x022e1ae0, &LevelFlyMoveBase::enter_);
BOTW_EXPORT(0x022e2a1c, &LevelFlyMoveBase::leave_);
BOTW_EXPORT(0x022e2a7c, &LevelFlyMoveBase::loadParams_);
BOTW_EXPORT(0x022e3718, &LevelFlyMoveBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
