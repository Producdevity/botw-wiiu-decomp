// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionElectricBlownOff.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ElectricBlownOff::loadParams_() {
    botw::abi::call<void>(0x0211bf18u, this); // uking::action::BlownOff::loadParams_
    getStaticParam(&mVoltage_s, "Voltage");
    getStaticParam(&mMaxTimer_s, "MaxTimer");
    getStaticParam(&mMaxKeepTimer_s, "MaxKeepTimer");
    getStaticParam(&mElectricActorName_s, "ElectricActorName");
    getStaticParam(&mElectricActorKey_s, "ElectricActorKey");
}

bool ElectricBlownOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488130u, 0x10488134u, 0x10037d48u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048710cu, 0x10487110u, 0x10037d38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487104u, 0x10487108u, 0x10037d28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10037d08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10037cf8u>>(type);
}

bool ElectricBlownOff::init_(sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x0211bb9cu, this, heap);
    if (res_1 == 0) {
        return false;
    }
    u32 res_2 = botw::abi::call<u32>(0x0217fd08u, this, heap);
    return (res_2) != 0;
}

void ElectricBlownOff::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0211bd20u, this);
    u32 res_1 = botw::abi::call<u32>(0x0218018cu, this);
    if (res_1 == 0) {
        detail::writeField<u8>(this, 0x100, static_cast<u8>(0xffffffffu));
        return;
    }
    botw::abi::call<void>(0x021803ccu, this);
}

void ElectricBlownOff::leave_() {
    botw::abi::call<void>(0x0211bedcu, this);
    u8 val_1 = detail::readField<u8>(this, 0x100);
    if (static_cast<s32>(static_cast<s8>(val_1)) != 0) {
        return;
    }
    botw::abi::call<void>(0x0218064cu, this);
}

BOTW_EXPORT(0x0218012c, &ElectricBlownOff::init_);
BOTW_EXPORT(0x02180440, &ElectricBlownOff::enter_);
BOTW_EXPORT(0x021806c8, &ElectricBlownOff::leave_);
BOTW_EXPORT(0x02180708, &ElectricBlownOff::loadParams_);

BOTW_EXPORT(0x02180ac0, &ElectricBlownOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
