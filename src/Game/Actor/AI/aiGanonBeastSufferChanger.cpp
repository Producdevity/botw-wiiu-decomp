// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGanonBeastSufferChanger.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

GanonBeastSufferChanger* GanonBeastSufferChanger::construct(GanonBeastSufferChanger* self,
                                                            const InitArg* arg) {
    if (!self) {
        self = static_cast<GanonBeastSufferChanger*>(detail::allocObject(0x74u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x100fd210u);

    for (s32 off = 0x20; off < 0x48; off += 4)
        detail::writeField<u32>(self, off, 0u);
    for (s32 off = 0x48; off <= 0x60; off += 8) {
        detail::writeGuestPtr(self, off, 0x10263a00u);
        detail::writeGuestPtr(self, off + 4, 0x10263910u);
    }
    detail::writeField<u32>(self, 0x68, 0u);
    detail::writeField<u32>(self, 0x6c, detail::readGlobal<u32>(0x100fd0d0u));
    detail::writeField<u8>(self, 0x70, 0u);
    detail::writeField<u8>(self, 0x71, 0u);
    return self;
}

void GanonBeastSufferChanger::destroy(GanonBeastSufferChanger* self, u32 flags) {
    if (self == nullptr)
        return;

    void* slot = rawPtr(fieldAt<gptr<void>>(self, 0x68u));
    if (slot != nullptr) {
        using HolderType = sead::RuntimeTypeInfo::TypeNode<0x10488980u, 0x10488984u, 0x100fd070u>;
        void* holder = dynamicCast<HolderType>(rawPtr(fieldAt<gptr<void>>(slot, 0x0u)), 0x0u);
        if (holder != nullptr) {
            s32 ref_count = static_cast<s32>(fieldAt<be<s32>>(holder, 0x14u));
            if (ref_count > 0) {
                --ref_count;
                fieldAt<be<s32>>(holder, 0x14u) = ref_count;
                if (ref_count <= 0) {
                    fieldAt<be<u32>>(slot, 0x0u) = 0u;
                    virtualCall<void>(holder, 0x0u, 2u, 3u);
                }
            }
        }
        fieldAt<be<u32>>(self, 0x68u) = 0u;
    }

    botw::abi::call<void>(kAiDtor, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(ksys::act::ai::ActionBase::kOperatorDelete, self);
}

bool GanonBeastSufferChanger::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c12cu, 0x1048c130u, 0x100fd060u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fd050u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fd040u>>(type);
}

void GanonBeastSufferChanger::calc_() {
    const f32 zero = static_cast<f32>(botw::global_at<be<f32>, 0x100fd0d0u>());

    if (static_cast<s32>(*detail::ptrOf(mSufferChangeStopCounter_a)) <= 0) {
        bool active = false;
        if (mHasTimer != 0u) {
            botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x100fd10cu));
            if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 0u)
                active = true;
        }
        if (active && !(static_cast<f32>(mTimer) < zero)) {
            botw::abi::call<void>(0x0379241cu, &mTimer,
                                  static_cast<f32>(botw::global_at<be<f32>, 0x100fd108u>()));
        }
    }

    auto* child = vcallGetCurrentChild();
    if (virtualCall<u32>(child, 0x0Cu, 4u) != 0u || virtualCall<u32>(child, 0x0Cu, 3u) != 0u) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x100fd114u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 0u) {
            u8 mask = mUsedLabelMask;
            if ((mask & 7u) == 7u) {
                mask = 0u;
                mUsedLabelMask = 0u;
            }
            u32 chosen = 0u;
            u32 count = 1u;
            for (u32 i = 0; i < 3u; ++i) {
                if ((mask & (1u << i)) == 0u) {
                    const u32 r = botw::abi::call<u32>(0x030c499cu, globalRandom());
                    mask = mUsedLabelMask;
                    if (((static_cast<u64>(r) * static_cast<u64>(count)) >> 32) == 0u)
                        chosen = i;
                    ++count;
                }
            }
            mUsedLabelMask = static_cast<u8>(mask | (1u << chosen));

            const sead::SafeString* label = &mlabelName_s;
            if (chosen == 1u)
                label = &mlabelName2_s;
            else if (chosen == 2u)
                label = &mlabelName3_s;

            const u8 nul = botw::global_at<u8, 0x10263a00u>();
            if (static_cast<u8>(*label->cstr()) != nul) {
                struct SufferDialogArg {
                    gptr<const sead::SafeString> mstxt_name{};
                    gptr<const sead::SafeString> label_name{};
                    be<s32> close_option{0};
                    be<u32> unk_0c{0};
                    be<s32> timer{-1};
                    be<u32> unk_14{0};
                };
                BOTW_CHECK_SIZE(SufferDialogArg, 0x18);

                botw::GuestLocal<SufferDialogArg> dialog_arg;
                dialog_arg->mstxt_name = &mmstxtName_s;
                dialog_arg->label_name = label;
                dialog_arg->close_option = *detail::ptrOf(mCloseOption_s);
                dialog_arg->unk_0c = 1u;
                dialog_arg->timer = *detail::ptrOf(mTimer_s);
                dialog_arg->unk_14 = 0u;

                if (void* slot = rawPtr(mSimpleDialogUnit)) {
                    using HolderType =
                        sead::RuntimeTypeInfo::TypeNode<0x10488980u, 0x10488984u, 0x100fd070u>;
                    void* holder =
                        dynamicCast<HolderType>(rawPtr(fieldAt<gptr<void>>(slot, 0x0u)), 0x0u);
                    if (holder != nullptr &&
                        static_cast<s32>(fieldAt<be<s32>>(holder, 0x14u)) > 0) {
                        void* holder2 =
                            dynamicCast<HolderType>(rawPtr(fieldAt<gptr<void>>(slot, 0x0u)), 0x0u);
                        void* cue = holder2 != nullptr ? static_cast<u8*>(holder2) + 4 : nullptr;
                        botw::abi::call<void>(0x02b57030u, cue, dialog_arg.ptr());
                        botw::abi::call<void>(0x0263a314u, this);
                        return;
                    }
                }
            }
        }
        botw::abi::call<void>(0x0263a314u, this);
        return;
    }

    if (virtualCall<u32>(child, 0x0Cu, 5u) == 0u)
        return;

    botw::GuestLocal<sead::SafeString> key_c(sead::SafeString::fromGuestAddr(0x100fd10cu));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_c.ptr()) != 0u) {
        if (!static_cast<bool>(*detail::ptrOf(mInBeastGanonVoiceSequence_a)) && mHasTimer != 0u &&
            !(static_cast<f32>(mTimer) > zero)) {
            botw::abi::call<void>(0x0263a2d0u, this);
        }
    } else {
        botw::GuestLocal<sead::SafeString> key_14(sead::SafeString::fromGuestAddr(0x100fd114u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_14.ptr()) != 0u &&
            !static_cast<bool>(*detail::ptrOf(mIsWeakPointAppearMode_a))) {
            botw::abi::call<void>(0x0263a314u, this);
        }
    }
}

void GanonBeastSufferChanger::leave_() {}

void GanonBeastSufferChanger::loadParams_() {
    getStaticParam(&mWeakPoint1Time_s, "WeakPoint1Time");
    getStaticParam(&mWeakPoint2Time_s, "WeakPoint2Time");
    getStaticParam(&mWeakPoint3Time_s, "WeakPoint3Time");
    getStaticParam(&mWeakPoint4Time_s, "WeakPoint4Time");
    getStaticParam(&mCloseOption_s, "CloseOption");
    getStaticParam(&mTimer_s, "Timer");
    getStaticParam(&mmstxtName_s, "mstxtName");
    getStaticParam(&mlabelName_s, "labelName");
    getStaticParam(&mlabelName2_s, "labelName2");
    getStaticParam(&mlabelName3_s, "labelName3");
    getAITreeVariable(&mIsWeakPointAppearMode_a, "IsWeakPointAppearMode");
    getAITreeVariable(&mSufferChangeStopCounter_a, "SufferChangeStopCounter");
    getAITreeVariable(&mSimpleDialogUnit_a, "SimpleDialogUnit");
    getAITreeVariable(&mInBeastGanonVoiceSequence_a, "InBeastGanonVoiceSequence");
}

BOTW_EXPORT(0x02639ec8, &GanonBeastSufferChanger::construct);
BOTW_EXPORT(0x0263a058, &GanonBeastSufferChanger::destroy);
BOTW_EXPORT(0x0263accc, &GanonBeastSufferChanger::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0263a4b4, &GanonBeastSufferChanger::calc_);
BOTW_EXPORT(0x0263a8d0, &GanonBeastSufferChanger::leave_);
BOTW_EXPORT(0x0263a8d4, &GanonBeastSufferChanger::loadParams_);

} // namespace uking::ai
