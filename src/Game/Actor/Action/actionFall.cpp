// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFall.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/Action/actionMath.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct FallActorView {
    BOTW_PAD(0x00, 0x214);
    be<f32> mPosY{};
    BOTW_PAD(0x218, 0x21f);
    be<u8> mInWaterFlag{};
    BOTW_PAD(0x438, 0x3c);
    be<f32> mWaterSurfaceY{};
};
BOTW_CHECK_OFFSET(FallActorView, mPosY, 0x214);
BOTW_CHECK_OFFSET(FallActorView, mInWaterFlag, 0x437);
BOTW_CHECK_OFFSET(FallActorView, mWaterSurfaceY, 0x474);

struct FallWaterCtrlView {
    BOTW_PAD(0x00, 0x1cc);
    be<f32> mWaterDepth{};
};
BOTW_CHECK_OFFSET(FallWaterCtrlView, mWaterDepth, 0x1cc);

} // namespace

bool Fall::isFinished() const {
    const auto* actor = reinterpret_cast<const FallActorView*>(detail::ptrOf(mActor));
    if (botw::abi::call<bool>(0x02c1b6c0u, actor, 0u))
        return true;
    if (static_cast<f32>(*detail::ptrOf(mInWaterDepth_s)) < 0.0f)
        return false;
    if (botw::abi::call<void*>(0x037966a8u, actor) != nullptr) {
        const auto* ctrl = botw::abi::call<const FallWaterCtrlView*>(0x037966a8u, actor);
        return !(static_cast<f32>(ctrl->mWaterDepth) <
                 static_cast<f32>(*detail::ptrOf(mInWaterDepth_s)));
    }
    f32 depth = 0.0f;
    if (static_cast<u8>(actor->mInWaterFlag) != 0) {
        depth = static_cast<f32>(actor->mWaterSurfaceY) - static_cast<f32>(actor->mPosY);
    }
    return !(depth < static_cast<f32>(*detail::ptrOf(mInWaterDepth_s)));
}

bool Fall::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488620u, 0x1048861cu, 0x10045c48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10045c38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10045c28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10045c18u>>(type);
}

void Fall::loadParams_() {
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mASName_s, "ASName");
}

void Fall::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x104867bcu);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104867b8u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0xa0c);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xa0c,
                                static_cast<u32>((val_3 & 0xfffbffffu)));
        return;
    } else {
        detail::writeGlobal<u32>(0x104867bcu, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104867b8u, static_cast<u32>(0x10045c88u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104867b8u));
        if (res_4 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0xa0c);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xa0c,
                                static_cast<u32>((val_5 & 0xfffbffffu)));
        return;
    }
}

void Fall::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr actor::RuntimeType kActorType{0x104867bcu, 0x104867b8u, 0x10045c88u};
    constexpr u32 kPlayAS = 0x037946f0u;
    constexpr u32 kGetCharacterController = 0x037966a8u;
    constexpr u32 kSetMoveDir = 0x02b63230u;
    constexpr s32 kStateFlags = 0xa0c;
    constexpr u32 kStateFlag_Falling = 0x40000;
    (void)params;
    if (*mASName_s.cstr() != '\0') {
        mASName_s.callAssureTermination();
        botw::abi::call<void>(kPlayAS, this, mASName_s.cstr(), 0, 0, 0, -1.0f);
    }
    const auto* actor = actor::actorView(mActor);
    mStartAngularVelocity = actor->mAngularVelocity;
    mAngularVelocity = actor->mAngularVelocity;
    mMoveDir = actor->mVelocity;
    mMoveDir.y = 0.0f;
    const f32 x = mMoveDir.x;
    const f32 z = mMoveDir.z;
    f32 speed = std::fma(x, x, z * z);
    if (speed > 0.0f) {
        const f32 scale = detail::invSqrt(speed);
        mMoveDir.x = x * scale;
        mMoveDir.y = 0.0f * scale;
        mMoveDir.z = z * scale;
        speed *= scale;
    }
    mTargetSpeed = speed;
    mSpeed = speed;
    if (auto* controller = botw::abi::call<void*>(kGetCharacterController, detail::ptrOf(mActor)))
        botw::abi::call<void>(kSetMoveDir, controller, &mMoveDir);
    if (auto* chara = actor::dynamicCast<void, kActorType>(detail::ptrOf(mActor))) {
        detail::writeField<u32>(chara, kStateFlags,
                                detail::readField<u32>(chara, kStateFlags) | kStateFlag_Falling);
    }
}

BOTW_EXPORT(0x021cee08, &Fall::isFinished);
BOTW_EXPORT(0x021cf1e8, &Fall::leave_);
BOTW_EXPORT(0x021cf274, &Fall::loadParams_);
BOTW_EXPORT(0x021cf5a0, &Fall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021cf6a4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021cef5c, &Fall::enter_);

} // namespace uking::action
