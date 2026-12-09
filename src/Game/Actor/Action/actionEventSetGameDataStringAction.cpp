// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetGameDataStringAction.h"

namespace uking::action {

void EventSetGameDataStringAction::loadParams_() {
    getDynamicParam(&mGameDataStringName_d, "GameDataStringName");
    getDynamicParam(&mValue_d, "Value");
}

bool EventSetGameDataStringAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fda0u, 0x10492cacu, 0x102a6540u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a6530u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a6520u>>(type);
}

BOTW_EXPORT(0x032b9ff4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032ba0b8, &EventSetGameDataStringAction::loadParams_);
BOTW_EXPORT(0x032ba5f0, &EventSetGameDataStringAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
