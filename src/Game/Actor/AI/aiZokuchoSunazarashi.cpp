// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiZokuchoSunazarashi.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "botw/globals.h"

namespace uking::ai {

namespace {

struct ZokuchoActorLinkRef {
    u8 mAcquired{};
    u8 mPad0[3]{};
    be<u32> mActor{};
    u8 mFlag{};
    u8 mPad1[3]{};
};
BOTW_CHECK_SIZE(ZokuchoActorLinkRef, 0xc);

struct ZokuchoSub3B0View {
    BOTW_PAD(0x0, 0x26);
    be<u16> mFlags26;
};
BOTW_CHECK_OFFSET(ZokuchoSub3B0View, mFlags26, 0x26);

struct ZokuchoActorView {
    BOTW_PAD(0x0, 0x3b0);
    gptr<ZokuchoSub3B0View> mSub3B0;
};
BOTW_CHECK_OFFSET(ZokuchoActorView, mSub3B0, 0x3b0);

struct ZokuchoSubE8View {
    BOTW_PAD(0x0, 0xe8);
    be<u32> mFlagsE8;
};
BOTW_CHECK_OFFSET(ZokuchoSubE8View, mFlagsE8, 0xe8);

struct ZokuchoNavView {
    BOTW_PAD(0x0, 0xc);
    be<u32> mFieldC;
};
BOTW_CHECK_OFFSET(ZokuchoNavView, mFieldC, 0xc);

} // namespace

void ZokuchoSunazarashi::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (botw::abi::call<s32>(0x0378da88u, &mLink3C) != 0) {
        botw::GuestLocal<ZokuchoActorLinkRef> ref;
        ref->mActor = 0u;
        ref->mAcquired = 0u;
        ref->mFlag = 0u;
        if (static_cast<s32>(mLinkId40) != -1) {
            void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(mLink3C));
            if (void* targetRaw = botw::abi::call<void*>(0x0378d8dcu, rawPtr(mLink3C),
                                                         static_cast<s32>(mLinkId40), mLinkFlag44);
                targetRaw != nullptr) {
                using ActorType =
                    sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1017799cu>;
                void* target = dynamicCast<ActorType>(targetRaw, 0xe8u);
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);
        } else {
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), static_cast<void*>(nullptr));
        }

        if (botw::abi::call<s32>(0x030e0f04u, ref.ptr()) != 0)
            botw::abi::call<void>(0x030e0c88u, ref.ptr(), 0);
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2);
    }

    auto* actor = reinterpret_cast<ZokuchoActorView*>(rawPtr(mActor));
    if (ZokuchoSub3B0View* sub3B0 = actor->mSub3B0; sub3B0 != nullptr)
        sub3B0->mFlags26 = static_cast<u16>(static_cast<u16>(sub3B0->mFlags26) | 0x1u);

    if (auto* subE8 = botw::abi::call<ZokuchoSubE8View*>(0x037966a8u, rawPtr(mActor));
        subE8 != nullptr) {
        subE8->mFlagsE8 = static_cast<u32>(subE8->mFlagsE8) | 0x10u;
        botw::abi::call<void>(0x0344eb70u, subE8, 0.0f);
    }

    if (auto* nav = virtualCall<ZokuchoNavView*>(rawPtr(mActor), 0xe8u, 44u);
        nav != nullptr && static_cast<u32>(nav->mFieldC) == 0u) {
        void* navMgr = rawPtr(botw::global_at<gptr<void>, 0x1046fe50u>());
        botw::abi::call<void>(0x03478f78u, navMgr, nav);
    }

    mFlag56 = 0u;
    mFlag54 = 0u;
    mFlag55 = 0u;
    vcallSelf<void, 0x11cu>(this);
}

void ZokuchoSunazarashi::loadParams_() {
    getStaticParam(&mPlayerLostDis_s, "PlayerLostDis");
    getStaticParam(&mLeadPlayerAngle_s, "LeadPlayerAngle");
    getStaticParam(&mMoveTargetDist_s, "MoveTargetDist");
    getStaticParam(&mStopMoveDist_s, "StopMoveDist");
    getStaticParam(&mStayAwayDist_s, "StayAwayDist");
}

bool ZokuchoSunazarashi::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e3bcu, 0x1048e3b8u, 0x1017798cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10177914u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10177904u>>(type);
}

BOTW_EXPORT(0x029a4d3c, &ZokuchoSunazarashi::enter_);
BOTW_EXPORT(0x029a648c, &ZokuchoSunazarashi::loadParams_);

BOTW_EXPORT(0x029a7990, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029a79d8, &ZokuchoSunazarashi::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
