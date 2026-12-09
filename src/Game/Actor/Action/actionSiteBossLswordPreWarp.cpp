// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossLswordPreWarp.h"

namespace uking::action {

void SiteBossLswordPreWarp::loadParams_() {
    botw::abi::call<void>(0x022da958u, this); // uking::action::LastBossPreNormalWarp::loadParams_
    getStaticParam(&mSleepPartsName_s, "SleepPartsName");
}

bool SiteBossLswordPreWarp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a72cu, 0x1048a730u, 0x100a23e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104898fcu, 0x10489900u, 0x100a23d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a23c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a23b8u>>(type);
}

bool SiteBossLswordPreWarp::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022da314u, this, heap);
}
void SiteBossLswordPreWarp::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x022da31cu, this, params);
}
void SiteBossLswordPreWarp::leave_() { botw::abi::tail_call<void>(0x022da954u, this); }

BOTW_EXPORT(0x023ca7c0, &SiteBossLswordPreWarp::init_);
BOTW_EXPORT(0x023ca7c4, &SiteBossLswordPreWarp::enter_);
BOTW_EXPORT(0x023ca9a8, &SiteBossLswordPreWarp::leave_);
BOTW_EXPORT(0x023ca9ac, &SiteBossLswordPreWarp::loadParams_);

BOTW_EXPORT(0x023ca76c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022da2c0u>);
BOTW_EXPORT(0x023caccc, &SiteBossLswordPreWarp::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
