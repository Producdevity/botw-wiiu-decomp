// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniBattle.h"

#include <bit>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking {

void initAIWaitStateAndEmit_0267e450(u8* self);

} // namespace uking

namespace uking::ai {

namespace detail = uking::action::detail;

f32 helper_ai_0267f9c8(void* self, u32 slot_idx);
void helper_ai_02680294(void* self, u32 hit_a, u32 slot_idx, u32 hit_c, u32 mode);
void helperStack_GuardianMiniBattle_02680664(void* self, u32 slot_idx);
void helper_GuardianMiniBattle_0267e3d4(void* self);
void helper_ai_02596b9c(void* self);
void helper_ai_0267e668(void* self);

namespace {

inline bool isCurrentChildRawAddr(const ksys::act::ai::Ai* self, u32 name_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(name_addr));
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr()) != 0u;
}

inline bool isChildFinishedOrFailed(const ksys::act::ai::ActionBase* child) {
    return detail::vcallAt<u32>(child, 0x0c, 0x2c) != 0u ||
           detail::vcallAt<u32>(child, 0x0c, 0x24) != 0u;
}

inline bool isChildChangeable(const ksys::act::ai::ActionBase* child) {
    return detail::vcallAt<u32>(child, 0x0c, 0x34) != 0u;
}

inline bool checkGuardianActorType(void* actor) {
    if (detail::readGlobal<u32>(0x104867bcu) == 0u) {
        detail::writeGlobal<u32>(0x104867bcu, 1u);
        detail::writeGlobal<u32>(0x104867b8u, 0x101082d8u);
    }
    return actor != nullptr &&
           detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104867b8u)) != 0u &&
           actor != nullptr;
}

struct BattleActorFlagsView {
    BOTW_PAD(0x00, 0x364);
    be<u32> flags{};
};
BOTW_CHECK_OFFSET(BattleActorFlagsView, flags, 0x364);

} // namespace

GuardianMiniBattle* GuardianMiniBattle::construct(GuardianMiniBattle* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<GuardianMiniBattle*>(kOperatorNew, 0x108u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02596418u, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x101086b0u);

    for (u32 off = 0x4cu; off <= 0x64u; off += 8u) {
        fieldAt<be<u32>>(self, off) = 0x10263a00u;
        fieldAt<be<u32>>(self, off + 4u) = 0x10263910u;
    }
    for (u32 off = 0x6cu; off <= 0xa0u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    fieldAt<u8>(self, 0xa4u) = 0u;
    fieldAt<u8>(self, 0xa5u) = 0u;
    fieldAt<be<u32>>(self, 0xa8u) = 0u;

    fieldAt<be<u32>>(self, 0xccu) = 0x10108278u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xacu);
    fieldAt<be<u32>>(self, 0xb8u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xbcu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xc0u) = 0u;
    fieldAt<be<u32>>(self, 0xc4u) = 0u;
    fieldAt<u8>(self, 0xc8u) = 0u;
    fieldAt<be<u32>>(self, 0xccu) = 0x101ad358u;
    fieldAt<be<u32>>(self, 0xd0u) = 0u;
    fieldAt<be<u32>>(self, 0xd4u) = 0u;

    const u32 timer_init = static_cast<u32>(botw::global_at<be<u32>, 0x10108308u>());
    const u32 timer_neg = static_cast<u32>(botw::global_at<be<u32>, 0x1010830cu>());
    for (u32 off = 0xd8u; off <= 0xfcu; off += 12u) {
        fieldAt<be<u32>>(self, off) = timer_init;
        fieldAt<be<u32>>(self, off + 4u) = timer_init;
        fieldAt<be<u32>>(self, off + 8u) = timer_neg;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

void GuardianMiniBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* actor = reinterpret_cast<BattleActorFlagsView*>(rawPtr(mActor));
    actor->flags = static_cast<u32>(actor->flags) | 0x02000000u;
    actor->flags = static_cast<u32>(actor->flags) & ~0x01000000u;

    mFlagA4 = 0;
    mFlagA5 = 0;

    const f32 rollingTime = static_cast<f32>(static_cast<s32>(*rawPtr(mRollingInterval_s)));
    mRollingTimerA = rollingTime;
    mRollingTimerB = rollingTime;
    mRollingTimerC = -1.0f;
    mSubTimerA = 5.0f;
    mSubTimerB = 5.0f;
    mSubTimerC = -1.0f;

    mFlag48 = botw::abi::call<u8>(0x030e9a80u, this, 1);
    if (botw::abi::call<u32>(0x030e9a80u, this, 0) != 0 && vcallSelf<u32, 0x16cu>(this) != 0) {
        botw::abi::call<void>(0x0267e450u, this);
        return;
    }

    const bool hasAny = botw::abi::call<u32>(0x030e9a80u, this, 0) != 0 ||
                        botw::abi::call<u32>(0x030e9a80u, this, 1) != 0;
    if (!hasAny)
        botw::abi::call<void>(0x02596b9cu, this);

    const bool hasAny2 = hasAny || botw::abi::call<u32>(0x030e9a80u, this, 4) != 0;
    if (!hasAny2 && botw::abi::call<u32>(0x0267e568u, this) != 0) {
        botw::abi::call<void>(0x0267e668u, this);
    } else {
        vcallSelf<void, 0x12cu>(this);
        if (hasAny2)
            return;
    }

    const f32 counterTime = static_cast<f32>(static_cast<s32>(*rawPtr(mCounterStartTime_s)));
    mCounterTimerA = counterTime;
    mCounterTimerB = counterTime;
    mCounterTimerC = -1.0f;
}

void GuardianMiniBattle::calc_() {
    if (botw::abi::call<u32>(0x0267e9f8u, this) != 0u) {
        setFailed();
        return;
    }

    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x101084c8u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 1u) {
            botw::abi::call<void>(0x037924b4u, &mCounterTimerA);
        }
    }

    ActionBase* child = vcallGetCurrentChild();
    if (!isChildFinishedOrFailed(child)) {
        botw::abi::call<void>(0x0267ebb4u, this);
    }

    child = vcallGetCurrentChild();
    if (isChildFinishedOrFailed(child) && isCurrentChildRawAddr(this, 0x10108514u)) {
        vcallSelf<void, 0x12cu>(this);
    } else {
        auto finish_attack_branch = [&]() {
            if (vcallSelf<u32, 0x16cu>(this) != 0u) {
                initAIWaitStateAndEmit_0267e450(reinterpret_cast<u8*>(this));
                return;
            }
            helper_GuardianMiniBattle_0267e3d4(this);
            ActionBase* cur = vcallGetCurrentChild();
            if (detail::vcallAt<u32>(cur, 0x0c, 0x24) != 0u) {
                setFailed();
                return;
            }
            helper_ai_02596b9c(this);
            if (botw::abi::call<u32>(0x0267e568u, this) == 0u) {
                vcallSelf<void, 0x12cu>(this);
                botw::abi::call<void>(0x0267ebb4u, this);
                return;
            }
            helper_ai_0267e668(this);
        };

        child = vcallGetCurrentChild();
        if (isChildFinishedOrFailed(child) &&
            (isCurrentChildRawAddr(this, 0x10108524u) ||
             isCurrentChildRawAddr(this, 0x101084d0u)) &&
            botw::abi::call<u32>(0x0267f750u, this) != 0u) {
            if (vcallSelf<u32, 0x16cu>(this) != 0u) {
                initAIWaitStateAndEmit_0267e450(reinterpret_cast<u8*>(this));
                return;
            }
            botw::GuestLocal<be<u32>> slot_a{};
            botw::GuestLocal<be<u32>> slot_b{};
            botw::GuestLocal<be<u32>> slot_c{};
            *slot_c = 0xffffffffu;
            botw::abi::call<void>(0x02b32b50u, detail::ptrOf(mActor), slot_a.ptr(), slot_b.ptr(),
                                  slot_c.ptr());
            const u32 target_slot = static_cast<u32>(*slot_b);
            if (detail::readField<u8>(detail::ptrOf(mIsIgnoreArmCondition_s), 0) == 0u &&
                botw::abi::call<u32>(0x0267f888u, this, target_slot) != 0u &&
                helper_ai_0267f9c8(this, target_slot) != detail::readGlobal<f32>(0x10108308u)) {
                mFlagA5 = 0u;
                helper_ai_02680294(this, static_cast<u32>(*slot_a), target_slot,
                                   static_cast<u32>(*slot_c), 1u);
                if (mFlagA5 == 0u) {
                    botw::abi::call<void>(0x02680720u, this, target_slot);
                    return;
                }
                helperStack_GuardianMiniBattle_02680664(this, target_slot);
                return;
            }
            helper_GuardianMiniBattle_0267e3d4(this);
            ActionBase* cur = vcallGetCurrentChild();
            if (detail::vcallAt<u32>(cur, 0x0c, 0x24) != 0u) {
                setFailed();
                return;
            }
            helper_ai_02596b9c(this);
            if (botw::abi::call<u32>(0x0267e568u, this) == 0u) {
                vcallSelf<void, 0x12cu>(this);
                botw::abi::call<void>(0x0267ebb4u, this);
                return;
            }
            helper_ai_0267e668(this);
            return;
        }

        child = vcallGetCurrentChild();
        if (isChildFinishedOrFailed(child) &&
            (isCurrentChildRawAddr(this, 0x10108534u) ||
             isCurrentChildRawAddr(this, 0x101084ecu)) &&
            botw::abi::call<u32>(0x0267f750u, this) != 0u) {
            finish_attack_branch();
            return;
        }

        child = vcallGetCurrentChild();
        if (isChildFinishedOrFailed(child) && (isCurrentChildRawAddr(this, 0x10108544u) ||
                                               isCurrentChildRawAddr(this, 0x101084c8u))) {
            const u32 interval_raw = detail::readField<u32>(detail::ptrOf(mRollingInterval_s), 0);
            const u64 interval_bits =
                (0x43300000ull << 32) | static_cast<u64>(interval_raw ^ 0x80000000u);
            const f32 rolling_time = static_cast<f32>(std::bit_cast<f64>(interval_bits) -
                                                      detail::readGlobal<f64>(0x10108310u));
            const u32 timer_neg = detail::readGlobal<u32>(0x1010830cu);
            mRollingTimerA = rolling_time;
            mRollingTimerB = rolling_time;
            detail::writeField<u32>(this, 0xe0, timer_neg);
            helper_ai_02596b9c(this);
            if (botw::abi::call<u32>(0x0267e568u, this) == 0u) {
                vcallSelf<void, 0x12cu>(this);
                return;
            }
            helper_ai_0267e668(this);
            return;
        }

        child = vcallGetCurrentChild();
        if (isChildChangeable(child) && isCurrentChildRawAddr(this, 0x10108554u)) {
            void* actor = detail::ptrOf(mActor);
            if (checkGuardianActorType(actor) &&
                (vcallSelf<u32, 0x13cu>(this) == 0u || vcallSelf<u32, 0x14cu>(this) == 0u) &&
                vcallSelf<u32, 0x16cu>(this) != 0u) {
                initAIWaitStateAndEmit_0267e450(reinterpret_cast<u8*>(this));
                return;
            }
            botw::abi::call<void>(0x02596facu, this);
        } else {
            child = vcallGetCurrentChild();
            if (isChildChangeable(child) && isCurrentChildRawAddr(this, 0x10108514u)) {
                botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0xe4));
                const f32 turn_timer = detail::readField<f32>(this, 0xe4);
                if (!(turn_timer > detail::readGlobal<f32>(0x10108340u))) {
                    vcallSelf<void, 0x12cu>(this);
                    return;
                }
                ActionBase* target_action = vcallGetCurrentChild();
                auto* target_pos =
                    botw::abi::call<sead::Vector3f*>(0x0294e940u, detail::ptrOf(mActor));
                botw::GuestLocal<sead::SafeString> param_key(
                    sead::SafeString::fromGuestAddr(0x10108508u));
                botw::GuestLocal<ksys::act::ai::GhsPmf> setter_pmf(
                    ksys::act::ai::GhsPmf{0, -1, 0x02681d74u});
                target_action->setDynamicParamImpl<0x02681f2cu>(target_pos, param_key.ptr(),
                                                                setter_pmf.ptr());
            }
        }
    }

    if (!(isCurrentChildRawAddr(this, 0x10108524u) || isCurrentChildRawAddr(this, 0x10108534u) ||
          isCurrentChildRawAddr(this, 0x101084d0u) || isCurrentChildRawAddr(this, 0x101084ecu))) {
        return;
    }

    if (botw::abi::call<u32>(0x0268d458u, detail::ptrOf(mActor)) != 0u) {
        return;
    }

    void* actor = detail::ptrOf(mActor);
    const f32 pos_x = detail::readField<f32>(actor, 0x204);
    const f32 pos_y = detail::readField<f32>(actor, 0x214);
    const f32 pos_z = detail::readField<f32>(actor, 0x224);
    const f32 front_x = detail::readField<f32>(actor, 0x200);
    const f32 front_y = detail::readField<f32>(actor, 0x210);
    const f32 front_z = detail::readField<f32>(actor, 0x220);
    const f32 offset_scale = detail::readGlobal<f32>(0x1010833cu);
    const f32 scaled_x = front_x * offset_scale;
    const f32 scaled_y = front_y * offset_scale;
    const f32 scaled_z = front_z * offset_scale;
    botw::GuestLocal<sead::Vector3f> dest_pos{};
    dest_pos->x = pos_x + scaled_x;
    dest_pos->y = pos_y + scaled_y;
    dest_pos->z = pos_z + scaled_z;
    botw::abi::call<void>(0x02950718u, actor, dest_pos.ptr());
}

void GuardianMiniBattle::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mRootNodeName_s, "RootNodeName");
    getStaticParam(&mArm1NodeName_s, "Arm1NodeName");
    getStaticParam(&mArm2NodeName_s, "Arm2NodeName");
    getStaticParam(&mArm3NodeName_s, "Arm3NodeName");
    getStaticParam(&mASSlotRight_s, "ASSlotRight");
    getStaticParam(&mASSlotLeft_s, "ASSlotLeft");
    getStaticParam(&mASSlotBack_s, "ASSlotBack");
    getStaticParam(&mRollingInterval_s, "RollingInterval");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mIsIgnoreArmCondition_s, "IsIgnoreArmCondition");
    getStaticParam(&mTurnMoveTime_s, "TurnMoveTime");
    getStaticParam(&mTurnMovePer_s, "TurnMovePer");
    getStaticParam(&mTurnMoveStartDist_s, "TurnMoveStartDist");
    getStaticParam(&mCounterStartDamageCount_s, "CounterStartDamageCount");
    getStaticParam(&mCounterStartTime_s, "CounterStartTime");
    getStaticParam(&mCheckOnNoNavMesh_s, "CheckOnNoNavMesh");
    getAITreeVariable(&mDamagedCount_a, "DamagedCount");
}

bool GuardianMiniBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c444u, 0x1048c448u, 0x10108298u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x10108258u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10108248u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10108238u>>(type);
}

BOTW_EXPORT(0x0267e05c, &GuardianMiniBattle::construct);
BOTW_EXPORT(0x0267e758, &GuardianMiniBattle::enter_);
BOTW_EXPORT(0x026807d4, &GuardianMiniBattle::calc_);
BOTW_EXPORT(0x026812d0, &GuardianMiniBattle::loadParams_);

BOTW_EXPORT(0x02682078, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02682100, &GuardianMiniBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
