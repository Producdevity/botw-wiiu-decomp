// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAppearFollowChallenge.h"

namespace uking::action {

void AppearFollowChallenge::loadParams_() {
    getMapUnitParam(&mGimmickTimeLimit_m, "GimmickTimeLimit");
    getMapUnitParam(&mIsBillboard_m, "IsBillboard");
}

void AppearFollowChallenge::leave_() {}

bool AppearFollowChallenge::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486d58u, 0x10486d54u, 0x1000a9e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000a948u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000a938u>>(type);
}

BOTW_EXPORT(0x020680ac, &AppearFollowChallenge::loadParams_);

BOTW_EXPORT(0x020680a8, &AppearFollowChallenge::leave_);
BOTW_EXPORT(0x0206a7f8, &AppearFollowChallenge::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
