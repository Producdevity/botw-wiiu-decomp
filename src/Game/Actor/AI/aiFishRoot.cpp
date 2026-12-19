// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiFishRoot.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct FishPhysView {
    BOTW_PAD(0x00, 0x110);
    be<f32> waterDepth{};
};
BOTW_CHECK_OFFSET(FishPhysView, waterDepth, 0x110);

struct FishSub330View {
    BOTW_PAD(0x00, 0xa8);
    gptr<void> callbackPtr{};
};
BOTW_CHECK_OFFSET(FishSub330View, callbackPtr, 0xa8);

struct FishSub388View {
    BOTW_PAD(0x00, 0x54);
    u8 flag54{};
};
BOTW_CHECK_OFFSET(FishSub388View, flag54, 0x54);

struct FishParamItemView {
    BOTW_PAD(0x00, 0x6c);
    be<f32> value6c{};
};
BOTW_CHECK_OFFSET(FishParamItemView, value6c, 0x6c);

struct FishParamListView {
    BOTW_PAD(0x00, 0x240);
    be<u32> count{};
    gptr<gptr<FishParamItemView>> items{};
};
BOTW_CHECK_OFFSET(FishParamListView, count, 0x240);
BOTW_CHECK_OFFSET(FishParamListView, items, 0x244);

struct FishParamHolderView {
    BOTW_PAD(0x00, 0x78);
    gptr<FishParamListView> list{};
};
BOTW_CHECK_OFFSET(FishParamHolderView, list, 0x78);

struct FishActorView {
    BOTW_PAD(0x00, 0x278);
    be<f32> scaleY{};
    BOTW_PAD(0x27c, 0xb4);
    gptr<FishSub330View> sub330{};
    BOTW_PAD(0x334, 0x1c);
    be<f32> aabbMinY{};
    BOTW_PAD(0x354, 0x08);
    be<f32> aabbMaxY{};
    BOTW_PAD(0x360, 0x28);
    gptr<FishSub388View> sub388{};
    BOTW_PAD(0x38c, 0x10);
    gptr<FishParamHolderView> paramHolder{};
};
BOTW_CHECK_OFFSET(FishActorView, scaleY, 0x278);
BOTW_CHECK_OFFSET(FishActorView, sub330, 0x330);
BOTW_CHECK_OFFSET(FishActorView, aabbMinY, 0x350);
BOTW_CHECK_OFFSET(FishActorView, aabbMaxY, 0x35c);
BOTW_CHECK_OFFSET(FishActorView, sub388, 0x388);
BOTW_CHECK_OFFSET(FishActorView, paramHolder, 0x39c);

} // namespace

FishRoot* FishRoot::construct(FishRoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<FishRoot*>(kOperatorNew, 0x158u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02534038u, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x100f6bbcu);

    auto* base = reinterpret_cast<u8*>(self);
    for (u32 off = 0xa0u; off <= 0xc8u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    botw::abi::call<void>(0x0378dca0u, base + 0xccu);

    const u32 f_81c = static_cast<u32>(botw::global_at<be<u32>, 0x100f681cu>());
    for (u32 off = 0xd8u; off <= 0x120u; off += 4u)
        fieldAt<be<u32>>(self, off) = f_81c;

    for (u32 off = 0x124u; off <= 0x130u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    fieldAt<u8>(self, 0x134u) = 0u;
    fieldAt<u8>(self, 0x135u) = 0u;
    fieldAt<u8>(self, 0x136u) = 0u;

    fieldAt<be<u32>>(self, 0x138u) = 0u;
    fieldAt<be<u32>>(self, 0x13cu) = 0u;

    fieldAt<be<u32>>(self, 0x140u) = 0x100f6b94u;
    fieldAt<gptr<void>>(self, 0x144u) = base + 0x138u;
    fieldAt<be<u32>>(self, 0x148u) = static_cast<u32>(botw::global_at<be<u32>, 0x100f66dcu>());
    fieldAt<be<u32>>(self, 0x14cu) = static_cast<u32>(botw::global_at<be<u32>, 0x100f6820u>());
    fieldAt<be<u32>>(self, 0x150u) = static_cast<u32>(botw::global_at<be<u32>, 0x100f6824u>());
    fieldAt<u8>(self, 0x154u) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void FishRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025342e8u, this, params);
    botw::abi::call<void>(0x0260defcu, this);

    auto* actor = reinterpret_cast<FishActorView*>(rawPtr(mActor));
    if (auto* phys = botw::abi::call<FishPhysView*>(0x037966a8u, actor)) {
        phys->waterDepth = static_cast<f32>(*rawPtr(mInWaterDepth_s)) * 0.9f;
        botw::abi::call<void>(0x03448a5cu, phys, 1);
        botw::abi::call<void>(0x0344c438u, phys, 0);
        botw::abi::call<void>(0x0344a420u, phys, 30.0f);
    }

    mField124 = 0;
    botw::abi::call<void>(0x0260df68u, this);
    botw::abi::call<void>(0x0260dfa8u, this);
    botw::abi::call<void>(0x0378da14u, mLinkCc);
    botw::abi::call<void>(0x0260dfe8u, this);
    botw::abi::call<void>(0x0260e0b4u, this);
    mField128 = 0;
    mField118 = 0.0f;
    mField114 = 0.5f;

    if (auto* sub330 = rawPtr(actor->sub330)) {
        if (static_cast<u32>(mField13c) != 0) {
            botw::abi::call<void>(0x03985574u, sub330, sub330, 3);
            botw::abi::call<void>(0x0260d7dcu, this, sub330);
            mField148 = mField114;

            auto* list = rawPtr(rawPtr(actor->paramHolder)->list);
            auto* items = rawPtr(list->items);
            const u32 idx = (static_cast<u32>(list->count) > 49u) ? 49u : 0u;
            mField14c = rawPtr(items[idx])->value6c;
            sub330->callbackPtr = mSub140;
        }
    }

    botw::abi::call<void>(0x0260e144u, this);

    auto* curActor = reinterpret_cast<FishActorView*>(rawPtr(mActor));
    if (static_cast<f32>(mHomePos.x) == 0.0f && static_cast<f32>(mHomePos.y) == 0.0f &&
        static_cast<f32>(mHomePos.z) == 0.0f) {
        mHomePos.z = mDefaultHomePos.z;
        mHomePos.y = mDefaultHomePos.y;
        mHomePos.x = mDefaultHomePos.x;
    }

    mHalfHeight =
        ((static_cast<f32>(curActor->aabbMaxY) - static_cast<f32>(curActor->aabbMinY)) * 0.5f) *
        static_cast<f32>(curActor->scaleY);
    botw::abi::call<void>(0x0260e26cu, this);

    auto* finalActor = reinterpret_cast<FishActorView*>(rawPtr(mActor));
    if (auto* sub388 = rawPtr(finalActor->sub388))
        sub388->flag54 = 1;
}

void FishRoot::loadParams_() {
    botw::abi::call<void>(0x02534b3cu, this); // uking::ai::CapturedActorRoot::loadParams_
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mOnGroundDepth_s, "OnGroundDepth");
    getStaticParam(&mNextJumpTimeBase_s, "NextJumpTimeBase");
    getStaticParam(&mNextJumpTimeRand_s, "NextJumpTimeRand");
    getStaticParam(&mAllowReturnThreatDist_s, "AllowReturnThreatDist");
    getStaticParam(&mFrameUntilOutOfWater_s, "FrameUntilOutOfWater");
    getStaticParam(&mDistRunFromPlayerOnReturn_s, "DistRunFromPlayerOnReturn");
    getStaticParam(&mIgnoreFoodBase_s, "IgnoreFoodBase");
    getStaticParam(&mIgnoreFoodRand_s, "IgnoreFoodRand");
    getStaticParam(&mIgnoreFoodAfterSuccessBase_s, "IgnoreFoodAfterSuccessBase");
    getStaticParam(&mIgnoreFoodAfterSuccessRand_s, "IgnoreFoodAfterSuccessRand");
}

bool FishRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bf80u, 0x1048bf7cu, 0x100f67c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b5c8u, 0x1048b5ccu, 0x100f67a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f6728u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f6718u>>(type);
}

BOTW_EXPORT(0x0260d0fc, &FishRoot::construct);
BOTW_EXPORT(0x0260e3e0, &FishRoot::enter_);
BOTW_EXPORT(0x02610b38, &FishRoot::loadParams_);

BOTW_EXPORT(0x02613040, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02613088, &FishRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
