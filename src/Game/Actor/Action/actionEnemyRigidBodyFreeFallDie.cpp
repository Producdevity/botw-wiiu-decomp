// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyRigidBodyFreeFallDie.h"

#include "Game/Actor/Action/actionCommon.h"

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

void EnemyRigidBodyFreeFallDie::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0218906cu, this);
    void* ptr_1 = detail::readPtr(this, 0x14);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        return;
    }
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(this, 0x14);
    botw::abi::call<void>(0x037946f0u, this, val_4, 0u, 0u, 0u, -1.0f);
}

void EnemyRigidBodyFreeFallDie::calc_() {
    botw::abi::call<void>(0x021893a0u, this);
    u32 res_1 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_1 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x021899e4, &EnemyRigidBodyFreeFallDie::enter_);
BOTW_EXPORT(0x02189a5c, &EnemyRigidBodyFreeFallDie::calc_);
BOTW_EXPORT(0x02189aac, &EnemyRigidBodyFreeFallDie::loadParams_);
BOTW_EXPORT(0x021899e0, &EnemyRigidBodyFreeFallDie::init_);
BOTW_EXPORT(0x02189aa8, &EnemyRigidBodyFreeFallDie::leave_);
BOTW_EXPORT(0x0218998c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02189010u>);
BOTW_EXPORT(0x02189be0, &EnemyRigidBodyFreeFallDie::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
