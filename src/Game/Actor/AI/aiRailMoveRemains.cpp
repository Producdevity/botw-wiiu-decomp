// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRailMoveRemains.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void RailMoveRemains::loadParams_() {
    getStaticParam(&mReactivateTime_s, "ReactivateTime");
    getStaticParam(&mFrontCheckMinDist_s, "FrontCheckMinDist");
    getStaticParam(&mFrontDirUpdateInterval_s, "FrontDirUpdateInterval");
    getStaticParam(&mSpeedScale_s, "SpeedScale");
    getStaticParam(&mInitPosByRailRatio_s, "InitPosByRailRatio");
}

bool RailMoveRemains::init_(sead::Heap* heap) { return true; }

bool RailMoveRemains::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a240u, 0x1048b98cu, 0x10144848u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10144838u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10144828u>>(type);
}

void RailMoveRemains::leave_() {}

BOTW_EXPORT(0x02849d20, &RailMoveRemains::loadParams_);

BOTW_EXPORT(0x02848cb0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02848d04, &RailMoveRemains::init_);
BOTW_EXPORT(0x0284ac4c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0284ac94, &RailMoveRemains::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0284ad50, &RailMoveRemains::leave_);

} // namespace uking::ai
