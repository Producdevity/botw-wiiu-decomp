// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGameDataSubInt.h"

namespace uking::action {

void GameDataSubInt::loadParams_() {
    getDynamicParam(&mGameDataIntSrcName_d, "GameDataIntSrcName");
    getDynamicParam(&mGameDataIntDstName_d, "GameDataIntDstName");
    getDynamicParam(&mGameDataIntToName_d, "GameDataIntToName");
}

bool GameDataSubInt::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f24u, 0x10488f28u, 0x1005e2b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005e2a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005e294u>>(type);
}

BOTW_EXPORT(0x02237b44, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02237c84, &GameDataSubInt::loadParams_);
BOTW_EXPORT(0x022382b4, &GameDataSubInt::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
