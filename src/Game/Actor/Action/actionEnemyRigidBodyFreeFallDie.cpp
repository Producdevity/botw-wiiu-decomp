// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyRigidBodyFreeFallDie.h"

namespace uking::action {

bool EnemyRigidBodyFreeFallDie::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104881c0u, 0x104881c4u, 0x10039bc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104881b4u, 0x104881b0u, 0x10039bb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10039ba8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10039b98u>>(type);
}

bool EnemyRigidBodyFreeFallDie::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02189064u, this, heap);
}
void EnemyRigidBodyFreeFallDie::leave_() { botw::abi::tail_call<void>(0x02189480u, this); }

void EnemyRigidBodyFreeFallDie::loadParams_() {
    botw::abi::call<void>(0x02189484u, this);
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x02189aac, &EnemyRigidBodyFreeFallDie::loadParams_);
BOTW_EXPORT(0x021899e0, &EnemyRigidBodyFreeFallDie::init_);
BOTW_EXPORT(0x02189aa8, &EnemyRigidBodyFreeFallDie::leave_);
BOTW_EXPORT(0x0218998c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02189010u>);
BOTW_EXPORT(0x02189be0, &EnemyRigidBodyFreeFallDie::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
