#include "Game/Actor/Action/actionSpotBgmTriggerAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SpotBgmTriggerAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe18u, 0x1049405cu, 0x102d3d80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d3d70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d3d60u>>(type);
}

void SpotBgmTriggerAction::loadParams_() {
    getDynamicParam(&mSound_d, "Sound");
    getMapUnitParam(&mIsStopWithoutReductionY_m, "IsStopWithoutReductionY");
    getMapUnitParam(&mSound_m, "Sound");
}

void SpotBgmTriggerAction::enter_(ksys::act::ai::InlineParamPack* params) {
    u32 val_1 = detail::readField<u32>(this, 0x24);
    if (val_1 == 0) {
        return;
    }
    u32 res_2 = botw::abi::call<u32>(0x035195f0u, this, params);
    if (res_2 == 0) {
        return;
    }
    u32 val_3 = detail::readField<u32>(this, 0x24);
    botw::abi::call<void>(0x03517110u, res_2, val_3);
}

void SpotBgmTriggerAction::leave_() {
    u32 val_1 = detail::readField<u32>(this, 0x24);
    if (val_1 == 0) {
        return;
    }
    u32 res_2 = botw::abi::call<u32>(0x035195f0u, this);
    if (res_2 == 0) {
        return;
    }
    u32 val_3 = detail::readField<u32>(this, 0x24);
    botw::abi::call<void>(0x035171ccu, res_2, val_3);
}

BOTW_EXPORT(0x0350e33c, &SpotBgmTriggerAction::enter_);
BOTW_EXPORT(0x0350e388, &SpotBgmTriggerAction::leave_);
BOTW_EXPORT(0x0350e3d0, &SpotBgmTriggerAction::loadParams_);
BOTW_EXPORT(0x0350e808, &SpotBgmTriggerAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
