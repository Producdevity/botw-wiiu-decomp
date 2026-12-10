// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTurnAndLookToObjNotAnimDriven.h"

#include "Game/Actor/Action/actionCommon.h"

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

void TurnAndLookToObjNotAnimDriven::calc_() {
    botw::abi::call<void>(0x02432950u, this);
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        detail::setFailed(this);
        return;
    }
    u8 val_2 = detail::readField<u8>(this, 0x94);
    if (val_2 != 0) {
        botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
        return;
    }
    u8 val_3 = detail::readField<u8>(this, 0x95);
    if (val_3 == 0) {
        detail::vcallAt<void>(this, 0xc, 0x14c, res_1);
        return;
    }
    botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
}

void TurnAndLookToObjNotAnimDriven::leave_() {
    botw::abi::call<void>(0x02432954u, this);
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
}

BOTW_EXPORT(0x02436d94, &TurnAndLookToObjNotAnimDriven::calc_);
BOTW_EXPORT(0x02436e3c, &TurnAndLookToObjNotAnimDriven::leave_);
BOTW_EXPORT(0x02436b28, &TurnAndLookToObjNotAnimDriven::init_);
BOTW_EXPORT(0x02436e84, &TurnAndLookToObjNotAnimDriven::loadParams_);

BOTW_EXPORT(0x02436ad4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024328f0u>);
BOTW_EXPORT(0x02437dd4, &TurnAndLookToObjNotAnimDriven::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
