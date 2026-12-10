// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipDisplay.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void EquipDisplay::loadParams_() {
    getStaticParam(&mSwordEquipNode_s, "SwordEquipNode");
    getStaticParam(&mLSwordEquipNode_s, "LSwordEquipNode");
    getStaticParam(&mSpearEquipNode_s, "SpearEquipNode");
    getStaticParam(&mBowEquipNode_s, "BowEquipNode");
    getStaticParam(&mShieldEquipNode_s, "ShieldEquipNode");
    getMapUnitParam(&mEquipStandSlot_m, "EquipStandSlot");
    getMapUnitParam(&mEquipStandNode_m, "EquipStandNode");
    getAITreeVariable(&mEquipDisplayChild_a, "EquipDisplayChild");
}

bool EquipDisplay::init_(sead::Heap* heap) { return true; }

void EquipDisplay::leave_() {}

bool EquipDisplay::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104881f4u, 0x104881f8u, 0x1003a1b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003a194u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003a184u>>(type);
}

void EquipDisplay::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x24, static_cast<u8>(0u));
}

BOTW_EXPORT(0x0218bee8, &EquipDisplay::enter_);
BOTW_EXPORT(0x0218c450, &EquipDisplay::loadParams_);

BOTW_EXPORT(0x0218bee0, &EquipDisplay::init_);
BOTW_EXPORT(0x0218c44c, &EquipDisplay::leave_);
BOTW_EXPORT(0x0218c86c, &EquipDisplay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
