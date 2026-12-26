// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetTreasureBoxOpenAndClose.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SetTreasureBoxOpenAndClose::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a57cu, 0x1048a580u, 0x1009ca8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009ca7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009ca6cu>>(type);
}

bool SetTreasureBoxOpenAndClose::init_(sead::Heap* heap) { return true; }

void SetTreasureBoxOpenAndClose::leave_() {}

void SetTreasureBoxOpenAndClose::loadParams_() {
    getDynamicParam(&mIsSetOpen_d, "IsSetOpen");
    getAITreeVariable(&mIsOpenTreasureBox_a, "IsOpenTreasureBox");
}

void SetTreasureBoxOpenAndClose::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_1 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x023aad1c, &SetTreasureBoxOpenAndClose::calc_);
BOTW_EXPORT(0x023ab188, &SetTreasureBoxOpenAndClose::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023aabc4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023aac18, &SetTreasureBoxOpenAndClose::init_);
BOTW_EXPORT(0x023aad60, &SetTreasureBoxOpenAndClose::leave_);
BOTW_EXPORT(0x023aad64, &SetTreasureBoxOpenAndClose::loadParams_);

BOTW_EXPORT(0x023aab54, &constructAction<SetTreasureBoxOpenAndClose, 0x1009cad8u>);

} // namespace uking::action
