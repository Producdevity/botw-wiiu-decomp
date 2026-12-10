// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetImpulseDamageMin.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void SetImpulseDamageMin::loadParams_() {
    getStaticParam(&mReactionLevel_s, "ReactionLevel");
    getStaticParam(&mIsGuardable_s, "IsGuardable");
    getStaticParam(&mIsGuarantee_s, "IsGuarantee");
}

bool SetImpulseDamageMin::init_(sead::Heap* heap) { return true; }

bool SetImpulseDamageMin::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a4fcu, 0x1048a500u, 0x1009b6f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009b6e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009b6d0u>>(type);
}

void SetImpulseDamageMin::leave_() {
    botw::abi::tail_call<void>(0x0295163cu, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x023a6964, &SetImpulseDamageMin::leave_);
BOTW_EXPORT(0x023a696c, &SetImpulseDamageMin::loadParams_);

BOTW_EXPORT(0x023a67c0, &constructAction<SetImpulseDamageMin, 0x1009b738u>);
BOTW_EXPORT(0x023a684c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a68a0, &SetImpulseDamageMin::init_);
BOTW_EXPORT(0x023a6b4c, &SetImpulseDamageMin::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
