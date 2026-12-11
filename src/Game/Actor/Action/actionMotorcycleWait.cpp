// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMotorcycleWait.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct MotorcycleActorView {
    BOTW_PAD(0x00, 0xa3c);
    be<f32> mThrottle{};
    BOTW_PAD(0xa40, 0x13c);
    be<u32> mBikeFlags{};
};
BOTW_CHECK_OFFSET(MotorcycleActorView, mThrottle, 0xa3c);
BOTW_CHECK_OFFSET(MotorcycleActorView, mBikeFlags, 0xb7c);

struct MotorcycleRiderView {
    BOTW_PAD(0x00, 0x08);
    be<u32> mFlags{};
};
BOTW_CHECK_OFFSET(MotorcycleRiderView, mFlags, 0x08);

} // namespace

void MotorcycleWait::calc_() {
    auto* bike = dynamicCastActor<MotorcycleActorView, 0x10486d90u, 0x10486d94u, 0x1000fd28u>(
        detail::ptrOf(mActor));
    if (!bike) {
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }
    auto* rider = detail::vcallAt<MotorcycleRiderView*>(detail::ptrOf(mActor), 0xe8, 0x42c);
    const bool isRiding = rider && ((static_cast<u32>(rider->mFlags) & 0x40u) != 0);
    if (isRiding) {
        bike->mThrottle = 0.0f;
        botw::abi::call<void>(0x0209bb5cu, bike, 0.0f);
        botw::abi::call<void>(0x0209bb00u, bike, 0.0f);
        botw::abi::call<void>(0x0209bbacu, bike, 0.0f);
    } else {
        bike->mThrottle = 1.0f;
        botw::abi::call<void>(0x0209bb5cu, bike, 0.0f);
        botw::abi::call<void>(0x0209bb00u, bike, 0.0f);
        botw::abi::call<void>(0x0209bbacu, bike, 0.0f);
    }
    bike->mBikeFlags = static_cast<u32>(bike->mBikeFlags) | 0x1000u;
}

bool MotorcycleWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048708cu, 0x10487090u, 0x1000fcf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000fce8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000fcd8u>>(type);
}

void MotorcycleWait::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x02086414, &MotorcycleWait::enter_);
BOTW_EXPORT(0x02086424, &MotorcycleWait::calc_);
BOTW_EXPORT(0x02086354, &constructAction<MotorcycleWait, 0x1000fd48u>);
BOTW_EXPORT(0x020863b8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0208669c, &MotorcycleWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
