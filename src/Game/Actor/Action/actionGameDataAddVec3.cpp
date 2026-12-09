// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGameDataAddVec3.h"

namespace uking::action {

void GameDataAddVec3::loadParams_() {
    getDynamicParam(&mGameDataVec3fSrcName_d, "GameDataVec3fSrcName");
    getDynamicParam(&mGameDataVec3fDstName_d, "GameDataVec3fDstName");
    getDynamicParam(&mGameDataVec3fToName_d, "GameDataVec3fToName");
}

bool GameDataAddVec3::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488efcu, 0x10488f00u, 0x1005db38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005db28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005db18u>>(type);
}

BOTW_EXPORT(0x02234fc4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02235138, &GameDataAddVec3::loadParams_);
BOTW_EXPORT(0x02235768, &GameDataAddVec3::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
