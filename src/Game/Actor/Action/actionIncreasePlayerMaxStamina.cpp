// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIncreasePlayerMaxStamina.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void IncreasePlayerMaxStamina::loadParams_() {
    getDynamicParam(&mValue_d, "Value");
    getDynamicParam(&mIsMoveCenter_d, "IsMoveCenter");
}

bool IncreasePlayerMaxStamina::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489688u, 0x1048968cu, 0x10072160u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10072150u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10072140u>>(type);
}

BOTW_EXPORT(0x022aa4c8, &constructAction<IncreasePlayerMaxStamina, 0x100721a8u>);
BOTW_EXPORT(0x022aa538, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022aa778, &IncreasePlayerMaxStamina::loadParams_);
BOTW_EXPORT(0x022ab054, &IncreasePlayerMaxStamina::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
