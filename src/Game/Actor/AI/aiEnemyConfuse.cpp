// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyConfuse.h"

namespace uking::ai {

bool EnemyConfuse::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bc78u, 0x1048bc7cu, 0x100e93d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e93c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e93b0u>>(type);
}

bool EnemyConfuse::init_(sead::Heap* heap) { return true; }

void EnemyConfuse::leave_() {}

void EnemyConfuse::loadParams_() { getStaticParam(&mConfuseTime_s, "ConfuseTime"); }

BOTW_EXPORT(0x0259e3e0, &EnemyConfuse::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0259df4c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0259dfa0, &EnemyConfuse::init_);
BOTW_EXPORT(0x0259e1bc, &EnemyConfuse::leave_);
BOTW_EXPORT(0x0259e1c0, &EnemyConfuse::loadParams_);

} // namespace uking::ai
