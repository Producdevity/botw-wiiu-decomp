// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAttackGraveChaseWithSensor.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void AttackGraveChaseWithSensor::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02505e0cu, this, params);
    void* actor = rawPtr(mActor);
    virtualCall<void>(&mRigidBodyGroupName_s, 0x04u, 2);
    const char* groupName = mRigidBodyGroupName_s.cstr();
    virtualCall<void>(&mRigidBodyName_s, 0x04u, 2);
    const char* bodyName = mRigidBodyName_s.cstr();

    void* body = botw::abi::call<void*>(0x037a7f44u, actor, groupName, bodyName);
    if (!body) {
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }
    if (botw::abi::call<s32>(0x03485c18u, body) == 0)
        botw::abi::call<void>(0x03485e4cu, body);
}

bool AttackGraveChaseWithSensor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b540u, 0x1048b544u, 0x100d2130u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b53cu, 0x1048b538u, 0x100d2120u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d2110u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d2100u>>(type);
}

void AttackGraveChaseWithSensor::leave_() { botw::abi::tail_call<void>(0x025063e0u, this); }

void AttackGraveChaseWithSensor::loadParams_() {
    botw::abi::call<void>(0x025063e4u, this); // uking::ai::AttackGraveChase::loadParams_
    getStaticParam(&mRigidBodyGroupName_s, "RigidBodyGroupName");
    getStaticParam(&mRigidBodyName_s, "RigidBodyName");
}

BOTW_EXPORT(0x025070b8, &AttackGraveChaseWithSensor::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02506cb0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02505c64u>);
BOTW_EXPORT(0x02506db4, &AttackGraveChaseWithSensor::enter_);
BOTW_EXPORT(0x02506f64, &AttackGraveChaseWithSensor::leave_);
BOTW_EXPORT(0x02506f68, &AttackGraveChaseWithSensor::loadParams_);

} // namespace uking::ai
