// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossPreNormalWarp.h"

namespace uking::action {

void LastBossPreNormalWarp::loadParams_() {
    getStaticParam(&mPreWarpWaitTime_s, "PreWarpWaitTime");
    getStaticParam(&mPosReduce_s, "PosReduce");
    getStaticParam(&mIsDeleteEffect_s, "IsDeleteEffect");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mIsPartsWarpEffectSync_d, "IsPartsWarpEffectSync");
}

bool LastBossPreNormalWarp::init_(sead::Heap* heap) { return true; }

void LastBossPreNormalWarp::leave_() {}

bool LastBossPreNormalWarp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104898fcu, 0x10489900u, 0x10078048u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10078038u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10078028u>>(type);
}

BOTW_EXPORT(0x022da958, &LastBossPreNormalWarp::loadParams_);

BOTW_EXPORT(0x022da2c0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022da314, &LastBossPreNormalWarp::init_);
BOTW_EXPORT(0x022da954, &LastBossPreNormalWarp::leave_);
BOTW_EXPORT(0x022db270, &LastBossPreNormalWarp::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
