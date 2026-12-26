// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSandwormASPlay.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct SandwormActorView {
    BOTW_PAD(0x00, 0x1f8);
    u8 mMtx1f8[0x30]{};
    BOTW_PAD(0x228, 0x394 - 0x228);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0xf38 - 0x398);
    be<f32> mSandOffsetSpeed{};
    be<f32> mTargetSandOffset{};
    BOTW_PAD(0xf40, 0xf90 - 0xf40);
    be<u8> mSandOffsetActive{};
    BOTW_PAD(0xf91, 0x03);
};
BOTW_CHECK_OFFSET(SandwormActorView, mMtx1f8, 0x1f8);
BOTW_CHECK_OFFSET(SandwormActorView, mSub394, 0x394);
BOTW_CHECK_OFFSET(SandwormActorView, mSandOffsetSpeed, 0xf38);
BOTW_CHECK_OFFSET(SandwormActorView, mTargetSandOffset, 0xf3c);
BOTW_CHECK_OFFSET(SandwormActorView, mSandOffsetActive, 0xf90);

void applySandOffset(SandwormActorView* actor, const gptr<const be<f32>>& target_param,
                     const gptr<const be<f32>>& speed_param) {
    if (detail::readGlobal<u32>(0x10488d50u) == 0u) {
        detail::writeGlobal<u32>(0x10488d50u, 1u);
        detail::writeGlobal<u32>(0x1048a3b0u, 0x10097460u);
    }
    if (actor != nullptr &&
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x1048a3b0u)) != 0u) {
        actor->mSandOffsetActive = 1;
        actor->mTargetSandOffset = static_cast<f32>(*detail::ptrOf(target_param));
        actor->mSandOffsetSpeed = static_cast<f32>(*detail::ptrOf(speed_param));
    }
}

} // namespace

bool SandwormASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a3b4u, 0x1048a3b8u, 0x10097410u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10097400u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100973f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100973e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100973d0u>>(type);
}

bool SandwormASPlay::init_(sead::Heap* heap) { return true; }

void SandwormASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x023fe95cu, this, params);
    const f32 zero_f = detail::readGlobal<f32>(0x10097474u);
    auto* actor = reinterpret_cast<SandwormActorView*>(detail::ptrOf(mActor));
    const s32 delay = static_cast<s32>(*detail::ptrOf(mChangeOffsetDelay_s));
    if (delay > 0) {
        const f32 delay_f = static_cast<f32>(delay);
        mDelayTimer = delay_f;
        mDelayTotal = delay_f;
        mDelayElapsed = zero_f;
    } else {
        applySandOffset(actor, mTargetSandOffset_s, mSandOffsetSpeed_s);
    }

    if (detail::readBool(*detail::ptrOf(mIsChangeable_s)))
        mFlags.set(Flag_Changeable);
    else
        mFlags.reset(Flag_Changeable);

    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    if (static_cast<u8>(detail::ptrOf(mTransBoneName_s.mStringTop)[0]) != nul) {
        if (void* sub394 = detail::ptrOf(actor->mSub394); sub394 != nullptr)
            botw::abi::call<void>(0x0370e85cu, sub394, &mTransBoneName_s);
    }

    if (static_cast<u8>(detail::ptrOf(mASName_s.mStringTop)[0]) != nul) {
        detail::vcallAt<void>(&mASName_s, 0x04, 0x1c);
        botw::abi::call<void>(0x037946f0u, this, detail::ptrOf(mASName_s.mStringTop), 1u, 0u, 0u,
                              zero_f);
    }
}

void SandwormASPlay::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this); // base::loadParams_
    getStaticParam(&mChangeOffsetDelay_s, "ChangeOffsetDelay");
    getStaticParam(&mTargetSandOffset_s, "TargetSandOffset");
    getStaticParam(&mSandOffsetSpeed_s, "SandOffsetSpeed");
    getStaticParam(&mWaitASFinish_s, "WaitASFinish");
    getStaticParam(&mWaitSandOffset_s, "WaitSandOffset");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mIsUseAtEvent_s, "IsUseAtEvent");
    getStaticParam(&mIsUseTossAt_s, "IsUseTossAt");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mTransBoneName_s, "TransBoneName");
}

void SandwormASPlay::leave_() {
    constexpr actor::RuntimeType kSandwormType{0x10488d50u, 0x1048a3b0u, 0x10097460u};
    constexpr u32 kResetAttackBody = 0x02b54174u;
    constexpr u32 kResetAttackBone = 0x02b542b8u;
    constexpr u32 kResetAttackEvent = 0x02b54b50u;
    constexpr u32 kResetTransBone = 0x0370ea10u;
    constexpr u32 kStopBaseLeave = 0x023fec98u;
    constexpr s32 kSandOffsetSpeed = 0xf38;
    constexpr s32 kTargetSandOffset = 0xf3c;
    constexpr s32 kIsSandOffsetChanged = 0xf90;
    auto* actor = actor::actorView(mActor);
    if (detail::readBool(*mIsUseAtEvent_s)) {
        botw::abi::call<void>(kResetAttackBody, actor);
        botw::abi::call<void>(kResetAttackBone, actor);
        botw::abi::call<void>(kResetAttackEvent, actor);
    }
    if (*mChangeOffsetDelay_s > 0 && mDelayTimer > std::numeric_limits<f32>::epsilon()) {
        if (auto* sandworm = actor::dynamicCast<void, kSandwormType>(actor)) {
            const f32 target_offset = *mTargetSandOffset_s;
            detail::writeField<u8>(sandworm, kIsSandOffsetChanged, 1);
            detail::writeField<f32>(sandworm, kTargetSandOffset, target_offset);
            detail::writeField<f32>(sandworm, kSandOffsetSpeed, *mSandOffsetSpeed_s);
        }
    }
    if (*mTransBoneName_s.cstr() != '\0') {
        if (auto* as_list = detail::ptrOf(actor->mASList))
            botw::abi::call<void>(kResetTransBone, as_list);
    }
    botw::abi::call<void>(kStopBaseLeave, this);
}

BOTW_EXPORT(0x02392b84, &SandwormASPlay::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02392034, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02392088, &SandwormASPlay::init_);
BOTW_EXPORT(0x02392090, &SandwormASPlay::enter_);
BOTW_EXPORT(0x02392740, &SandwormASPlay::loadParams_);
BOTW_EXPORT(0x02392618, &SandwormASPlay::leave_);

} // namespace uking::action
