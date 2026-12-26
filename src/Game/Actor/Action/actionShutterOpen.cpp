// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShutterOpen.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct Matrix34Buf {
    be<f32> m[12]{};
};
BOTW_CHECK_SIZE(Matrix34Buf, 0x30);

} // namespace

bool ShutterOpen::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a61cu, 0x1048a620u, 0x1009e71cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1009e70cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009e6fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009e6ecu>>(type);
}

bool ShutterOpen::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void ShutterOpen::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    const u8 null_ch = detail::readGlobal<u8>(0x10263a00u);
    if (static_cast<u8>(detail::ptrOf(mASName_s.mStringTop)[0]) != null_ch) {
        detail::vcallAt<void>(&mASName_s, 0x04, 0x1c);
        botw::abi::call<void>(0x037946f0u, this, detail::ptrOf(mASName_s.mStringTop), 0, 0, 0,
                              detail::readGlobal<f32>(0x1009e72cu));
    }

    const u32 axis = static_cast<u32>(static_cast<s32>(*detail::ptrOf(mMoveAxis_m)));
    if (axis == 0u) {
        const auto* ex = detail::globalPtr<sead::Vector3f>(0x10549ddcu);
        mMoveDir.x = ex->x;
        mMoveDir.y = ex->y;
        mMoveDir.z = ex->z;
    } else if (axis == 1u) {
        const auto* ey = detail::globalPtr<sead::Vector3f>(0x10549de8u);
        mMoveDir.x = ey->x;
        mMoveDir.y = ey->y;
        mMoveDir.z = ey->z;
    } else if (axis == 2u) {
        const auto* ez = detail::globalPtr<sead::Vector3f>(0x10549df4u);
        mMoveDir.x = ez->x;
        mMoveDir.y = ez->y;
        mMoveDir.z = ez->z;
    }

    const auto* vec_zero = detail::globalPtr<sead::Vector3f>(0x10549dd0u);
    const f32 dist = static_cast<f32>(*detail::ptrOf(mMoveDis_m));
    mTargetOffset.x = static_cast<f32>(vec_zero->x) + static_cast<f32>(mMoveDir.x) * dist;
    mTargetOffset.y = static_cast<f32>(vec_zero->y) + static_cast<f32>(mMoveDir.y) * dist;
    mTargetOffset.z = static_cast<f32>(vec_zero->z) + static_cast<f32>(mMoveDir.z) * dist;

    if (detail::readBool(*detail::ptrOf(mIsPreOpen_s))) {
        mCurOffset.z = mTargetOffset.z;
        mCurOffset.y = mTargetOffset.y;
        mCurOffset.x = mTargetOffset.x;
        if (void* rigid = detail::readPtr(actor, 0xf4)) {
            botw::GuestLocal<Matrix34Buf> mtx;
            botw::abi::call<void>(0x023b5394u, this, mtx.ptr());
            if (botw::abi::call<u32>(0x03485c18u, rigid) == 0u) {
                detail::vcallAt<void>(actor, 0xe8, 0x2ac, mtx.ptr(), 1u, 1u);
                botw::abi::call<void>(0x037b4ddcu, actor);
            } else {
                detail::vcallAt<void>(actor, 0xe8, 0x2ac, mtx.ptr(), 0u, 1u);
            }
        }
    } else {
        mCurOffset.x = vec_zero->x;
        mCurOffset.y = vec_zero->y;
        mCurOffset.z = vec_zero->z;
    }

    if (detail::readBool(*detail::ptrOf(mOnLink_s))) {
        botw::abi::call<void>(0x0339a080u, actor);
        botw::abi::call<void>(0x0379a9fcu, actor, 1u);
    }
}

void ShutterOpen::leave_() {}

void ShutterOpen::loadParams_() {
    getStaticParam(&mOnLink_s, "OnLink");
    getStaticParam(&mIsPreOpen_s, "IsPreOpen");
    getStaticParam(&mASName_s, "ASName");
    getMapUnitParam(&mMoveAxis_m, "MoveAxis");
    getMapUnitParam(&mMoveDis_m, "MoveDis");
    getMapUnitParam(&mMoveSpeed_m, "MoveSpeed");
}

void ShutterOpen::calc_() {
    constexpr u32 kChaseVector = 0x020077e4u;
    constexpr u32 kSetBodyTransform = 0x03489a80u;
    const f32 speed = *mMoveSpeed_m;
    auto* actor = actor::actorView(mActor);
    const f32 step = speed * actor::getDeltaTime();
    if (botw::abi::call<u32>(kChaseVector, &mCurOffset, &mTargetOffset, step) != 0u)
        detail::setFinished(this);
    botw::GuestLocal<actor::Mtx34> mtx;
    botw::abi::call<void>(0x023b5394u, this, mtx.ptr());
    if (auto* body = detail::ptrOf(actor->mMainBody)) {
        botw::abi::call<void>(kSetBodyTransform, body, mtx.ptr(),
                              std::numeric_limits<f32>::epsilon());
    }
}

BOTW_EXPORT(0x023b5ab4, &ShutterOpen::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023b5bb0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023b538c, &ShutterOpen::init_);
BOTW_EXPORT(0x023b53f8, &ShutterOpen::enter_);
BOTW_EXPORT(0x023b58dc, &ShutterOpen::leave_);
BOTW_EXPORT(0x023b58e0, &ShutterOpen::loadParams_);
BOTW_EXPORT(0x023b57f8, &ShutterOpen::calc_);

} // namespace uking::action
