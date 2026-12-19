// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPreyNormal.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

#if BOTW_GUEST_LAYOUT
void initVec3(void* base, u32 offset, f32 x, f32 y, f32 z) {
    fieldAt<be<f32>>(base, offset) = x;
    fieldAt<be<f32>>(base, offset + 4u) = y;
    fieldAt<be<f32>>(base, offset + 8u) = z;
}

void initLinkSlot34(void* base, u32 offset, u32 derived_vtable) {
    u8* slot = static_cast<u8*>(base) + offset;
    fieldAt<be<u32>>(slot, 0x20u) = 0x10138c90u;
    botw::abi::call<void>(0x0378dca0u, slot);
    fieldAt<be<u32>>(slot, 0x0cu) = 0xffffffffu;
    fieldAt<be<u32>>(slot, 0x10u) = 0xffffffffu;
    fieldAt<be<u32>>(slot, 0x14u) = 0u;
    fieldAt<be<u32>>(slot, 0x18u) = 0u;
    fieldAt<u8>(slot, 0x1cu) = 0u;
    fieldAt<be<u32>>(slot, 0x20u) = derived_vtable;
    botw::abi::call<void>(0x0378dca0u, slot + 0x24u);
}
#endif

} // namespace

PreyNormal* PreyNormal::construct(PreyNormal* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<PreyNormal*>(kOperatorNew, 0x260u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x10139298u);

    for (u32 off = 0x20u; off <= 0x70u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    fieldAt<be<u32>>(self, 0x80u) = 0u;
    fieldAt<be<u32>>(self, 0x84u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x88u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x8cu) = 0u;
    fieldAt<be<u32>>(self, 0x90u) = 0u;
    fieldAt<be<u32>>(self, 0x94u) = 0u;
    fieldAt<be<u32>>(self, 0x98u) = 0u;

    for (u32 off = 0x9cu; off <= 0xe4u; off += 12u)
        initVec3(self, off, 0.0f, 0.0f, 0.0f);

    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xfcu);

    fieldAt<u8>(self, 0x108u) = 0u;
    fieldAt<u8>(self, 0x109u) = 1u;
    fieldAt<u8>(self, 0x10au) = 1u;
    fieldAt<u8>(self, 0x10bu) = 0u;
    fieldAt<u8>(self, 0x10cu) = 1u;
    fieldAt<be<u32>>(self, 0x110u) = 0xffffffffu;
    fieldAt<u8>(self, 0x114u) = 0u;
    fieldAt<u8>(self, 0x115u) = 0u;
    fieldAt<u8>(self, 0x116u) = 0u;

    fieldAt<gptr<void>>(self, 0x124u) = reinterpret_cast<u8*>(self) + 0x134u;
    fieldAt<be<u32>>(self, 0x128u) = 5u;
    fieldAt<be<u32>>(self, 0x12cu) = 0u;
    fieldAt<be<u32>>(self, 0x130u) = 0u;

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x148u) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0x14cu) = 0x08000007u;
    fieldAt<u8>(self, 0x150u) = 0u;
    fieldAt<be<u32>>(self, 0x154u) = 0x10138c78u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x158u);
    fieldAt<be<u32>>(self, 0x164u) = 0u;

    initLinkSlot34(self, 0x168u, 0x101acf38u);
    fieldAt<be<u32>>(self, 0x198u) = 0u;

    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x19cu);
    initVec3(self, 0x1a8u, 0.0f, 0.0f, 0.0f);
    initVec3(self, 0x1b4u, 0.0f, 0.0f, 0.0f);
    fieldAt<u8>(self, 0x1c0u) = 0u;

    fieldAt<be<u32>>(self, 0x1c4u) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0x1c8u) = 0x080000a4u;
    fieldAt<u8>(self, 0x1ccu) = 0u;
    fieldAt<be<u32>>(self, 0x1d0u) = 0x10138cb0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x1d4u);
    fieldAt<be<u32>>(self, 0x1f8u) = 0u;

    initLinkSlot34(self, 0x1fcu, 0x101acec8u);
    fieldAt<be<u32>>(self, 0x244u) = 0u;

    initVec3(self, 0x248u, 0.0f, 0.0f, 0.0f);
    initVec3(self, 0x254u, 0.0f, 0.0f, 0.0f);
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool PreyNormal::init_(sead::Heap* heap) {
    virtualCall<void>(this, 0x0Cu, 8, heap);
    return true;
}

void PreyNormal::leave_() { botw::abi::call<void>(0x02950880u, rawPtr(mActor)); }

void PreyNormal::loadParams_() {
    getStaticParam(&mChangeBattleStateRadius_s, "ChangeBattleStateRadius");
    getStaticParam(&mCounterAttackRadius_s, "CounterAttackRadius");
    getStaticParam(&mCounterAttackRate_s, "CounterAttackRate");
    getStaticParam(&mAddCautionLevelVal_s, "AddCautionLevelVal");
    getStaticParam(&mAutoReduceCautionLevelVal_s, "AutoReduceCautionLevelVal");
    getStaticParam(&mLimitOverReduceCautionLevelVal_s, "LimitOverReduceCautionLevelVal");
    getStaticParam(&mAwnRangeScaleWhenAttention_s, "AwnRangeScaleWhenAttention");
    getStaticParam(&mTargetLostTime_s, "TargetLostTime");
    getStaticParam(&mAllowRoarRadius_s, "AllowRoarRadius");
    getStaticParam(&mEscapeWaterFlowLimit_s, "EscapeWaterFlowLimit");
    getStaticParam(&mNewFoodAddTime_s, "NewFoodAddTime");
    getStaticParam(&mIsUseEscapeState_s, "IsUseEscapeState");
    getStaticParam(&mIsPositiveAttacker_s, "IsPositiveAttacker");
    getStaticParam(&mIsSearchTarget_s, "IsSearchTarget");
    getStaticParam(&mIsEmitForceEscapeSignal_s, "IsEmitForceEscapeSignal");
    getStaticParam(&mIsReceivedForceEscapeSignal_s, "IsReceivedForceEscapeSignal");
    getStaticParam(&mIsCheckSandStorm_s, "IsCheckSandStorm");
    getMapUnitParam(&mIsLocatorCreate_m, "IsLocatorCreate");
    getMapUnitParam(&mEnableNoEntryAreaCheck_m, "EnableNoEntryAreaCheck");
}

bool PreyNormal::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd14u, 0x1048dd18u, 0x10160c94u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1a4u, 0x1048b1a8u, 0x10160c84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10160c74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10160c64u>>(type);
}

BOTW_EXPORT(0x027f04ec, &PreyNormal::construct);
BOTW_EXPORT(0x027f0ce8, &PreyNormal::init_);
BOTW_EXPORT(0x027f5fa0, &PreyNormal::leave_);
BOTW_EXPORT(0x027f606c, &PreyNormal::loadParams_);
BOTW_EXPORT(0x027f9758, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027f9794, &aiPostLeave);
BOTW_EXPORT(0x0290777c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027f0bf0u>);
BOTW_EXPORT(0x029078b8, &PreyNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
