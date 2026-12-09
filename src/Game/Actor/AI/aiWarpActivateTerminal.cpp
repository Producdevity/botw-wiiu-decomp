// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWarpActivateTerminal.h"

namespace uking::ai {

bool WarpActivateTerminal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e1d0u, 0x1048e1d4u, 0x1016fb6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016fb5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016fb4cu>>(type);
}

bool WarpActivateTerminal::init_(sead::Heap* heap) { return true; }

void WarpActivateTerminal::leave_() {}

void WarpActivateTerminal::loadParams_() {
    getStaticParam(&mDoLimitAngle_s, "DoLimitAngle");
    getStaticParam(&mIsAbleToReboot_s, "IsAbleToReboot");
    getStaticParam(&mIsCheckLimit_s, "IsCheckLimit");
    getStaticParam(&mIsRejectMsgForRemains_s, "IsRejectMsgForRemains");
    getMapUnitParam(&mRemainsTerminalType_m, "RemainsTerminalType");
    getMapUnitParam(&mRemainsTerminalIndex_m, "RemainsTerminalIndex");
}

BOTW_EXPORT(0x02969bec, &WarpActivateTerminal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02969144, &WarpActivateTerminal::init_);
BOTW_EXPORT(0x0296969c, &WarpActivateTerminal::leave_);
BOTW_EXPORT(0x029696a0, &WarpActivateTerminal::loadParams_);

} // namespace uking::ai
