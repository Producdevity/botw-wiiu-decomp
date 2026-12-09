// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetGameDataFloatAction.h"

namespace uking::action {

void EventSetGameDataFloatAction::loadParams_() {
    getDynamicParam(&mValue_d, "Value");
    getDynamicParam(&mGameDataFloatName_d, "GameDataFloatName");
}

bool EventSetGameDataFloatAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488540u, 0x10488544u, 0x10042e6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10042e5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10042e4cu>>(type);
}

BOTW_EXPORT(0x021bf9c4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021bfa4c, &EventSetGameDataFloatAction::loadParams_);
BOTW_EXPORT(0x021c0140, &EventSetGameDataFloatAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
