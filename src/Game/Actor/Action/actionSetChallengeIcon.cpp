// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetChallengeIcon.h"

namespace uking::action {

void SetChallengeIcon::loadParams_() { getDynamicParam(&mChallengeName_d, "ChallengeName"); }

bool SetChallengeIcon::init_(sead::Heap* heap) { return true; }

bool SetChallengeIcon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a47cu, 0x1048a480u, 0x10099d74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10099d64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10099d54u>>(type);
}

BOTW_EXPORT(0x0239edcc, &SetChallengeIcon::loadParams_);

BOTW_EXPORT(0x0239ec28, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0239edc4, &SetChallengeIcon::init_);
BOTW_EXPORT(0x0239f3a4, &SetChallengeIcon::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
