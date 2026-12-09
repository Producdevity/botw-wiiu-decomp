// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordAfterImageMove.h"

namespace uking::action {

bool SiteBossSwordAfterImageMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a7c0u, 0x1048a7c4u, 0x100a4698u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a4688u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a4678u>>(type);
}

void SiteBossSwordAfterImageMove::loadParams_() {
    getStaticParam(&mMoveFrame_s, "MoveFrame");
    getMapUnitParam(&mPatternID_m, "PatternID");
    getAITreeVariable(&mSiteBossSwordAfterImageUnit_a, "SiteBossSwordAfterImageUnit");
}

BOTW_EXPORT(0x023da8a4, &SiteBossSwordAfterImageMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023da604, &SiteBossSwordAfterImageMove::loadParams_);

} // namespace uking::action
