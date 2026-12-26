// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyRigidBodyDie.h"

#include "Game/Actor/Action/actionCommon.h"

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

void EnemyRigidBodyDie::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0218906cu, this);
    void* ptr_1 = detail::readPtr(this, 0x1c);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        return;
    }
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(this, 0x1c);
    botw::abi::call<void>(0x037946f0u, this, val_4, 0u, 0u, 0u, -1.0f);
}

void EnemyRigidBodyDie::calc_() {
    botw::abi::call<void>(0x021893a0u, this);
    u32 res_1 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_1 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x02188938, &EnemyRigidBodyDie::enter_);
BOTW_EXPORT(0x021889b0, &EnemyRigidBodyDie::calc_);
BOTW_EXPORT(0x02188a00, &EnemyRigidBodyDie::loadParams_);
BOTW_EXPORT(0x02188934, &EnemyRigidBodyDie::init_);
BOTW_EXPORT(0x021889fc, &EnemyRigidBodyDie::leave_);
BOTW_EXPORT(0x021888e0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02189010u>);
BOTW_EXPORT(0x02188ea8, &EnemyRigidBodyDie::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
