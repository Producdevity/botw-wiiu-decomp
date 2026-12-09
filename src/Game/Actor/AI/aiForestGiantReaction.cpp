// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiForestGiantReaction.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void ForestGiantReaction::loadParams_() {
    botw::abi::call<void>(0x025a1c34u, this); // uking::ai::EnemyDefaultReaction::loadParams_
    getStaticParam(&mRightLegArmorSlot_s, "RightLegArmorSlot");
    getStaticParam(&mLeftLegArmorSlot_s, "LeftLegArmorSlot");
    getStaticParam(&mTgLegL_s, "TgLegL");
    getStaticParam(&mBgLegL_s, "BgLegL");
    getStaticParam(&mTgLegR_s, "TgLegR");
    getStaticParam(&mBgLegR_s, "BgLegR");
    getStaticParam(&mTgArmR_s, "TgArmR");
}

bool ForestGiantReaction::init_(sead::Heap* heap) { return true; }

void ForestGiantReaction::leave_() { botw::abi::call<void>(0x025a1dd8u, this); }

bool ForestGiantReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c02cu, 0x1048c030u, 0x100f959cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1d4u, 0x1048b1d8u, 0x100f958cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f957cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f956cu>>(type);
}

BOTW_EXPORT(0x0262206c, &ForestGiantReaction::loadParams_);

BOTW_EXPORT(0x02622004, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02622058, &ForestGiantReaction::init_);
BOTW_EXPORT(0x02622068, &ForestGiantReaction::leave_);
BOTW_EXPORT(0x0262356c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026235bc, &ForestGiantReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
