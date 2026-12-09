// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyChemicalSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool EnemyChemicalSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bc60u, 0x1048bc64u, 0x100e908cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e907cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e906cu>>(type);
}

void EnemyChemicalSelect::leave_() {}

void EnemyChemicalSelect::loadParams_() {
    getStaticParam(&mIsCheckActive_s, "IsCheckActive");
    getStaticParam(&mChmObjName_s, "ChmObjName");
}

bool EnemyChemicalSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool EnemyChemicalSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x0259d4cc, &EnemyChemicalSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0259d1ec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0259d398, &EnemyChemicalSelect::leave_);
BOTW_EXPORT(0x0259d39c, &EnemyChemicalSelect::loadParams_);

BOTW_EXPORT(0x0259d588, &EnemyChemicalSelect::isFinished);

BOTW_EXPORT(0x0259d5c4, &EnemyChemicalSelect::isFailed);

} // namespace uking::ai
