// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGraveAttack.h"

namespace uking::action {

void GraveAttack::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mKeepTime_s, "KeepTime");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
}

bool GraveAttack::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489244u, 0x10489248u, 0x10067470u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10067460u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10067450u>>(type);
}

BOTW_EXPORT(0x0226a628, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0226a99c, &GraveAttack::loadParams_);
BOTW_EXPORT(0x0226ab10, &GraveAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
