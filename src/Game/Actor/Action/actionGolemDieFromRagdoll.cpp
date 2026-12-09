// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGolemDieFromRagdoll.h"

namespace uking::action {

bool GolemDieFromRagdoll::init_(sead::Heap* heap) { return true; }

void GolemDieFromRagdoll::leave_() {}

bool GolemDieFromRagdoll::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104891a4u, 0x104891a0u, 0x10065860u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100657d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100657c8u>>(type);
}

BOTW_EXPORT(0x0226196c, &GolemDieFromRagdoll::init_);
BOTW_EXPORT(0x0226246c, &GolemDieFromRagdoll::leave_);
BOTW_EXPORT(0x02262b28, &GolemDieFromRagdoll::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
