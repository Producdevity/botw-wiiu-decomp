// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkPreJump.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct PreJumpActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mAS{};
};
BOTW_CHECK_OFFSET(PreJumpActorView, mAS, 0x394);

struct PreJumpCallback {
    be<u32> mMask{};
    be<u32> mFnAddr{};
};
BOTW_CHECK_SIZE(PreJumpCallback, 0x08);

} // namespace

bool ForkPreJump::isFinished() const {
    const auto* actor = reinterpret_cast<const PreJumpActorView*>(detail::ptrOf(mActor));
    botw::GuestLocal<PreJumpCallback> cb{};
    cb->mMask = 0x0000ffffu;
    cb->mFnAddr = 0x037165dcu;
    return botw::abi::call<bool>(0x0370f324u, detail::ptrOf(actor->mAS), 68u, 0u, 0u, 0u, cb.ptr(),
                                 1u);
}

bool ForkPreJump::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488d38u, 0x10488d3cu, 0x100581f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100581e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100581d0u>>(type);
}

BOTW_EXPORT(0x0221aab4, &constructAction<ForkPreJump, 0x10058208u>);
BOTW_EXPORT(0x0221ab18, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0221ab6c, &ForkPreJump::isFinished);
BOTW_EXPORT(0x0221acac, &ForkPreJump::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
