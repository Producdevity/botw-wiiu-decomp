// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkWaitCloseGanonShoutMsgClose.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForkWaitCloseGanonShoutMsgClose::loadParams_() {
    getAITreeVariable(&mInBeastGanonVoiceSequence_a, "InBeastGanonVoiceSequence");
}

bool ForkWaitCloseGanonShoutMsgClose::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488e6cu, 0x10488e70u, 0x1005b5ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005b5bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005b5acu>>(type);
}

BOTW_EXPORT(0x02227eec, &constructAction<ForkWaitCloseGanonShoutMsgClose, 0x1005b600u>);
BOTW_EXPORT(0x02227f58, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02227fc0, &ForkWaitCloseGanonShoutMsgClose::loadParams_);
BOTW_EXPORT(0x022280d4, &ForkWaitCloseGanonShoutMsgClose::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
