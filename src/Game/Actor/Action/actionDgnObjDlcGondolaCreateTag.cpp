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

void DgnObjDlcGondolaCreateTag::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02074c58u, this);
    botw::abi::call<void>(0x02074d90u, this, detail::fieldPtr(this, 0x670), 0.0f);
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mIntervalTime_m), 0x0);
    detail::writeField<f32>(this, 0x6ac, fval_1);
}

BOTW_EXPORT(0x02074fd0, &DgnObjDlcGondolaCreateTag::enter_);
BOTW_EXPORT(0x0207551c, &DgnObjDlcGondolaCreateTag::loadParams_);
BOTW_EXPORT(0x02075cf0, &DgnObjDlcGondolaCreateTag::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
