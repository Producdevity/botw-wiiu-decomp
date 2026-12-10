// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTurnWithAS.h"

namespace uking::action {

bool TurnWithAS::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ad88u, 0x1048ad84u, 0x100b541cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489210u, 0x1048920cu, 0x100b540cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b53fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b53ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b53dcu>>(type);
}

void TurnWithAS::calc_() { botw::abi::tail_call<void>(0x024384e0u, this); }
void TurnWithAS::leave_() { botw::abi::tail_call<void>(0x02438dfcu, this); }

void TurnWithAS::loadParams_() {
    botw::abi::call<void>(0x0243800cu, this);
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x0243bc4c, &TurnWithAS::loadParams_);
BOTW_EXPORT(0x0243bc44, &TurnWithAS::calc_);
BOTW_EXPORT(0x0243bc48, &TurnWithAS::leave_);
BOTW_EXPORT(0x0243bdec, &TurnWithAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
