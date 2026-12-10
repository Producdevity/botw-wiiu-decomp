// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTreasureBoxBurnedOut.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool TreasureBoxBurnedOut::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ad14u, 0x1048ad18u, 0x100b3694u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b3674u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b3664u>>(type);
}

void TreasureBoxBurnedOut::loadParams_() {
    getAITreeVariable(&mIsOpenTreasureBox_a, "IsOpenTreasureBox");
    getAITreeVariable(&mDropActorName_a, "DropActorName");
    getAITreeVariable(&mSharpWeaponAddParam_a, "SharpWeaponAddParam");
}

void TreasureBoxBurnedOut::leave_() {
    botw::abi::tail_call<void>(0x0378c734u, detail::fieldPtr(this, 0x10));
}

BOTW_EXPORT(0x0242edf8, &TreasureBoxBurnedOut::leave_);
BOTW_EXPORT(0x0242ee00, &TreasureBoxBurnedOut::loadParams_);
BOTW_EXPORT(0x0242f15c, &TreasureBoxBurnedOut::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
