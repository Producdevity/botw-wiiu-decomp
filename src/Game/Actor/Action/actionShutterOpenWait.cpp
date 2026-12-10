// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShutterOpenWait.h"

namespace uking::action {

bool ShutterOpenWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a624u, 0x1048a628u, 0x1009e8a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1009e898u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009e888u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009e878u>>(type);
}

void ShutterOpenWait::loadParams_() {
    getStaticParam(&mASName_s, "ASName");
    getMapUnitParam(&mMoveAxis_m, "MoveAxis");
    getMapUnitParam(&mMoveDis_m, "MoveDis");
}

BOTW_EXPORT(0x023b5ec0, &ShutterOpenWait::loadParams_);
BOTW_EXPORT(0x023b6034, &ShutterOpenWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023b6130, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
