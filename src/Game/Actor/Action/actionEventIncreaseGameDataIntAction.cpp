// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventIncreaseGameDataIntAction.h"

namespace uking::action {

void EventIncreaseGameDataIntAction::loadParams_() {
    getDynamicParam(&mValue_d, "Value");
    getDynamicParam(&mGameDataIntName_d, "GameDataIntName");
}

bool EventIncreaseGameDataIntAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd74u, 0x10492c7cu, 0x102a5210u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a5200u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a51f0u>>(type);
}

BOTW_EXPORT(0x032b3560, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032b35f8, &EventIncreaseGameDataIntAction::loadParams_);
BOTW_EXPORT(0x032b3cac, &EventIncreaseGameDataIntAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
