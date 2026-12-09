// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStalEnemyDoShootPartSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool StalEnemyDoShootPartSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc18u, 0x1048dc1cu, 0x1015cdccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015cdbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015cdacu>>(type);
}

bool StalEnemyDoShootPartSelect::init_(sead::Heap* heap) { return true; }

void StalEnemyDoShootPartSelect::leave_() {}

void StalEnemyDoShootPartSelect::loadParams_() { getStaticParam(&mShootRate_s, "ShootRate"); }

BOTW_EXPORT(0x028ed450, &StalEnemyDoShootPartSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028ed13c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028ed190, &StalEnemyDoShootPartSelect::init_);
BOTW_EXPORT(0x028ed338, &StalEnemyDoShootPartSelect::leave_);
BOTW_EXPORT(0x028ed33c, &StalEnemyDoShootPartSelect::loadParams_);

BOTW_EXPORT(0x028ed0d0, (&constructAiZero<StalEnemyDoShootPartSelect, kAiCtor, 0x1015ce08u>));

} // namespace uking::ai
