// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDgnObjDlcGondolaCreateTag.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void DgnObjDlcGondolaCreateTag::loadParams_() {
    getStaticParam(&mActorName_s, "ActorName");
    getMapUnitParam(&mIntervalTime_m, "IntervalTime");
    getMapUnitParam(&mRailMoveSpeed_m, "RailMoveSpeed");
}

bool DgnObjDlcGondolaCreateTag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486e94u, 0x10486e98u, 0x1000c918u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000c8c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000c8b8u>>(type);
}

bool DgnObjDlcGondolaCreateTag::init_(sead::Heap* heap) {
    (void)heap;
    botw::abi::call<void>(0x02074c58u, this);
    for (s32 i = 1; i <= 5; ++i) {
        const f32 offset = static_cast<f32>(i) * static_cast<f32>(*mIntervalTime_m);
        botw::abi::call<void>(0x02074d90u, this, &mInitialGondolas[i - 1], offset);
    }
    return true;
}

void DgnObjDlcGondolaCreateTag::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02074c58u, this);
    botw::abi::call<void>(0x02074d90u, this, &mCurrentGondola, 0.0f);
    mSpawnTimer = *mIntervalTime_m;
}

BOTW_EXPORT(0x02074f30, &DgnObjDlcGondolaCreateTag::init_);
BOTW_EXPORT(0x02074fd0, &DgnObjDlcGondolaCreateTag::enter_);
BOTW_EXPORT(0x0207551c, &DgnObjDlcGondolaCreateTag::loadParams_);
BOTW_EXPORT(0x02075cf0, &DgnObjDlcGondolaCreateTag::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
