// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWaterFall.h"

namespace uking::action {

void PlayerWaterFall::loadParams_() {
    getStaticParam(&mSpeedClimb_s, "SpeedClimb");
    getDynamicParam(&mRailPtr_d, "RailPtr");
    getDynamicParam(&mFrontDir_d, "FrontDir");
}

bool PlayerWaterFall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900ccu, 0x10491170u, 0x101dd674u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dd664u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dd654u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dd644u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dd634u>>(type);
}

bool PlayerWaterFall::isChangeable() const { return false; }

BOTW_EXPORT(0x02cf9314, &PlayerWaterFall::loadParams_);

BOTW_EXPORT(0x02cf9c28, &PlayerWaterFall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cf9d68, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cf9dbc, &PlayerWaterFall::isChangeable);

} // namespace uking::action
