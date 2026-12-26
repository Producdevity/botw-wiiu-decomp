// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossRandomHighWarp.h"

namespace uking::action {

void LastBossRandomHighWarp::loadParams_() {
    botw::abi::call<void>(0x022d78fcu, this); // uking::action::LastBossNormalWarp::loadParams_
    getStaticParam(&mHighPosWarpRate_s, "HighPosWarpRate");
    getStaticParam(&mRandomRate_s, "RandomRate");
    getStaticParam(&mHighOffsetY_s, "HighOffsetY");
    getStaticParam(&mLifeCondition_s, "LifeCondition");
}

bool LastBossRandomHighWarp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048990cu, 0x10489910u, 0x100784f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104898f0u, 0x104898ecu, 0x100784e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100784d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100784c8u>>(type);
}

void LastBossRandomHighWarp::calc_() { botw::abi::tail_call<void>(0x022d57e8u, this); }

bool LastBossRandomHighWarp::init_(sead::Heap* heap) {
    constexpr u32 kLastBossNormalWarpInit = 0x022d2fccu;
    if (!botw::abi::call<bool>(kLastBossNormalWarpInit, this, heap))
        return false;
    mWarpNum = 0;
    return true;
}

BOTW_EXPORT(0x022ddab8, &LastBossRandomHighWarp::calc_);
BOTW_EXPORT(0x022ddb28, &LastBossRandomHighWarp::loadParams_);

BOTW_EXPORT(0x022dd864, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022d2f54u>);
BOTW_EXPORT(0x022ddef0, &LastBossRandomHighWarp::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022dd8b8, &LastBossRandomHighWarp::init_);

} // namespace uking::action
