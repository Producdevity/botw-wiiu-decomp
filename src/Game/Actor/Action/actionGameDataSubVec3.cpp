// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGameDataSubVec3.h"

namespace uking::action {

void GameDataSubVec3::loadParams_() {
    getDynamicParam(&mGameDataVec3fSrcName_d, "GameDataVec3fSrcName");
    getDynamicParam(&mGameDataVec3fDstName_d, "GameDataVec3fDstName");
    getDynamicParam(&mGameDataVec3fToName_d, "GameDataVec3fToName");
}

bool GameDataSubVec3::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f2cu, 0x10488f30u, 0x1005e420u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005e410u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005e400u>>(type);
}

BOTW_EXPORT(0x0223846c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022385e0, &GameDataSubVec3::loadParams_);
BOTW_EXPORT(0x02238c10, &GameDataSubVec3::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
