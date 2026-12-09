// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSpearBlownOff.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void SiteBossSpearBlownOff::loadParams_() {
    botw::abi::call<void>(0x023bdcf8u, this); // uking::action::SiteBossBowBlowOff::loadParams_
    getStaticParam(&mDownTimeAtLater_s, "DownTimeAtLater");
}

bool SiteBossSpearBlownOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a7a4u, 0x1048a7a0u, 0x100a40c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a6b4u, 0x1048a6b8u, 0x100a40b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104898bcu, 0x104898c0u, 0x100a40a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048710cu, 0x10487110u, 0x100a4094u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487104u, 0x10487108u, 0x100a4084u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a4074u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a4064u>>(type);
}

bool SiteBossSpearBlownOff::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023bda54u, this, heap);
}
void SiteBossSpearBlownOff::calc_() { botw::abi::tail_call<void>(0x023bdb54u, this); }
void SiteBossSpearBlownOff::leave_() { botw::abi::tail_call<void>(0x023bdc40u, this); }

BOTW_EXPORT(0x023d8b68, &SiteBossSpearBlownOff::init_);
BOTW_EXPORT(0x023d8c64, &SiteBossSpearBlownOff::calc_);
BOTW_EXPORT(0x023d8c68, &SiteBossSpearBlownOff::leave_);
BOTW_EXPORT(0x023d8c6c, &SiteBossSpearBlownOff::loadParams_);

BOTW_EXPORT(0x023d8b14, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023bda00u>);
BOTW_EXPORT(0x023d8e1c, &SiteBossSpearBlownOff::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x023d8aa8,
            &constructActionWithPad<SiteBossSpearBlownOff, 0x100a410cu, 0x023bd970u, 0xe0u>);

} // namespace uking::action
