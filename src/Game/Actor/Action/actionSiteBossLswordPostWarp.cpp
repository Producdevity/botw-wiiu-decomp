// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossLswordPostWarp.h"

namespace uking::action {

void SiteBossLswordPostWarp::loadParams_() {
    botw::abi::call<void>(0x022d931cu, this); // uking::action::LastBossPostNormalWarp::loadParams_
    getStaticParam(&mCancelSleepPartsName_s, "CancelSleepPartsName");
}

bool SiteBossLswordPostWarp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a724u, 0x1048a728u, 0x100a221cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104898f8u, 0x104898f4u, 0x100a220cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a21fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a21ecu>>(type);
}

bool SiteBossLswordPostWarp::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022d8b48u, this, heap);
}
void SiteBossLswordPostWarp::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x022d8b50u, this, params);
}
void SiteBossLswordPostWarp::leave_() { botw::abi::tail_call<void>(0x022d9208u, this); }

BOTW_EXPORT(0x023ca030, &SiteBossLswordPostWarp::init_);
BOTW_EXPORT(0x023ca034, &SiteBossLswordPostWarp::enter_);
BOTW_EXPORT(0x023ca2d0, &SiteBossLswordPostWarp::leave_);
BOTW_EXPORT(0x023ca2d4, &SiteBossLswordPostWarp::loadParams_);

BOTW_EXPORT(0x023c9fdc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022d8930u>);
BOTW_EXPORT(0x023ca5dc, &SiteBossLswordPostWarp::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
