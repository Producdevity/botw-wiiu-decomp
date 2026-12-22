// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniReaction.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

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
BOTW_EXPORT(0x02690b80, &GuardianMiniReaction::leave_);
BOTW_EXPORT(0x02690cd4, &GuardianMiniReaction::loadParams_);

BOTW_EXPORT(0x02692be0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02692c28, &GuardianMiniReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
