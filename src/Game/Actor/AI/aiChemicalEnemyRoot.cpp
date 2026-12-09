// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiChemicalEnemyRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void ChemicalEnemyRoot::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mIsElementNoHit_s, "IsElementNoHit");
    getStaticParam(&mIsElectricWater_s, "IsElectricWater");
    getStaticParam(&mColorASName_s, "ColorASName");
}

bool ChemicalEnemyRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b798u, 0x1048b79cu, 0x100d95a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x100d9590u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d9580u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d9570u>>(type);
}

BOTW_EXPORT(0x0253ca18, &ChemicalEnemyRoot::loadParams_);

BOTW_EXPORT(0x0253c560, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025e7324u>);
BOTW_EXPORT(0x0253cb4c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0253ccfc, &ChemicalEnemyRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
