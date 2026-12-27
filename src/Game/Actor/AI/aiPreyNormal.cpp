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

void PreyNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
#if BOTW_GUEST_LAYOUT
    const u32 c_d58 = static_cast<u32>(botw::global_at<be<u32>, 0x10138d58u>());
    const u32 c_e04 = static_cast<u32>(botw::global_at<be<u32>, 0x10138e04u>());
    const u32 c_d78 = static_cast<u32>(botw::global_at<be<u32>, 0x10138d78u>());
    const u32 c_d9c = static_cast<u32>(botw::global_at<be<u32>, 0x10138d9cu>());
    const u32 c_e08 = static_cast<u32>(botw::global_at<be<u32>, 0x10138e08u>());
    const u32 c_dc8 = static_cast<u32>(botw::global_at<be<u32>, 0x10138dc8u>());
    const u32 c_d74 = static_cast<u32>(botw::global_at<be<u32>, 0x10138d74u>());

    const auto* target_lost_ptr = rawPtr(mTargetLostTime_s);
    fieldAt<be<u32>>(this, 0x78u) = c_d58;
    fieldAt<be<u32>>(this, 0x80u) = 0u;
    fieldAt<be<u32>>(this, 0x94u) = 0u;
    fieldAt<be<u32>>(this, 0x8cu) = 0u;
    const auto* auto_reduce_ptr = rawPtr(mAutoReduceCautionLevelVal_s);
    fieldAt<be<u32>>(this, 0x98u) = 0u;
    fieldAt<be<u32>>(this, 0x7cu) = c_d58;
    fieldAt<be<u32>>(this, 0x74u) = c_d58;
    fieldAt<be<u32>>(this, 0x90u) = 0u;
    fieldAt<be<u32>>(this, 0x88u) = 0xffffffffu;
    fieldAt<be<u32>>(this, 0x84u) = 0xffffffffu;
    const u32 auto_reduce_bits = static_cast<u32>(fieldAt<be<u32>>(auto_reduce_ptr, 0u));
    const u32 neg_auto_reduce_bits = auto_reduce_bits ^ 0x80000000u;
    fieldAt<be<u32>>(this, 0x9cu) = c_d58;
    fieldAt<be<u32>>(this, 0xb4u) = c_e04;
    fieldAt<be<u32>>(this, 0xa4u) = neg_auto_reduce_bits;
    fieldAt<be<u32>>(this, 0xb8u) = c_e04;
    fieldAt<be<u32>>(this, 0xa0u) = c_d58;
    fieldAt<be<u32>>(this, 0xbcu) = c_d78;
    const u32 target_lost = static_cast<u32>(fieldAt<be<u32>>(target_lost_ptr, 0u));
    fieldAt<be<u32>>(this, 0xc8u) = c_d78;
    fieldAt<be<u32>>(this, 0xc0u) = target_lost;
    void* actor = rawPtr(mActor);
    fieldAt<be<u32>>(this, 0xe4u) = c_d9c;
    fieldAt<be<u32>>(this, 0xd0u) = c_d9c;
    fieldAt<be<u32>>(this, 0xccu) = c_d9c;
    fieldAt<be<u32>>(this, 0xe0u) = c_d78;
    fieldAt<be<u32>>(this, 0xe8u) = c_d9c;
    fieldAt<be<u32>>(this, 0xd4u) = c_d58;
    fieldAt<be<u32>>(this, 0xc4u) = target_lost;
    fieldAt<be<u32>>(this, 0xdcu) = c_d78;
    fieldAt<be<u32>>(this, 0xecu) = c_d58;
    fieldAt<be<u32>>(this, 0xd8u) = c_d78;

    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(this) + 0x19cu);

    void* comp6c = rawPtr(fieldAt<gptr<void>>(this, 0x6cu));
    fieldAt<be<u32>>(this, 0x1bcu) = c_d58;
    fieldAt<be<u32>>(this, 0x1b0u) = c_d58;
    fieldAt<be<u32>>(this, 0x24cu) = c_e08;
    fieldAt<be<u32>>(this, 0x258u) = c_dc8;
    fieldAt<be<u32>>(this, 0x1a8u) = c_d78;
    fieldAt<be<u32>>(this, 0x248u) = c_e08;
    fieldAt<be<u32>>(this, 0x1b4u) = c_d78;
    fieldAt<be<u32>>(this, 0x1b8u) = c_d78;
    fieldAt<be<u32>>(this, 0x25cu) = c_d78;
    fieldAt<be<u32>>(this, 0x1acu) = c_d78;
    fieldAt<be<u32>>(this, 0x250u) = c_d78;
    fieldAt<be<u32>>(this, 0x254u) = c_dc8;

    void* actor_ctx = nullptr;
    if (!comp6c || !(actor_ctx = botw::abi::call<void*>(0x037966a8u, actor))) {
        setFailed();
        return;
    }

    fieldAt<be<u32>>(this, 0xf0u) = static_cast<u32>(fieldAt<be<u32>>(actor_ctx, 0x7cu));
    fieldAt<be<u32>>(this, 0xf4u) = static_cast<u32>(fieldAt<be<u32>>(actor_ctx, 0x8cu));
    const u32 ctx_9c = static_cast<u32>(fieldAt<be<u32>>(actor_ctx, 0x9cu));
    const auto* emit_ptr = rawPtr(mIsEmitForceEscapeSignal_s);
    fieldAt<be<u32>>(this, 0xf8u) = ctx_9c;
    const u32 actor_38c = static_cast<u32>(fieldAt<be<u32>>(actor, 0x38cu));
    const auto* recv_ptr = rawPtr(mIsReceivedForceEscapeSignal_s);
    fieldAt<be<u32>>(this, 0x70u) = actor_38c;
    const u8 emit_val = fieldAt<u8>(emit_ptr, 0u);
    const auto* pos_atk_ptr = rawPtr(mIsPositiveAttacker_s);
    fieldAt<u8>(this, 0x109u) = emit_val;
    const u8 recv_val = fieldAt<u8>(recv_ptr, 0u);
    fieldAt<u8>(this, 0x10au) = recv_val;
    const u8 pos_atk_val = fieldAt<u8>(pos_atk_ptr, 0u);
    fieldAt<u8>(this, 0x116u) = 0u;
    void* actor_cur = rawPtr(mActor);
    fieldAt<u8>(this, 0x1c0u) = pos_atk_val;
    fieldAt<u8>(this, 0x10bu) = 0u;

    void* sub130 = virtualCall<void*>(actor_cur, 0xe8u, 130u);
    if (sub130 != nullptr && static_cast<s32>(fieldAt<be<s32>>(sub130, 0x104u)) == 2) {
        if (void* sub3a0 = rawPtr(fieldAt<gptr<void>>(actor, 0x3a0u)); sub3a0 != nullptr) {
            botw::GuestLocal<be<u32>> msg_val(0x28u);
            botw::abi::call<void>(0x034c0d48u, sub3a0, msg_val.ptr());
        }
        fieldAt<u8>(this, 0x10au) = 0u;
        fieldAt<u8>(this, 0x10bu) = 1u;
    }

    if (fieldAt<u8>(this, 0x108u) != 0u) {
        botw::abi::call<void>(0x027f0ef8u, this);
        return;
    }

    const u32 flags_a0c =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(this, 0x6cu)), 0xa0cu));
    if ((flags_a0c & 0x10u) != 0u) {
        const u32 target = botw::abi::call<u32>(0x02b62ba8u);
        if (fieldAt<u8>(this, 0x10bu) != 0u && botw::abi::call<u32>(0x0378da88u, target) != 0u) {
            botw::abi::call<void>(0x027f0f84u, this, target, 2u, 4u, nullptr);
            fieldAt<be<u32>>(this, 0xd8u) = c_d74;
            fieldAt<be<u32>>(this, 0xdcu) = c_d74;
            fieldAt<be<u32>>(this, 0xe0u) = c_d78;
            const auto* pos = ptrFromGuest<be<u32>>(botw::abi::call<u32>(0x02b62a40u));
            fieldAt<be<u32>>(this, 0x74u) = static_cast<u32>(pos[0]);
            fieldAt<be<u32>>(this, 0x78u) = static_cast<u32>(pos[1]);
            fieldAt<be<u32>>(this, 0x7cu) = static_cast<u32>(pos[2]);
            if (botw::abi::call<u32>(0x030e9a80u, this, 0u) == 0u) {
                botw::abi::call<u32>(0x027f1e6cu, this);
                return;
            }
        } else {
            botw::abi::call<void>(0x027f0f84u, this, target, 2u, 4u, nullptr);
            fieldAt<be<u32>>(this, 0xdcu) = c_d74;
            fieldAt<be<u32>>(this, 0xe0u) = c_d78;
            fieldAt<be<u32>>(this, 0xd8u) = c_d74;
            const auto* pos = ptrFromGuest<be<u32>>(botw::abi::call<u32>(0x02b62a40u));
            fieldAt<be<u32>>(this, 0x74u) = static_cast<u32>(pos[0]);
            fieldAt<be<u32>>(this, 0x78u) = static_cast<u32>(pos[1]);
            fieldAt<be<u32>>(this, 0x7cu) = static_cast<u32>(pos[2]);
            botw::abi::call<u32>(0x027f1c9cu, this);
            return;
        }
    } else {
        if (botw::abi::call<u32>(0x030e9a80u, this, 0u) == 0u) {
            botw::abi::call<u32>(0x027f1624u, this);
            return;
        }
        const u32 comp_addr = static_cast<u32>(fieldAt<be<u32>>(this, 0x6cu));
        const u32 link_998 = comp_addr + 0x998u;
        const u32 dist_998 = botw::abi::call<u32>(0x027f0d18u, this, link_998);
        u32 cond = (botw::abi::call<u32>(0x0378da88u, link_998) ^ 1u) & 0xffu;
        if (fieldAt<u8>(rawPtr(mIsPositiveAttacker_s), 0u) != 0u) {
            const u32 comp_addr2 = static_cast<u32>(fieldAt<be<u32>>(this, 0x6cu));
            const u32 dist_844 = botw::abi::call<u32>(0x027f0d18u, this, comp_addr2 + 0x844u);
            u32 pos_flag = 1u;
            if (static_cast<s32>(dist_844) <= static_cast<s32>(dist_998)) {
                if (botw::abi::call<u32>(0x02b71eb0u, rawPtr(mActor), link_998) == 0u)
                    pos_flag = 0u;
            }
            cond = (cond | pos_flag) != 0u ? 1u : 0u;
        }
        if (cond != 0u && botw::abi::call<u32>(0x027f109cu, this) != 0u) {
            const u32 link_e4c = botw::abi::call<u32>(0x027f0e4cu, this);
            const u32 dist_e4c = botw::abi::call<u32>(0x027f0d18u, this, link_e4c);
            botw::abi::call<void>(0x027f0f84u, this, link_e4c, 2u, dist_e4c, nullptr);
            void* comp_after = rawPtr(fieldAt<gptr<void>>(this, 0x6cu));
            fieldAt<be<u32>>(this, 0x74u) = static_cast<u32>(fieldAt<be<u32>>(comp_after, 0x850u));
            fieldAt<be<u32>>(this, 0x78u) = static_cast<u32>(fieldAt<be<u32>>(comp_after, 0x854u));
            const u32 pos_z = static_cast<u32>(fieldAt<be<u32>>(comp_after, 0x858u));
            fieldAt<be<u32>>(this, 0xdcu) = c_d74;
            fieldAt<be<u32>>(this, 0x7cu) = pos_z;
            fieldAt<be<u32>>(this, 0xe0u) = c_d78;
            fieldAt<be<u32>>(this, 0xd8u) = c_d74;
        } else {
            botw::abi::call<void>(0x027f0f84u, this, link_998, 2u, dist_998, nullptr);
            void* comp_after = rawPtr(fieldAt<gptr<void>>(this, 0x6cu));
            fieldAt<be<u32>>(this, 0x74u) = static_cast<u32>(fieldAt<be<u32>>(comp_after, 0x9b0u));
            fieldAt<be<u32>>(this, 0x78u) = static_cast<u32>(fieldAt<be<u32>>(comp_after, 0x9c0u));
            const u32 pos_z = static_cast<u32>(fieldAt<be<u32>>(comp_after, 0x9d0u));
            fieldAt<be<u32>>(this, 0xe0u) = c_d78;
            fieldAt<be<u32>>(this, 0x7cu) = pos_z;
            fieldAt<be<u32>>(this, 0xd8u) = c_d74;
            fieldAt<be<u32>>(this, 0xdcu) = c_d74;
        }
    }
    botw::abi::call<void>(0x027f1aecu, this);
#endif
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
BOTW_EXPORT(0x027f1fe0, &PreyNormal::enter_);
BOTW_EXPORT(0x027f5fa0, &PreyNormal::leave_);
BOTW_EXPORT(0x027f606c, &PreyNormal::loadParams_);
BOTW_EXPORT(0x027f9758, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027f9794, &aiPostLeave);
BOTW_EXPORT(0x0290777c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027f0bf0u>);
BOTW_EXPORT(0x029078b8, &PreyNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
