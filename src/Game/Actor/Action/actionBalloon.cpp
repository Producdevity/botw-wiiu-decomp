// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBalloon.h"

namespace uking::action {

void Balloon::loadParams_() {
    botw::abi::call<void>(0x02102ec4u, this); // uking::action::BalloonBase::loadParams_
    getStaticParam(&mLength_s, "Length");
    getStaticParam(&mRopeActorName_s, "RopeActorName");
    getMapUnitParam(&mRopeHungActOffset_m, "RopeHungActOffset");
}

bool Balloon::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487854u, 0x10487858u, 0x10021240u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048784cu, 0x10487850u, 0x10021230u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10021210u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10021200u>>(type);
}

void Balloon::calc_() { botw::abi::tail_call<void>(0x02102254u, this); }
void Balloon::leave_() { botw::abi::tail_call<void>(0x02102d60u, this); }

BOTW_EXPORT(0x021013fc, &Balloon::calc_);
BOTW_EXPORT(0x02101400, &Balloon::leave_);
BOTW_EXPORT(0x02101404, &Balloon::loadParams_);

BOTW_EXPORT(0x021015fc, &Balloon::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
