// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkStalEnemyGrabOwnPart.h"

namespace uking::action {

void ForkStalEnemyGrabOwnPart::loadParams_() {
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getStaticParam(&mBoneName_s, "BoneName");
    getDynamicParam(&mPartIndex_d, "PartIndex");
}

bool ForkStalEnemyGrabOwnPart::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ddcu, 0x10488de0u, 0x10059a98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10059a88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10059a78u>>(type);
}

BOTW_EXPORT(0x02220964, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02220fe0, &ForkStalEnemyGrabOwnPart::loadParams_);
BOTW_EXPORT(0x0222146c, &ForkStalEnemyGrabOwnPart::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
