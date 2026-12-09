// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwarmDamagedBase.h"

namespace uking::action {

void SwarmDamagedBase::loadParams_() {
    getStaticParam(&mIgnoreHitGroundTime_s, "IgnoreHitGroundTime");
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mRiseSpeedMin_s, "RiseSpeedMin");
    getStaticParam(&mSubAccRateMin_s, "SubAccRateMin");
    getStaticParam(&mSubAccRateMax_s, "SubAccRateMax");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mIsCreateDeadActor_s, "IsCreateDeadActor");
    getMapUnitParam(&mSubUnitNum_m, "SubUnitNum");
    getMapUnitParam(&mPatternID_m, "PatternID");
}

bool SwarmDamagedBase::init_(sead::Heap* heap) { return true; }

void SwarmDamagedBase::leave_() {}

bool SwarmDamagedBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aa24u, 0x1048aa20u, 0x100abaa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100aba90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100aba80u>>(type);
}

BOTW_EXPORT(0x0240840c, &SwarmDamagedBase::loadParams_);

BOTW_EXPORT(0x02407aa8, &SwarmDamagedBase::init_);
BOTW_EXPORT(0x02408408, &SwarmDamagedBase::leave_);
BOTW_EXPORT(0x02408b84, &SwarmDamagedBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
