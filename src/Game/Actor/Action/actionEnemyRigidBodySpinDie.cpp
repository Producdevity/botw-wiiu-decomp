// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyRigidBodySpinDie.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct SpinDieActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mRigidBody{};
};
BOTW_CHECK_OFFSET(SpinDieActorView, mRigidBody, 0xf4);

} // namespace

void EnemyRigidBodySpinDie::calc_() {
    botw::abi::call<void>(0x021893a0u, this);
    if (static_cast<u8>(mFirstFrame) != 0) {
        mFirstFrame = 0;
        return;
    }
    if (!detail::readBool(*mIsFinishedByBgHit_s))
        return;
    auto* actor = reinterpret_cast<SpinDieActorView*>(detail::ptrOf(mActor));
    void* rb = detail::ptrOf(actor->mRigidBody);
    if (rb == nullptr)
        return;
    botw::GuestLocal<be<u32>> key;
    *key = 0x10039d34u;
    if (botw::abi::call<u32>(0x033a5a64u, rb, 0u, key.ptr()) != 0)
        detail::setFinished(this);
}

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

void EnemyRigidBodySpinDie::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x2c, static_cast<u8>(1u));
    botw::abi::call<void>(0x0218906cu, this);
    void* ptr_1 = detail::readPtr(this, 0x24);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        return;
    }
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(this, 0x24);
    botw::abi::call<void>(0x037946f0u, this, val_4, 0u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x02189dfc, &EnemyRigidBodySpinDie::enter_);
BOTW_EXPORT(0x02189e7c, &EnemyRigidBodySpinDie::calc_);
BOTW_EXPORT(0x02189df8, &EnemyRigidBodySpinDie::init_);
BOTW_EXPORT(0x02189f18, &EnemyRigidBodySpinDie::leave_);
BOTW_EXPORT(0x02189f1c, &EnemyRigidBodySpinDie::loadParams_);

BOTW_EXPORT(0x02189da4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02189010u>);
BOTW_EXPORT(0x0218a548, &EnemyRigidBodySpinDie::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
