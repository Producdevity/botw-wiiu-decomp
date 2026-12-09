// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemoveRigidBody.h"

namespace uking::action {

bool RemoveRigidBody::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a2c0u, 0x1048a2c4u, 0x100946fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100946ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100946dcu>>(type);
}

bool RemoveRigidBody::init_(sead::Heap* heap) { return true; }

void RemoveRigidBody::leave_() {}

void RemoveRigidBody::loadParams_() { getStaticParam(&mChangeLayer_s, "ChangeLayer"); }

BOTW_EXPORT(0x02383b58, &RemoveRigidBody::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023838c4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02383918, &RemoveRigidBody::init_);
BOTW_EXPORT(0x02383a34, &RemoveRigidBody::leave_);
BOTW_EXPORT(0x02383a38, &RemoveRigidBody::loadParams_);

} // namespace uking::action
