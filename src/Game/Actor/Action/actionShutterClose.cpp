// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShutterClose.h"

namespace uking::action {

bool ShutterClose::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a60cu, 0x1048a610u, 0x1009e44cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1009e43cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009e42cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009e41cu>>(type);
}

void ShutterClose::loadParams_() {
    getStaticParam(&mASName_s, "ASName");
    getMapUnitParam(&mMoveAxis_m, "MoveAxis");
    getMapUnitParam(&mMoveDis_m, "MoveDis");
    getMapUnitParam(&mMoveSpeed_m, "MoveSpeed");
}

BOTW_EXPORT(0x023b4b9c, &ShutterClose::loadParams_);
BOTW_EXPORT(0x023b4d30, &ShutterClose::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023b4e2c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
