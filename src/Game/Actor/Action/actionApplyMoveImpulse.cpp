// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionApplyMoveImpulse.h"

namespace uking::action {

void ApplyMoveImpulse::loadParams_() {
    getStaticParam(&mFellImpRate_s, "FellImpRate");
    getStaticParam(&mFellRotRate_s, "FellRotRate");
}

bool ApplyMoveImpulse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487608u, 0x10487604u, 0x1001b374u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001b364u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001b354u>>(type);
}

BOTW_EXPORT(0x020db474, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020dba80, &ApplyMoveImpulse::loadParams_);
BOTW_EXPORT(0x020dbdbc, &ApplyMoveImpulse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
