// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGameDataAddFloat.h"

namespace uking::action {

void GameDataAddFloat::loadParams_() {
    getDynamicParam(&mGameDataFloatSrcName_d, "GameDataFloatSrcName");
    getDynamicParam(&mGameDataFloatDstName_d, "GameDataFloatDstName");
    getDynamicParam(&mGameDataFloatToName_d, "GameDataFloatToName");
}

bool GameDataAddFloat::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488eecu, 0x10488ef0u, 0x1005d854u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005d844u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005d834u>>(type);
}

BOTW_EXPORT(0x02233d70, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02233eb4, &GameDataAddFloat::loadParams_);
BOTW_EXPORT(0x022344e4, &GameDataAddFloat::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
