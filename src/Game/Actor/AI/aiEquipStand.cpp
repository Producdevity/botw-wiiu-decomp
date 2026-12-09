// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEquipStand.h"

namespace uking::ai {

bool EquipStand::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bf0cu, 0x1048bf10u, 0x100f5278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f5268u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f5258u>>(type);
}

bool EquipStand::init_(sead::Heap* heap) { return true; }

void EquipStand::loadParams_() {
    getStaticParam(&mDisplayAttKey_s, "DisplayAttKey");
    getStaticParam(&mTakeOutAttKey_s, "TakeOutAttKey");
    getMapUnitParam(&mEquipStandSlot_m, "EquipStandSlot");
    getAITreeVariable(&mEquipDisplayChild_a, "EquipDisplayChild");
}

BOTW_EXPORT(0x02606830, &EquipStand::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02605b90, &EquipStand::init_);
BOTW_EXPORT(0x02606258, &EquipStand::loadParams_);

} // namespace uking::ai
