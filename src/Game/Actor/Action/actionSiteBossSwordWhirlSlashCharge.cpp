// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordWhirlSlashCharge.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SiteBossSwordWhirlSlashCharge::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a828u, 0x1048a82cu, 0x100a6300u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489938u, 0x10489934u, 0x100a62f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a62e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a62d0u>>(type);
}

bool SiteBossSwordWhirlSlashCharge::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022df344u, this, heap);
}
void SiteBossSwordWhirlSlashCharge::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x022df34cu, this, params);
}
void SiteBossSwordWhirlSlashCharge::calc_() { botw::abi::tail_call<void>(0x022df6a4u, this); }
void SiteBossSwordWhirlSlashCharge::leave_() { botw::abi::tail_call<void>(0x022dfa14u, this); }
void SiteBossSwordWhirlSlashCharge::loadParams_() { botw::abi::tail_call<void>(0x022dfa18u, this); }

BOTW_EXPORT(0x023e5ba0, &SiteBossSwordWhirlSlashCharge::init_);
BOTW_EXPORT(0x023e5ba4, &SiteBossSwordWhirlSlashCharge::enter_);
BOTW_EXPORT(0x023e5ba8, &SiteBossSwordWhirlSlashCharge::calc_);
BOTW_EXPORT(0x023e5bac, &SiteBossSwordWhirlSlashCharge::leave_);
BOTW_EXPORT(0x023e5bb0, &SiteBossSwordWhirlSlashCharge::loadParams_);
BOTW_EXPORT(0x023e5b4c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022df2f0u>);
BOTW_EXPORT(0x023e5e7c, &SiteBossSwordWhirlSlashCharge::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x023e5ae8,
    &constructActionWithPad<SiteBossSwordWhirlSlashCharge, 0x100a6324u, 0x022df220u, 0x48u>);

} // namespace uking::action
