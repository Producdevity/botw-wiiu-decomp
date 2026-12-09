// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEndChangeableASPlay.h"

namespace uking::action {

void EndChangeableASPlay::loadParams_() {
    getStaticParam(&mTargetIdx_s, "TargetIdx");
    getStaticParam(&mSeqBankIdx_s, "SeqBankIdx");
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mASName_s, "ASName");
}

bool EndChangeableASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488150u, 0x10488154u, 0x1003885cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003884cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003883cu>>(type);
}

BOTW_EXPORT(0x02182ee8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0218307c, &EndChangeableASPlay::loadParams_);
BOTW_EXPORT(0x02183210, &EndChangeableASPlay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
