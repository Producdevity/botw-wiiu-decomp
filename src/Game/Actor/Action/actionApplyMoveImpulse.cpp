// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionApplyMoveImpulse.h"

#include "Game/Actor/Action/actionCommon.h"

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

void ApplyMoveImpulse::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x19, static_cast<u8>(0u));
    detail::writeField<u8>(this, 0x18, static_cast<u8>(0u));
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x020db4d0, &ApplyMoveImpulse::enter_);
BOTW_EXPORT(0x020db474, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020dba80, &ApplyMoveImpulse::loadParams_);
BOTW_EXPORT(0x020dbdbc, &ApplyMoveImpulse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
