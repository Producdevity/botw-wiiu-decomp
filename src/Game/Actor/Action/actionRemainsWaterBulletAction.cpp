// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsWaterBulletAction.h"

namespace uking::action {

void RemainsWaterBulletAction::loadParams_() {
    getStaticParam(&mSignASFrame_s, "SignASFrame");
    getStaticParam(&mMaxRotSpd_s, "MaxRotSpd");
    getStaticParam(&mMinRotSpd_s, "MinRotSpd");
    getStaticParam(&mEndTimer_s, "EndTimer");
    getStaticParam(&mIgnroeWater_s, "IgnroeWater");
    getStaticParam(&mIgnoreGravity_s, "IgnoreGravity");
    getStaticParam(&mUseParentRevDirRot_s, "UseParentRevDirRot");
    getStaticParam(&mSignASName_s, "SignASName");
}

bool RemainsWaterBulletAction::init_(sead::Heap* heap) { return true; }

bool RemainsWaterBulletAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a274u, 0x1048a270u, 0x100936d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100936c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100936b8u>>(type);
}

BOTW_EXPORT(0x0237b144, &RemainsWaterBulletAction::loadParams_);

BOTW_EXPORT(0x0237aebc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0237af10, &RemainsWaterBulletAction::init_);
BOTW_EXPORT(0x0237bdd4, &RemainsWaterBulletAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
