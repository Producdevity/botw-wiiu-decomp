#include "Game/Actor/AI/aiElectricBall.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct ElectricBallActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mModelSub{};
};
BOTW_CHECK_OFFSET(ElectricBallActorView, mModelSub, 0x394);

struct ElectricBallChemView {
    BOTW_PAD(0x00, 0x44);
    be<f32> mField44{};
    BOTW_PAD(0x48, 0x134);
    be<f32> mField17C{};
};
BOTW_CHECK_OFFSET(ElectricBallChemView, mField44, 0x44);
BOTW_CHECK_OFFSET(ElectricBallChemView, mField17C, 0x17c);

struct MemberFuncPtr {
    be<u32> mDelta{};
    be<u32> mAddr{};
};
BOTW_CHECK_SIZE(MemberFuncPtr, 0x08);

} // namespace

void ElectricBall::calc_() {
    botw::abi::call<void>(0x028a4f60u, this);
    auto* actor = reinterpret_cast<const ElectricBallActorView*>(rawPtr(mActor));

    botw::GuestLocal<MemberFuncPtr> get_fn;
    get_fn->mDelta = 0x0000ffffu;
    get_fn->mAddr = 0x03715f50u;
    const f32 max_frame =
        botw::abi::call<f32>(0x03712cfcu, rawPtr(actor->mModelSub), 0u, 0u, get_fn.ptr());

    f32 frame = 0.0f;
    if (auto* chem = virtualCall<const ElectricBallChemView*>(actor, 0xe8u, 96u)) {
        const f32 denom = static_cast<f32>(*mMaxCharge_s) / static_cast<f32>(chem->mField44);
        const f32 ratio = static_cast<f32>(chem->mField17C) / denom;
        frame = max_frame * ratio;
    }

    if (frame < 0.0f) {
        frame = 0.0f;
    } else if (frame > max_frame) {
        frame = max_frame;
    }

    botw::GuestLocal<MemberFuncPtr> set_fn;
    set_fn->mDelta = 0x0000ffffu;
    set_fn->mAddr = 0x03716258u;
    botw::abi::call<void>(0x0370e720u, rawPtr(actor->mModelSub), 0u, 0u, set_fn.ptr(), frame);
}

bool ElectricBall::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bbf8u, 0x1048bbfcu, 0x100e73b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b260u, 0x1048b25cu, 0x100e73a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e7390u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e7380u>>(type);
}

BOTW_EXPORT(0x0258d764, &ElectricBall::calc_);
BOTW_EXPORT(0x0258d984, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0258d9c0, &aiPostLeave);
BOTW_EXPORT(0x0258d9d0, &ElectricBall::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
