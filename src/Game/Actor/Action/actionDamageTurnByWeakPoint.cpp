// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDamageTurnByWeakPoint.h"

namespace uking::action {

void DamageTurnByWeakPoint::loadParams_() {
    getStaticParam(&mTurnSpeed_s, "TurnSpeed");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mAngReduceRatio_s, "AngReduceRatio");
    getStaticParam(&mASName_s, "ASName");
}

bool DamageTurnByWeakPoint::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487d8cu, 0x10487d88u, 0x1002e8a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002e890u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002e880u>>(type);
}

BOTW_EXPORT(0x0214fc1c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0214ffc4, &DamageTurnByWeakPoint::loadParams_);
BOTW_EXPORT(0x02150340, &DamageTurnByWeakPoint::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
