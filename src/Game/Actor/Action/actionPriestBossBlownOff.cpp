// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPriestBossBlownOff.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool PriestBossBlownOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487114u, 0x10487118u, 0x10010f9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048710cu, 0x10487110u, 0x10010f8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487104u, 0x10487108u, 0x10010f7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10010f6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10010f5cu>>(type);
}

void PriestBossBlownOff::loadParams_() { botw::abi::tail_call<void>(0x0211bf18u, this); }

void PriestBossBlownOff::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0211bd20u, this);
    detail::writeField<u8>(this, 0xd4, static_cast<u8>(0u));
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344bac4u, res_1);
}

void PriestBossBlownOff::leave_() {
    botw::abi::call<void>(0x0211bedcu, this);
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344bafcu, res_1);
}

bool PriestBossBlownOff::isChangeable() const {
    u32 val_1 = detail::readField<u32>(this, 0x8c);
    return (((val_1 ^ 1u) == 0 ? 1u : 0u)) != 0;
}

BOTW_EXPORT(0x0208bc3c, &PriestBossBlownOff::enter_);
BOTW_EXPORT(0x0208bd30, &PriestBossBlownOff::leave_);
BOTW_EXPORT(0x0208be84, &PriestBossBlownOff::isChangeable);
BOTW_EXPORT(0x0208bd2c, &PriestBossBlownOff::loadParams_);
BOTW_EXPORT(0x0208bb64, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0211bb00u>);
BOTW_EXPORT(0x0208be98, &PriestBossBlownOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
