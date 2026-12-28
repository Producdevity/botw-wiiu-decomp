// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkClothOnOffASPlay.h"
#include <array>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct ClothWindSubView {
    BOTW_PAD(0x00, 0x3c);
    be<f32> mWindSpeed{};
};
BOTW_CHECK_OFFSET(ClothWindSubView, mWindSpeed, 0x3c);

struct ClothSub3a0View {
    BOTW_PAD(0x00, 0x10);
    be<u32> mFlags10{};
    BOTW_PAD(0x14, 0x68);
    gptr<ClothWindSubView> mWindSub{};
};
BOTW_CHECK_OFFSET(ClothSub3a0View, mFlags10, 0x10);
BOTW_CHECK_OFFSET(ClothSub3a0View, mWindSub, 0x7c);

struct ClothSub3b0View {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mFlags0c{};
    be<u32> mFlags10{};
};
BOTW_CHECK_OFFSET(ClothSub3b0View, mFlags0c, 0x0c);
BOTW_CHECK_OFFSET(ClothSub3b0View, mFlags10, 0x10);

struct ClothActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x08);
    gptr<ClothSub3a0View> mSub3a0{};
    BOTW_PAD(0x3a4, 0x0c);
    gptr<ClothSub3b0View> mSub3b0{};
};
BOTW_CHECK_OFFSET(ClothActorView, mSub394, 0x394);
BOTW_CHECK_OFFSET(ClothActorView, mSub3a0, 0x3a0);
BOTW_CHECK_OFFSET(ClothActorView, mSub3b0, 0x3b0);

} // namespace

void ForkClothOnOffASPlay::loadParams_() {
    getStaticParam(&mEndState_s, "EndState");
    getStaticParam(&mChangeableTiming_s, "ChangeableTiming");
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mClothOffASName_s, "ClothOffASName");
}

bool ForkClothOnOffASPlay::init_(sead::Heap* heap) { return true; }

bool ForkClothOnOffASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104889e0u, 0x104889e4u, 0x1004fe28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004fe18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004fe08u>>(type);
}

void ForkClothOnOffASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* actor = reinterpret_cast<ClothActorView*>(detail::ptrOf(mActor));
    auto* sub3b0 = detail::ptrOf(actor->mSub3b0);
    auto* sub3a0 = sub3b0 != nullptr ? detail::ptrOf(actor->mSub3a0) : nullptr;
    if (sub3b0 != nullptr && sub3a0 != nullptr) {
        bool is_calm = false;
        if (auto* wind = detail::ptrOf(sub3a0->mWindSub)) {
            is_calm = detail::readGlobal<f32>(0x1004fe38u) > static_cast<f32>(wind->mWindSpeed);
        }

        if ((static_cast<u32>(sub3b0->mFlags0c) & 0x2u) != 0u && !is_calm) {
            sub3b0->mFlags10 = static_cast<u32>(sub3b0->mFlags10) | 0x2u;
            detail::vcallAt<void>(&mASName_s, 0x04, 0x1c);
            const u32 ignore_same =
                static_cast<u32>(detail::readField<u8>(detail::ptrOf(mIsIgnoreSame_s), 0));
            botw::abi::call<void>(0x037946f0u, this, mASName_s.cstr(), ignore_same,
                                  static_cast<s32>(*detail::ptrOf(mTargetBone_s)),
                                  static_cast<s32>(*detail::ptrOf(mSeqBank_s)),
                                  detail::readGlobal<f32>(0x1004fe3cu));
        } else {
            sub3a0->mFlags10 = static_cast<u32>(sub3a0->mFlags10) | 0x00020000u;
            detail::vcallAt<void>(&mClothOffASName_s, 0x04, 0x1c);
            const u32 ignore_same =
                static_cast<u32>(detail::readField<u8>(detail::ptrOf(mIsIgnoreSame_s), 0));
            botw::abi::call<void>(0x037946f0u, this, mClothOffASName_s.cstr(), ignore_same,
                                  static_cast<s32>(*detail::ptrOf(mTargetBone_s)),
                                  static_cast<s32>(*detail::ptrOf(mSeqBank_s)),
                                  detail::readGlobal<f32>(0x1004fe3cu));
        }
    }

    if (static_cast<s32>(*detail::ptrOf(mChangeableTiming_s)) == 0) {
        mFlags.set(Flag_Changeable);
    } else {
        mFlags.reset(Flag_Changeable);
    }
}

void ForkClothOnOffASPlay::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x3a0);
    if (val_1 == 0) {
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x3b0);
        if (val_2 == 0) {
            return;
        }
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x10);
        detail::writeField<u32>(detail::globalPtr(val_2), 0x10,
                                static_cast<u32>((val_3 & 0xfffffffdu)));
        return;
    } else {
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x10);
        detail::writeField<u32>(detail::globalPtr(val_1), 0x10,
                                static_cast<u32>((val_4 & 0xfffdffffu)));
        u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0x3b0);
        if (val_5 == 0) {
            return;
        }
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x10);
        detail::writeField<u32>(detail::globalPtr(val_5), 0x10,
                                static_cast<u32>((val_6 & 0xfffffffdu)));
        return;
    }
}

void ForkClothOnOffASPlay::calc_() {
    enum ChangeableTiming : s32 {
        ChangeableTiming_CancelFrame = 2,
        ChangeableTiming_AfterEvent = 3
    };
    enum EndState : s32 { EndState_Finish = 1, EndState_Changeable = 2 };
    constexpr u32 kIsInCancelFrame = 0x03712d8cu;
    constexpr u32 kIsEventActive = 0x029534d8u;
    constexpr u32 kIsASFinished = 0x03794838u;
    constexpr u32 kNoChangeEvent = 0x16;
    constexpr u32 kAnyFrame = 0x1004fe00u;
    constexpr s32 kASList = 0x394;
    const s32 timing = *mChangeableTiming_s;
    if (timing == ChangeableTiming_CancelFrame) {
        botw::GuestLocal<std::array<be<u32>, 2>> any_frame(
            *detail::globalPtr<const std::array<be<u32>, 2>>(kAnyFrame));
        const bool is_changeable =
            botw::abi::call<u32>(kIsInCancelFrame, detail::readPtr(detail::ptrOf(mActor), kASList),
                                 static_cast<s32>(*mTargetBone_s), static_cast<s32>(*mSeqBank_s),
                                 any_frame.ptr()) != 0u;
        mFlags.change(Flag_Changeable, is_changeable);
    } else if (timing == ChangeableTiming_AfterEvent) {
        const bool is_changeable =
            botw::abi::call<u32>(kIsEventActive, detail::ptrOf(mActor), kNoChangeEvent, 0,
                                 static_cast<s32>(*mTargetBone_s),
                                 static_cast<s32>(*mSeqBank_s)) == 0u;
        mFlags.change(Flag_Changeable, is_changeable);
    }
    if (botw::abi::call<u32>(kIsASFinished, this, static_cast<s32>(*mTargetBone_s),
                             static_cast<s32>(*mSeqBank_s)) == 0u) {
        return;
    }
    const s32 end_state = *mEndState_s;
    if (end_state == EndState_Finish)
        detail::setFinished(this);
    else if (end_state == EndState_Changeable)
        mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x021f9f90, &ForkClothOnOffASPlay::enter_);
BOTW_EXPORT(0x021fa250, &ForkClothOnOffASPlay::leave_);
BOTW_EXPORT(0x021fa28c, &ForkClothOnOffASPlay::loadParams_);

BOTW_EXPORT(0x021f9f34, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021f9f88, &ForkClothOnOffASPlay::init_);
BOTW_EXPORT(0x021fa494, &ForkClothOnOffASPlay::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021fa0e8, &ForkClothOnOffASPlay::calc_);

} // namespace uking::action
