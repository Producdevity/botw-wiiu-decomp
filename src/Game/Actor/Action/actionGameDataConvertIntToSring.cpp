// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGameDataConvertIntToSring.h"

namespace uking::action {

void GameDataConvertIntToSring::loadParams_() {
    getDynamicParam(&mGameDataIntInput_d, "GameDataIntInput");
    getDynamicParam(&mGameDataStringOutput_d, "GameDataStringOutput");
}

bool GameDataConvertIntToSring::init_(sead::Heap* heap) { return true; }

bool GameDataConvertIntToSring::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f04u, 0x10488f08u, 0x1005dcacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005dc9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005dc8cu>>(type);
}

BOTW_EXPORT(0x02235a3c, &GameDataConvertIntToSring::loadParams_);

BOTW_EXPORT(0x022358e8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02235a34, &GameDataConvertIntToSring::init_);
BOTW_EXPORT(0x02236144, &GameDataConvertIntToSring::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
