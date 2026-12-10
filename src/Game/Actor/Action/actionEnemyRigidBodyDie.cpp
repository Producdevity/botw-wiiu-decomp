// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyRigidBodyDie.h"

namespace uking::action {

bool EnemyRigidBodyDie::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104881bcu, 0x104881b8u, 0x10039888u>,
        sead::RuntimeTypeInfo::TypeNode<0x104881b4u, 0x104881b0u, 0x10039878u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10039868u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10039858u>>(type);
}

bool EnemyRigidBodyDie::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02189064u, this, heap);
}
void EnemyRigidBodyDie::leave_() { botw::abi::tail_call<void>(0x02189480u, this); }

void EnemyRigidBodyDie::loadParams_() {
    botw::abi::call<void>(0x02189484u, this);
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRiseSpeed_s, "RiseSpeed");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x02188a00, &EnemyRigidBodyDie::loadParams_);
BOTW_EXPORT(0x02188934, &EnemyRigidBodyDie::init_);
BOTW_EXPORT(0x021889fc, &EnemyRigidBodyDie::leave_);
BOTW_EXPORT(0x021888e0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02189010u>);
BOTW_EXPORT(0x02188ea8, &EnemyRigidBodyDie::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
