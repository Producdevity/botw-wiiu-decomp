// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniReaction.h"

#include <array>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

bool isCurrentChildDone(const ksys::act::ai::Ai* self) {
    const auto* child = self->vcallGetCurrentChild();
    return detail::vcallAt<u32>(child, 0x0c, 0x2c) != 0u ||
           detail::vcallAt<u32>(child, 0x0c, 0x24) != 0u;
}

template <u32 SetterAddr, u32 RecurseAddr>
void setChildDynamicParam(const ksys::act::ai::ActionBase* target, void* value,
                          const char* key_str) {
    botw::GuestLocal<sead::SafeString> key(key_str);
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = SetterAddr;
    target->setDynamicParamImpl<RecurseAddr>(value, key.ptr(), setter.ptr());
}

void* ensureActorType(void* actor) {
    auto& guard = botw::global_at<be<u32>, 0x10485cd8u>();
    auto& rtti = botw::global_at<be<u32>, 0x10485cdcu>();
    if (static_cast<u32>(guard) == 0u) {
        guard = 1u;
        rtti = 0x1010aae4u;
    }
    return detail::vcallAt<u32>(actor, 0xe8, 0x0c, &rtti) != 0u ? actor : nullptr;
}

void updateTargetPosForChild(GuardianMiniReaction* self, u8* actor_slot, s32 weapon_idx) {
    void* as_list = rawPtr(fieldAt<gptr<void>>(rawPtr(self->mActor), 0x394u));
    if (!as_list)
        return;

    botw::GuestLocal<std::array<be<u32>, 2>> tag;
    (*tag)[0] = detail::readGlobal<u32>(0x1010aa9cu);
    (*tag)[1] = detail::readGlobal<u32>(0x1010aaa0u);
    if (botw::abi::call<u32>(0x0370f324u, as_list, 0x47u, 0u, 0u, 0u, tag.ptr(), 1u) == 0u)
        return;

    botw::abi::call<void>(0x0269b54cu, rawPtr(self->mActor), 0u, weapon_idx);
    if (botw::abi::call<u32>(0x0378da88u, actor_slot) == 0u)
        return;

    botw::GuestLocal<LocalStorage<0xcu>> actor_ref;
    actor_ref->raw[0] = 0u;
    fieldAt<be<u32>>(actor_ref.ptr(), 0x4u) = 0u;
    actor_ref->raw[8] = 0u;

    const s32 handle_idx = static_cast<s32>(fieldAt<be<s32>>(actor_slot, 0x4u));
    if (handle_idx == -1) {
        botw::abi::call<void>(0x031f9dc0u, actor_ref.ptr(), nullptr);
    } else {
        const u32 mgr_id = static_cast<u32>(fieldAt<be<u32>>(actor_slot, 0x0u));
        const u8 gen = fieldAt<u8>(actor_slot, 0x8u);
        const u32 lock = botw::abi::call<u32>(0x0378d87cu, mgr_id);
        void* target = botw::abi::call<void*>(0x0378d8dcu, mgr_id, static_cast<u32>(handle_idx),
                                              static_cast<u32>(gen));
        if (target)
            botw::abi::call<void>(0x031f9dc0u, actor_ref.ptr(), ensureActorType(target));
        if (lock != 0u)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    const void* mtx = botw::abi::call<const void*>(0x030e3a9cu, actor_ref.ptr());
    botw::GuestLocal<std::array<be<u32>, 3>> pos;
    (*pos)[0] = fieldAt<be<u32>>(mtx, 0x00u);
    (*pos)[1] = fieldAt<be<u32>>(mtx, 0x10u);
    (*pos)[2] = fieldAt<be<u32>>(mtx, 0x20u);

    const auto* child = self->vcallGetCurrentChild();
    setChildDynamicParam<0x026928d4u, 0x02692a94u>(child, pos.ptr(), rodataStr<0x1010ab6cu>(""));
    botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
}

} // namespace

GuardianMiniReaction* GuardianMiniReaction::construct(GuardianMiniReaction* self,
                                                      const InitArg* arg) {
    if (!self) {
        self = botw::abi::call<GuardianMiniReaction*>(kOperatorNew, 0x98u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025a0360u, self, arg);
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x1010b000u);
    auto initStr = [self](u32 off) {
        fieldAt<be<u32>>(self, off) = 0x10263a00u;
        fieldAt<be<u32>>(self, off + 4u) = 0x10263910u;
    };
    initStr(0x3cu);
    initStr(0x44u);
    initStr(0x4cu);
    initStr(0x54u);
    self->mASSlotRight_s = nullptr;
    self->mASSlotLeft_s = nullptr;
    self->mASSlotBack_s = nullptr;
    initStr(0x68u);
    initStr(0x70u);
    self->mJustGuardNumForBreak_s = nullptr;
    self->mIsChangeWeapon_s = nullptr;
    self->mGuardianMiniChanceTimeState_a = nullptr;
    fieldAt<be<u32>>(self, 0x88u) = 0u;
    botw::abi::call<void>(0x0378dca0u, self->mSub8C);
#else
    (void)arg;
#endif
    return self;
}

void GuardianMiniReaction::calc_() {
    if (isCurrentChildDone(this) && (aiIsCurrentChildRaw(this, rodataStr<0x1010ab94u>("")) ||
                                     aiIsCurrentChildRaw(this, rodataStr<0x1010ab74u>("")))) {
        setRootAiFlag(4u);
        setFinished();
        return;
    }

    if (isCurrentChildDone(this) && (aiIsCurrentChildRaw(this, rodataStr<0x1010ab84u>("")) ||
                                     aiIsCurrentChildRaw(this, rodataStr<0x1010aba0u>("")) ||
                                     aiIsCurrentChildRaw(this, rodataStr<0x1010abe8u>("")) ||
                                     aiIsCurrentChildRaw(this, rodataStr<0x1010ac04u>("")) ||
                                     aiIsCurrentChildRaw(this, rodataStr<0x1010ac14u>("")) ||
                                     aiIsCurrentChildRaw(this, rodataStr<0x1010abb8u>("")))) {
        setFinished();
        return;
    }

    if (isCurrentChildDone(this) && aiIsCurrentChildRaw(this, rodataStr<0x1010ac28u>(""))) {
        setFinished();
        return;
    }

    if (isCurrentChildDone(this) && aiIsCurrentChildRaw(this, rodataStr<0x1010ac38u>(""))) {
        setRootAiFlag(0u);
        setFinished();
        return;
    }

    if (isCurrentChildDone(this) && aiIsCurrentChildRaw(this, rodataStr<0x1010abd0u>(""))) {
        setRootAiFlag(1u);
    } else if (isCurrentChildDone(this) && aiIsCurrentChildRaw(this, rodataStr<0x1010ac48u>("")) &&
               static_cast<s32>(*rawPtr(mGuardianMiniChanceTimeState_a)) == 2) {
        botw::abi::call<void>(0x0268fb70u, this);
        *rawPtr(mGuardianMiniChanceTimeState_a) = -1;
        return;
    } else if (detail::readBool(*rawPtr(mIsChangeWeapon_s)) &&
               botw::abi::call<u32>(0x0294df04u, rawPtr(mActor)) == 0u &&
               isCurrentChildDone(this) && aiIsCurrentChildRaw(this, rodataStr<0x1010ac48u>(""))) {
        botw::abi::call<void>(0x0268fc60u, this);
        return;
    }

    const s32 weapon_idx = static_cast<s32>(fieldAt<be<s32>>(this, 0x88u));
    if (weapon_idx >= 0 && (aiIsCurrentChildRaw(this, rodataStr<0x1010ab84u>("")) ||
                            aiIsCurrentChildRaw(this, rodataStr<0x1010aba0u>("")) ||
                            aiIsCurrentChildRaw(this, rodataStr<0x1010abe8u>("")))) {
        updateTargetPosForChild(this, mSub8C, weapon_idx);
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x1010ac28u>(""))) {
        const auto* child = vcallGetCurrentChild();
        void* target_pos = botw::abi::call<void*>(0x0294e940u, rawPtr(mActor));
        setChildDynamicParam<0x026928d4u, 0x02692a94u>(child, target_pos,
                                                       rodataStr<0x1010abdcu>(""));
    }

    botw::abi::call<void>(0x025a0444u, this);
}

void GuardianMiniReaction::leave_() {
    struct MiniActorView {
        BOTW_PAD(0x0, 0x394);
        gptr<void> mAsList{};
    };
    BOTW_CHECK_OFFSET(MiniActorView, mAsList, 0x394);

    struct MiniSafeStringView {
        gptr<const char> mTop{};
        be<u32> mVtable{};
    };
    BOTW_CHECK_SIZE(MiniSafeStringView, 0x8);

    botw::abi::call<void>(0x025a1dd8u, this);
    botw::abi::call<void>(0x0268fb0cu, this, 0u);

    auto* actor = reinterpret_cast<MiniActorView*>(rawPtr(mActor));
    bool matched = false;
    if (rawPtr(actor->mAsList) != nullptr) {
        botw::GuestLocal<MiniSafeStringView> target;
        target->mTop = rodataStr<0x1010ac58u>("");
        target->mVtable = 0x10263910u;

        auto* cur =
            botw::abi::call<MiniSafeStringView*>(0x0370e458u, rawPtr(actor->mAsList), 0u, 0u);
        virtualCall<void>(cur, 0x4u, 2u);
        virtualCall<void>(cur, 0x4u, 2u);
        virtualCall<void>(target.ptr(), 0x4u, 2u);

        const char* s1 = rawPtr(cur->mTop);
        const char* s2 = rawPtr(target->mTop);
        if (s1 == s2) {
            matched = true;
        } else {
            const char nul = *rodataStr<0x10263a00u>("");
            for (u32 n = 0; n <= 0x80000u; ++n) {
                const char c1 = s1[n];
                const char c2 = s2[n];
                if (c1 != c2)
                    break;
                if (c1 == nul) {
                    matched = true;
                    break;
                }
            }
        }
    }

    if (matched) {
        botw::GuestLocal<MiniSafeStringView> as_name;
        as_name->mTop = rodataStr<0x1010ac6cu>("");
        as_name->mVtable = 0x10263910u;
        auto* as_list = rawPtr(reinterpret_cast<MiniActorView*>(rawPtr(mActor))->mAsList);
        botw::abi::call<void>(0x0370dcfcu, as_list, as_name.ptr(), 0u, 0u, 1u, 1u);
    }

    botw::abi::call<void>(0x0378da14u, mSub8C);
}

void GuardianMiniReaction::loadParams_() {
    botw::abi::call<void>(0x025a1c34u, this); // uking::ai::EnemyDefaultReaction::loadParams_
    getStaticParam(&mRootNodeName_s, "RootNodeName");
    getStaticParam(&mArm1NodeName_s, "Arm1NodeName");
    getStaticParam(&mArm2NodeName_s, "Arm2NodeName");
    getStaticParam(&mArm3NodeName_s, "Arm3NodeName");
    getStaticParam(&mASSlotRight_s, "ASSlotRight");
    getStaticParam(&mASSlotLeft_s, "ASSlotLeft");
    getStaticParam(&mASSlotBack_s, "ASSlotBack");
    getStaticParam(&mPreAttackASRight_s, "PreAttackASRight");
    getStaticParam(&mPreAttackASLeft_s, "PreAttackASLeft");
    getStaticParam(&mJustGuardNumForBreak_s, "JustGuardNumForBreak");
    getStaticParam(&mIsChangeWeapon_s, "IsChangeWeapon");
    getAITreeVariable(&mGuardianMiniChanceTimeState_a, "GuardianMiniChanceTimeState");
}

bool GuardianMiniReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c4d0u, 0x1048c4d4u, 0x1010aad4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1d4u, 0x1048b1d8u, 0x1010aac4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010aab4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010aaa4u>>(type);
}

BOTW_EXPORT(0x0268f89c, &GuardianMiniReaction::construct);
BOTW_EXPORT(0x0268fca4, &GuardianMiniReaction::calc_);
BOTW_EXPORT(0x02690b80, &GuardianMiniReaction::leave_);
BOTW_EXPORT(0x02690cd4, &GuardianMiniReaction::loadParams_);

BOTW_EXPORT(0x02692be0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02692c28, &GuardianMiniReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
