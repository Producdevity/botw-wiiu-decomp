// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEquipStand.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using EquipActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100f5288u>;

struct EquipIterStorage {
    be<bool> valid;
    u8 pad[3];
    be<u32> idx;
    be<bool> flag;
    u8 pad2[3];
};

} // namespace

bool EquipStand::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bf0cu, 0x1048bf10u, 0x100f5278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f5268u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f5258u>>(type);
}

bool EquipStand::init_(sead::Heap* heap) { return true; }

void EquipStand::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    *static_cast<gptr<void>*>(static_cast<void*>(mEquipDisplayChild_a)) = &fieldAt<u8>(this, 0x6C);
    botw::abi::call<void>(0x0339bd70u, static_cast<void*>(mActor));
    fieldAt<be<bool>>(this, 0x68) = false;
    if (botw::abi::call<bool>(0x02b26288u, static_cast<s32>(*mEquipStandSlot_m)))
        botw::abi::call<void>(0x02605c34u, this);
    else
        botw::abi::call<void>(0x02605cb0u, this);
    fieldAt<be<u32>>(this, 0x44) = 0x01800020u;
}

void EquipStand::leave_() {
    *static_cast<gptr<void>*>(static_cast<void*>(mEquipDisplayChild_a)) = nullptr;
}

void EquipStand::loadParams_() {
    getStaticParam(&mDisplayAttKey_s, "DisplayAttKey");
    getStaticParam(&mTakeOutAttKey_s, "TakeOutAttKey");
    getMapUnitParam(&mEquipStandSlot_m, "EquipStandSlot");
    getAITreeVariable(&mEquipDisplayChild_a, "EquipDisplayChild");
}

BOTW_EXPORT(0x02606830, &EquipStand::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02605b90, &EquipStand::init_);
BOTW_EXPORT(0x02605d2c, &EquipStand::enter_);
BOTW_EXPORT(0x02606248, &EquipStand::leave_);
BOTW_EXPORT(0x02606258, &EquipStand::loadParams_);
} // namespace uking::ai
