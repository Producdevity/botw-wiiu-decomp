// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAddRigidBody.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AddRigidBody::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048728cu, 0x10487290u, 0x10015204u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100151f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100151e4u>>(type);
}

bool AddRigidBody::init_(sead::Heap* heap) { return true; }

void AddRigidBody::enter_(ksys::act::ai::InlineParamPack* params) {}

void AddRigidBody::leave_() {}

void AddRigidBody::loadParams_() { getStaticParam(&mResetLayer_s, "ResetLayer"); }

BOTW_EXPORT(0x020b4ee8, &AddRigidBody::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020b4c5c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020b4cb0, &AddRigidBody::init_);
BOTW_EXPORT(0x020b4cb8, &AddRigidBody::enter_);
BOTW_EXPORT(0x020b4dc4, &AddRigidBody::leave_);
BOTW_EXPORT(0x020b4dc8, &AddRigidBody::loadParams_);

BOTW_EXPORT(0x020b4bf0, &constructAction<AddRigidBody, 0x10015228u>);

} // namespace uking::action
