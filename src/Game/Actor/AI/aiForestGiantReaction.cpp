// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiForestGiantReaction.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

ForestGiantReaction* ForestGiantReaction::construct(ForestGiantReaction* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<ForestGiantReaction*>(detail::allocObject(0x6cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025a0360u, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x100f9834u);
    detail::writeField<u32>(self, 0x3c, 0u);
    detail::writeField<u32>(self, 0x40, 0u);
    for (s32 off = 0x44; off <= 0x64; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    return self;
}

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

BOTW_EXPORT(0x02621ebc, &ForestGiantReaction::construct);
BOTW_EXPORT(0x0262206c, &ForestGiantReaction::loadParams_);

BOTW_EXPORT(0x02622004, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02622058, &ForestGiantReaction::init_);
BOTW_EXPORT(0x02622068, &ForestGiantReaction::leave_);
BOTW_EXPORT(0x0262356c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026235bc, &ForestGiantReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
