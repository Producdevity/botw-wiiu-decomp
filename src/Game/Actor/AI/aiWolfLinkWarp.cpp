// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWolfLinkWarp.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct WolfLinkExtView {
    BOTW_PAD(0x0, 0xf30);
    be<f32> mSpeed;
};
BOTW_CHECK_OFFSET(WolfLinkExtView, mSpeed, 0xf30);

struct InlineParamPackStorage {
    u8 mEntries[0x680];
    be<s32> mCount;
};
BOTW_CHECK_SIZE(InlineParamPackStorage, 0x684);

} // namespace

void WolfLinkWarp::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const f32 transit =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(*rawPtr(mTransitFrames_s))));
    mTransitTimer0 = transit;
    mTransitTimer1 = transit;
    mTransitTimer2 = -1.0f;

    const f32 fail = static_cast<f32>(static_cast<s32>(*rawPtr(mFramesUntilFail_s)));
    mFailTimer0 = fail;
    mFailTimer1 = fail;
    mFailTimer2 = -1.0f;

    mFlags74 = 1u;
    auto* ext = reinterpret_cast<WolfLinkExtView*>(rawPtr(mActorExt68));
    if (static_cast<f32>(ext->mSpeed) > 1.1920928955078125e-07f)
        mFlags74 = 3u;

    botw::GuestLocal<InlineParamPackStorage> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x029a2b24u);
    pack->mCount = 0;

    botw::GuestLocal<sead::SafeString> key(rodataStr<0x101771e4u>("LeaderActor"));
    void* leader = botw::abi::call<void*>(0x02b62ba8u);
    botw::abi::call<void>(0x030ec8d0u, pack.ptr(), leader, key.ptr(), -1);
    aiChangeChildRaw(this, rodataStr<0x101771f0u>("ワープ前"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x029a2bc0u, 0u, 0u);
}

bool WolfLinkWarp::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e3a4u, 0x1048e3a0u, 0x10177108u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101770f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101770e8u>>(type);
}

void WolfLinkWarp::loadParams_() {
    getStaticParam(&mNumCalcPerFrame_s, "NumCalcPerFrame");
    getStaticParam(&mFramesUntilFail_s, "FramesUntilFail");
    getStaticParam(&mTransitFrames_s, "TransitFrames");
    getStaticParam(&mWarpFromPlayerOffset_s, "WarpFromPlayerOffset");
    getStaticParam(&mInitialAngle_s, "InitialAngle");
    getStaticParam(&mAreaSearchRadius_s, "AreaSearchRadius");
    getStaticParam(&mAreaSearchCharacterRadius_s, "AreaSearchCharacterRadius");
    getStaticParam(&mAreaThreshold_s, "AreaThreshold");
    getDynamicParam(&mWarpType_d, "WarpType");
}

BOTW_EXPORT(0x029a0bbc, &WolfLinkWarp::enter_);
BOTW_EXPORT(0x029a2f1c, &WolfLinkWarp::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029a2654, &WolfLinkWarp::loadParams_);

} // namespace uking::ai
