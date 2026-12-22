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
BOTW_EXPORT(0x0263a8d0, &GanonBeastSufferChanger::leave_);
BOTW_EXPORT(0x0263a8d4, &GanonBeastSufferChanger::loadParams_);

} // namespace uking::ai
