// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGameDataSubFloat.h"

namespace uking::action {

void GameDataSubFloat::loadParams_() {
    getDynamicParam(&mGameDataFloatSrcName_d, "GameDataFloatSrcName");
    getDynamicParam(&mGameDataFloatDstName_d, "GameDataFloatDstName");
    getDynamicParam(&mGameDataFloatToName_d, "GameDataFloatToName");
}

bool GameDataSubFloat::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f1cu, 0x10488f20u, 0x1005e13cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005e12cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005e11cu>>(type);
}

BOTW_EXPORT(0x02237218, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0223735c, &GameDataSubFloat::loadParams_);
BOTW_EXPORT(0x0223798c, &GameDataSubFloat::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
