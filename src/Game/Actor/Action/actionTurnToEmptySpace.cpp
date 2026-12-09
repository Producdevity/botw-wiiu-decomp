// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTurnToEmptySpace.h"

namespace uking::action {

void TurnToEmptySpace::loadParams_() {
    botw::abi::call<void>(0x02436e84u,
                          this); // uking::action::TurnAndLookToObjNotAnimDriven::loadParams_
    getStaticParam(&mCheckDistance_s, "CheckDistance");
    getStaticParam(&mCheckAngOffset_s, "CheckAngOffset");
    getStaticParam(&mCheckShapeRadius_s, "CheckShapeRadius");
    getStaticParam(&mCastOffset_s, "CastOffset");
    getStaticParam(&mCheckAngOffsetX_s, "CheckAngOffsetX");
}

bool TurnToEmptySpace::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ad80u, 0x1048ad7cu, 0x100b520cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ad58u, 0x1048ad54u, 0x100b51fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x104899a4u, 0x104899a8u, 0x100b51ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x100b51dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b51ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b51bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b51acu>>(type);
}

BOTW_EXPORT(0x0243b554, &TurnToEmptySpace::loadParams_);

BOTW_EXPORT(0x0243ac7c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02436ad4u>);
BOTW_EXPORT(0x0243b920, &TurnToEmptySpace::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
