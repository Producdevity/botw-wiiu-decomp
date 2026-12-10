// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSwimEnemyRoam.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool SwimEnemyRoam::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd70u, 0x1048dd6cu, 0x10162920u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10162910u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10162900u>>(type);
}

void SwimEnemyRoam::leave_() { botw::abi::call<void>(0x02950880u, rawPtr(mActor)); }

void SwimEnemyRoam::loadParams_() {
    getStaticParam(&mRoamRadius_s, "RoamRadius");
    getStaticParam(&mRoamRatio_s, "RoamRatio");
    getStaticParam(&mRoamXRadius_s, "RoamXRadius");
    getStaticParam(&mRoamZRadius_s, "RoamZRadius");
}

bool SwimEnemyRoam::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x029127bc, &SwimEnemyRoam::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02911760, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02912330, &SwimEnemyRoam::leave_);
BOTW_EXPORT(0x02912338, &SwimEnemyRoam::loadParams_);

BOTW_EXPORT(0x02912878, &SwimEnemyRoam::isChangeable);

} // namespace uking::ai
