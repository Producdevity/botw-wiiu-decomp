// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCopyMapPinPosition.h"

namespace uking::action {

void CopyMapPinPosition::loadParams_() {
    getDynamicParam(&mPinColorIdx_d, "PinColorIdx");
    getDynamicParam(&mGameDataVec3_d, "GameDataVec3");
}

bool CopyMapPinPosition::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487d10u, 0x10487d14u, 0x1002d4ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002d4bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002d4acu>>(type);
}

BOTW_EXPORT(0x0214946c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0214951c, &CopyMapPinPosition::loadParams_);
BOTW_EXPORT(0x02149de4, &CopyMapPinPosition::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
