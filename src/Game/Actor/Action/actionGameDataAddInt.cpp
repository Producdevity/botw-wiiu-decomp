// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGameDataAddInt.h"

namespace uking::action {

void GameDataAddInt::loadParams_() {
    getDynamicParam(&mGameDataIntSrcName_d, "GameDataIntSrcName");
    getDynamicParam(&mGameDataIntDstName_d, "GameDataIntDstName");
    getDynamicParam(&mGameDataIntToName_d, "GameDataIntToName");
}

bool GameDataAddInt::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ef4u, 0x10488ef8u, 0x1005d9ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005d9bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005d9acu>>(type);
}

BOTW_EXPORT(0x0223469c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022347dc, &GameDataAddInt::loadParams_);
BOTW_EXPORT(0x02234e0c, &GameDataAddInt::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
