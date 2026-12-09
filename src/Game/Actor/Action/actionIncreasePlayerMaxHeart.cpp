// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIncreasePlayerMaxHeart.h"

namespace uking::action {

void IncreasePlayerMaxHeart::loadParams_() {
    getDynamicParam(&mValue_d, "Value");
    getDynamicParam(&mIsMoveCenter_d, "IsMoveCenter");
}

bool IncreasePlayerMaxHeart::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489680u, 0x10489684u, 0x10072000u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10071ff0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10071fe0u>>(type);
}

BOTW_EXPORT(0x022a98a4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022a9b30, &IncreasePlayerMaxHeart::loadParams_);
BOTW_EXPORT(0x022aa40c, &IncreasePlayerMaxHeart::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
