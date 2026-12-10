// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAirOctaWoodBridge.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool AirOctaWoodBridge::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487310u, 0x1048730cu, 0x10015f70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10015f50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10015f40u>>(type);
}

bool AirOctaWoodBridge::init_(sead::Heap* heap) {
    (void)heap;
    u16 val_1 = detail::readField<u16>(detail::ptrOf(mActor), 0x4a6);
    detail::writeField<u16>(detail::ptrOf(mActor), 0x4a6, static_cast<u16>((val_1 | 2u)));
    return true;
}

void AirOctaWoodBridge::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_1 == 0) {
        botw::abi::call<void>(0x020bcbd0u, this);
        return;
    }
    detail::writePtr(detail::globalPtr(val_1), 0x60, detail::fieldPtr(this, 0x10));
    botw::abi::call<void>(0x0348d10cu, val_1, 1u);
    botw::abi::call<void>(0x0348d300u, val_1, 1u);
    botw::abi::call<void>(0x0348d05cu, val_1, 0.0f);
    botw::abi::call<void>(0x020bcbd0u, this);
}

BOTW_EXPORT(0x020bcbb8, &AirOctaWoodBridge::init_);
BOTW_EXPORT(0x020bcd04, &AirOctaWoodBridge::enter_);
BOTW_EXPORT(0x020bd398, &AirOctaWoodBridge::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
