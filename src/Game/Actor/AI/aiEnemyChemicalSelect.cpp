// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyChemicalSelect.h"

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

BOTW_EXPORT(0x0259d4cc, &EnemyChemicalSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0259d1ec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0259d398, &EnemyChemicalSelect::leave_);
BOTW_EXPORT(0x0259d39c, &EnemyChemicalSelect::loadParams_);

} // namespace uking::ai
