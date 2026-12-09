// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDamageField.h"

namespace uking::action {

bool DamageField::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487d80u, 0x10487d84u, 0x1002e6fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002e6bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002e6acu>>(type);
}

bool DamageField::init_(sead::Heap* heap) { return true; }

void DamageField::loadParams_() {
    getStaticParam(&mFieldType_s, "FieldType");
    getStaticParam(&mRigidSetName_s, "RigidSetName");
    getStaticParam(&mIsChangeRigidWorldMode_s, "IsChangeRigidWorldMode");
    getStaticParam(&mIsUseCollisionInfo_s, "IsUseCollisionInfo");
    getStaticParam(&mRigidBodyName_s, "RigidBodyName");
    getStaticParam(&mCollisionInfoName_s, "CollisionInfoName");
}

BOTW_EXPORT(0x0214fa78, &DamageField::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0214f484, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0214f4d8, &DamageField::init_);
BOTW_EXPORT(0x0214f89c, &DamageField::loadParams_);

} // namespace uking::action
