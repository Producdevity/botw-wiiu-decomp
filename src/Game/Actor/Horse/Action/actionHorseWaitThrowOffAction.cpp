// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseWaitThrowOffAction.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {
struct AttentionClientView {
    BOTW_PAD(0x000, 0x100);
    be<u32> mFlags;
};
BOTW_CHECK_OFFSET(AttentionClientView, mFlags, 0x100);
} // namespace

bool HorseWaitThrowOffAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe00u, 0x10492d14u, 0x102a9950u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a9940u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a9930u>>(type);
}

bool HorseWaitThrowOffAction::init_(sead::Heap* heap) { return true; }

void HorseWaitThrowOffAction::leave_() {
    const auto* flag = reinterpret_cast<const be<u8>*>(detail::ptrOf(mSetRideAttentionInvalid_s));
    if (static_cast<u8>(*flag) == 0u)
        return;

    auto* attn = detail::vcallAt<AttentionClientView*>(detail::ptrOf(mActor), 0xe8, 0x41c);
    if (attn == nullptr)
        return;

    botw::abi::call<void>(0x0331e264u, &attn->mFlags);
    attn->mFlags = static_cast<u32>(attn->mFlags) & ~0x200u;
}

void HorseWaitThrowOffAction::loadParams_() {
    getStaticParam(&mSucceedGear_s, "SucceedGear");
    getStaticParam(&mSetRideAttentionInvalid_s, "SetRideAttentionInvalid");
}

BOTW_EXPORT(0x032d5c1c, &HorseWaitThrowOffAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032d572c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032d5780, &HorseWaitThrowOffAction::init_);
BOTW_EXPORT(0x032d5a54, &HorseWaitThrowOffAction::leave_);
BOTW_EXPORT(0x032d5ac8, &HorseWaitThrowOffAction::loadParams_);

BOTW_EXPORT(0x032d56bc, &constructAction<HorseWaitThrowOffAction, 0x102a999cu>);

} // namespace uking::action
