// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkTogglePriestBossFreeMoving.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForkTogglePriestBossFreeMoving::loadParams_() {
    getStaticParam(&mSetFreeMoving_s, "SetFreeMoving");
}

bool ForkTogglePriestBossFreeMoving::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486fa8u, 0x10486facu, 0x1000e508u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000e4f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000e4e8u>>(type);
}

BOTW_EXPORT(0x0207dbec, &constructAction<ForkTogglePriestBossFreeMoving, 0x1000e530u>);
BOTW_EXPORT(0x0207dc58, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0207dcf8, &ForkTogglePriestBossFreeMoving::loadParams_);
BOTW_EXPORT(0x0207de28, &ForkTogglePriestBossFreeMoving::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
