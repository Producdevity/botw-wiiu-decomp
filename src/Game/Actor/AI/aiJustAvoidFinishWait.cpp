// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiJustAvoidFinishWait.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool JustAvoidFinishWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c750u, 0x1048c754u, 0x1011597cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011596cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011595cu>>(type);
}

bool JustAvoidFinishWait::init_(sead::Heap* heap) { return true; }

void JustAvoidFinishWait::leave_() {}

void JustAvoidFinishWait::loadParams_() {
    getStaticParam(&mIsUseWaitAfterMain_s, "IsUseWaitAfterMain");
}

BOTW_EXPORT(0x026dda8c, &JustAvoidFinishWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026dd770, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026dd7c4, &JustAvoidFinishWait::init_);
BOTW_EXPORT(0x026dd960, &JustAvoidFinishWait::leave_);
BOTW_EXPORT(0x026dd964, &JustAvoidFinishWait::loadParams_);

BOTW_EXPORT(0x026dd704, (&constructAiZero<JustAvoidFinishWait, kAiCtor, 0x101159c8u>));

} // namespace uking::ai
