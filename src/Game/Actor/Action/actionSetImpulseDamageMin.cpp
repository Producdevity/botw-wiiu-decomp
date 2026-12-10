// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetImpulseDamageMin.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void SetImpulseDamageMin::loadParams_() {
    getStaticParam(&mReactionLevel_s, "ReactionLevel");
    getStaticParam(&mIsGuardable_s, "IsGuardable");
    getStaticParam(&mIsGuarantee_s, "IsGuarantee");
}

bool SetImpulseDamageMin::init_(sead::Heap* heap) { return true; }

void SetImpulseDamageMin::enter_(ksys::act::ai::InlineParamPack* params) {
    void* actor = detail::ptrOf(mActor);
    const f32 dmg_f = detail::vcallAt<f32>(this, 0x0c, 0x104);
    const s32 dmg = static_cast<s32>(dmg_f);

    s32 level = static_cast<s32>(*detail::ptrOf(mReactionLevel_s));
    if (level < 0) {
        level = (dmg - 1) / 4;
        if (level < 0)
            level = 0;
        else if (level > 2)
            level = 2;
    }

    const u8 is_guardable = *reinterpret_cast<const u8*>(detail::ptrOf(mIsGuardable_s));
    const u8 is_guarantee = *reinterpret_cast<const u8*>(detail::ptrOf(mIsGuarantee_s));
    botw::abi::call<void>(0x02951370u, actor, dmg, static_cast<u32>(level) & 0xffu,
                          static_cast<u32>(is_guardable), static_cast<u32>(is_guarantee), 0u, 0u);
    mFlags.set(0x04);
}

bool SetImpulseDamageMin::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a4fcu, 0x1048a500u, 0x1009b6f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009b6e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009b6d0u>>(type);
}

void SetImpulseDamageMin::leave_() {
    botw::abi::tail_call<void>(0x0295163cu, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x023a68a8, &SetImpulseDamageMin::enter_);
BOTW_EXPORT(0x023a6964, &SetImpulseDamageMin::leave_);
BOTW_EXPORT(0x023a696c, &SetImpulseDamageMin::loadParams_);

BOTW_EXPORT(0x023a67c0, &constructAction<SetImpulseDamageMin, 0x1009b738u>);
BOTW_EXPORT(0x023a684c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a68a0, &SetImpulseDamageMin::init_);
BOTW_EXPORT(0x023a6b4c, &SetImpulseDamageMin::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
