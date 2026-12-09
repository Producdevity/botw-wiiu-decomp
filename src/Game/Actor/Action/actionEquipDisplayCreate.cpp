// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipDisplayCreate.h"

namespace uking::action {

void EquipDisplayCreate::loadParams_() {
    getStaticParam(&mDelayTimer_s, "DelayTimer");
    getStaticParam(&mSwordEquipNode_s, "SwordEquipNode");
    getStaticParam(&mLSwordEquipNode_s, "LSwordEquipNode");
    getStaticParam(&mSpearEquipNode_s, "SpearEquipNode");
    getStaticParam(&mBowEquipNode_s, "BowEquipNode");
    getStaticParam(&mShieldEquipNode_s, "ShieldEquipNode");
    getStaticParam(&mXLinkKey_s, "XLinkKey");
    getMapUnitParam(&mEquipStandSlot_m, "EquipStandSlot");
    getMapUnitParam(&mEquipStandNode_m, "EquipStandNode");
    getAITreeVariable(&mEquipDisplayChild_a, "EquipDisplayChild");
}

bool EquipDisplayCreate::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104881fcu, 0x10488200u, 0x1003a3b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003a3a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003a398u>>(type);
}

BOTW_EXPORT(0x0218d2ec, &EquipDisplayCreate::loadParams_);
BOTW_EXPORT(0x0218d728, &EquipDisplayCreate::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
