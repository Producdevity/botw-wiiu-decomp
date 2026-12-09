// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBackseatKorokWait.h"

namespace uking::action {

bool BackseatKorokWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487804u, 0x10487808u, 0x1001fd00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001fcf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001fce0u>>(type);
}

void BackseatKorokWait::leave_() {}

void BackseatKorokWait::loadParams_() {
    getStaticParam(&mAppearDist_s, "AppearDist");
    getStaticParam(&mDisappearDist_s, "DisappearDist");
    getStaticParam(&mWaitASName_s, "WaitASName");
    getStaticParam(&mAppearASName_s, "AppearASName");
    getStaticParam(&mDisappearASName_s, "DisappearASName");
    getMapUnitParam(&mPlacementType_m, "PlacementType");
}

BOTW_EXPORT(0x020fa800, &BackseatKorokWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020f9bd4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020fa614, &BackseatKorokWait::leave_);
BOTW_EXPORT(0x020fa618, &BackseatKorokWait::loadParams_);

} // namespace uking::action
