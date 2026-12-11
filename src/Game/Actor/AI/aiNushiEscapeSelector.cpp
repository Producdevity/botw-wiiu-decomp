// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNushiEscapeSelector.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct NushiActorView {
    BOTW_PAD(0x00, 0x4fc);
    be<u32> mField4FC{};
    BOTW_PAD(0x500, 0x74d);
    be<s8> mEscapeCount{};
};
BOTW_CHECK_OFFSET(NushiActorView, mField4FC, 0x4fc);
BOTW_CHECK_OFFSET(NushiActorView, mEscapeCount, 0xc4d);

struct NushiGameDataMgrView {
    BOTW_PAD(0x00, 0x710);
    gptr<gptr<void>> mFlagBuffer{};
    be<u8> mFlagMode{};
};
BOTW_CHECK_OFFSET(NushiGameDataMgrView, mFlagBuffer, 0x710);
BOTW_CHECK_OFFSET(NushiGameDataMgrView, mFlagMode, 0x714);

} // namespace

bool NushiEscapeSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf08u, 0x1048cf0cu, 0x101338b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101338a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10133894u>>(type);
}

bool NushiEscapeSelector::init_(sead::Heap* heap) { return true; }

void NushiEscapeSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    using NushiType = sead::RuntimeTypeInfo::TypeNode<0x10487250u, 0x1048724cu, 0x101338e4u>;
    auto* nushi = reinterpret_cast<NushiActorView*>(dynamicCast<NushiType>(rawPtr(mActor), 0xe8u));
    if (!nushi) {
        aiSetFailed(this);
        return;
    }
    auto* actor = reinterpret_cast<const NushiActorView*>(rawPtr(mActor));
    if (static_cast<u32>(actor->mField4FC) != 0u) {
        auto* gdm = rawPtr(botw::global_at<gptr<NushiGameDataMgrView>, 0x1046d5b0u>());
        botw::GuestLocal<be<u8>> flag(0u);
        const void* flag_name = &botw::global_at<u8, 0x104e52ecu>();
        botw::abi::call<void>(0x0320fa14u, rawPtr(*gdm->mFlagBuffer), flag.ptr(), flag_name,
                              static_cast<u32>(gdm->mFlagMode), 1u);
        const s8 next_count = static_cast<s8>(static_cast<s8>(nushi->mEscapeCount) + 1);
        nushi->mEscapeCount = next_count;
        if (*flag != 0u &&
            static_cast<s32>(next_count) < static_cast<s32>(*mNumOfAllowedEscapes_s)) {
            aiChangeChildRaw(this, rodataStr<0x101338fcu>("\343\203\257\343\203\274\343\203\227"));
            return;
        }
    }
    aiChangeChildRaw(this, rodataStr<0x101338f4u>("\346\266\210\346\273\205"));
}

void NushiEscapeSelector::leave_() {}

void NushiEscapeSelector::loadParams_() {
    getStaticParam(&mNumOfAllowedEscapes_s, "NumOfAllowedEscapes");
}

BOTW_EXPORT(0x027d69a8, &NushiEscapeSelector::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027d65cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027d6620, &NushiEscapeSelector::init_);
BOTW_EXPORT(0x027d6628, &NushiEscapeSelector::enter_);
BOTW_EXPORT(0x027d6870, &NushiEscapeSelector::leave_);
BOTW_EXPORT(0x027d6874, &NushiEscapeSelector::loadParams_);

BOTW_EXPORT(0x027d6560, (&constructAiZero<NushiEscapeSelector, kAiCtor, 0x1013393cu>));

} // namespace uking::ai
