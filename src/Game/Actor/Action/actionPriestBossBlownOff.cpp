// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPriestBossBlownOff.h"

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

BOTW_EXPORT(0x0208bd2c, &PriestBossBlownOff::loadParams_);
BOTW_EXPORT(0x0208bb64, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0211bb00u>);
BOTW_EXPORT(0x0208be98, &PriestBossBlownOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
