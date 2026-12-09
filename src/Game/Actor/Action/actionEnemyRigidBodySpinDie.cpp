// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyRigidBodySpinDie.h"

namespace uking::action {

void EnemyRigidBodySpinDie::loadParams_() {
    botw::abi::call<void>(0x02189484u, this); // base::loadParams_
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRiseSpeed_s, "RiseSpeed");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mIsFinishedByBgHit_s, "IsFinishedByBgHit");
    getStaticParam(&mASName_s, "ASName");
}

bool EnemyRigidBodySpinDie::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104881ccu, 0x104881c8u, 0x10039d24u>,
        sead::RuntimeTypeInfo::TypeNode<0x104881b4u, 0x104881b0u, 0x10039d14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10039d04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10039cf4u>>(type);
}

bool EnemyRigidBodySpinDie::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02189064u, this, heap);
}
void EnemyRigidBodySpinDie::leave_() { botw::abi::tail_call<void>(0x02189480u, this); }

BOTW_EXPORT(0x02189df8, &EnemyRigidBodySpinDie::init_);
BOTW_EXPORT(0x02189f18, &EnemyRigidBodySpinDie::leave_);
BOTW_EXPORT(0x02189f1c, &EnemyRigidBodySpinDie::loadParams_);

BOTW_EXPORT(0x02189da4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02189010u>);
BOTW_EXPORT(0x0218a548, &EnemyRigidBodySpinDie::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
