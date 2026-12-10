// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAirOctaMgr.h"

#include "Game/Actor/Action/actionCommon.h"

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

void AirOctaMgr::calc_() {
    u32 val_1 = detail::readField<u32>(this, 0x278);
    detail::writeField<u32>(this, 0x278, static_cast<u32>((val_1 & 0xffffff7fu)));
    u32 res_2 = botw::abi::call<u32>(0x020b89e8u, this);
    if (res_2 == 0) {
        return;
    }
    botw::abi::call<void>(0x020b9610u, this);
    botw::abi::call<void>(0x020b9920u, this);
    botw::abi::call<void>(0x020b9a68u, this);
}

BOTW_EXPORT(0x020b9c84, &AirOctaMgr::calc_);
BOTW_EXPORT(0x020ba380, &AirOctaMgr::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020b9cdc, &AirOctaMgr::leave_);
BOTW_EXPORT(0x020b9ce0, &AirOctaMgr::loadParams_);

} // namespace uking::action
