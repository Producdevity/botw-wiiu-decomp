// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAirOctaMgr.h"

namespace uking::action {

bool AirOctaMgr::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104872e8u, 0x104872ecu, 0x10015874u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001580cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100157fcu>>(type);
}

void AirOctaMgr::leave_() {}

void AirOctaMgr::loadParams_() {
    getStaticParam(&mLeaveDistance_s, "LeaveDistance");
    getStaticParam(&mLeaveDownY_s, "LeaveDownY");
    getStaticParam(&monGraundEscapeDist_s, "onGraundEscapeDist");
    getStaticParam(&mPlayerLostTime_s, "PlayerLostTime");
    getMapUnitParam(&mMoveDis_m, "MoveDis");
    getMapUnitParam(&mReactHorn_m, "ReactHorn");
}

BOTW_EXPORT(0x020ba380, &AirOctaMgr::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020b9cdc, &AirOctaMgr::leave_);
BOTW_EXPORT(0x020b9ce0, &AirOctaMgr::loadParams_);

} // namespace uking::action
