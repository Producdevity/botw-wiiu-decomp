// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDgnObjDlcGondolaCreateTag.h"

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

BOTW_EXPORT(0x0207551c, &DgnObjDlcGondolaCreateTag::loadParams_);
BOTW_EXPORT(0x02075cf0, &DgnObjDlcGondolaCreateTag::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
