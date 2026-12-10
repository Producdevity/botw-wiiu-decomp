// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTurnAndLookToObjNotAnimDriven.h"

namespace uking::action {

void TurnAndLookToObjNotAnimDriven::loadParams_() {
    botw::abi::call<void>(0x02432958u, this); // uking::action::TurnAndLookToObjBase::loadParams_
    getDynamicParam(&mRotSpdMax_d, "RotSpdMax");
    getDynamicParam(&mRotSpdMin_d, "RotSpdMin");
    getDynamicParam(&mRotInitSpd_d, "RotInitSpd");
    getDynamicParam(&mRotAccel_d, "RotAccel");
    getDynamicParam(&mRotRate_d, "RotRate");
}

bool TurnAndLookToObjNotAnimDriven::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ad58u, 0x1048ad54u, 0x100b49a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104899a4u, 0x104899a8u, 0x100b4998u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x100b4988u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b4978u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b4968u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b4958u>>(type);
}

bool TurnAndLookToObjNotAnimDriven::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02432944u, this, heap);
}

BOTW_EXPORT(0x02436b28, &TurnAndLookToObjNotAnimDriven::init_);
BOTW_EXPORT(0x02436e84, &TurnAndLookToObjNotAnimDriven::loadParams_);

BOTW_EXPORT(0x02436ad4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024328f0u>);
BOTW_EXPORT(0x02437dd4, &TurnAndLookToObjNotAnimDriven::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
