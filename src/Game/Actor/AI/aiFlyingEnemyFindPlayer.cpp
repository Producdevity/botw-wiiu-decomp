#include "Game/Actor/AI/aiFlyingEnemyFindPlayer.h"

namespace uking::ai {

bool FlyingEnemyFindPlayer::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02591bd4u, this, heap);
}

void FlyingEnemyFindPlayer::leave_() { botw::abi::call<void>(0x02592d54u, this); }

bool FlyingEnemyFindPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b5e8u, 0x1048b5ecu, 0x100f7a64u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b5e0u, 0x1048b5e4u, 0x100f7a44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f7a34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f7a24u>>(type);
}

void FlyingEnemyFindPlayer::loadParams_() { botw::abi::call<void>(0x02594ef8u, this); }

BOTW_EXPORT(0x026188b8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0261890c, &FlyingEnemyFindPlayer::init_);
BOTW_EXPORT(0x02618918, &FlyingEnemyFindPlayer::leave_);
BOTW_EXPORT(0x02618e18, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02618e54, &aiPostLeave);
BOTW_EXPORT(0x02618ecc, &FlyingEnemyFindPlayer::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0261891c, &FlyingEnemyFindPlayer::loadParams_);

} // namespace uking::ai
