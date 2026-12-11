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
    BOTW_PAD(0x0, 0x394);
    gptr<void> mSub394;
    BOTW_PAD(0x398, 0x18);
    gptr<ZokuchoSub3B0View> mSub3B0;
};
BOTW_CHECK_OFFSET(ZokuchoActorView, mSub394, 0x394);
BOTW_CHECK_OFFSET(ZokuchoActorView, mSub3B0, 0x3b0);

struct ZokuchoSearchFilter {
    u8 mData[0x30]{};
};
BOTW_CHECK_SIZE(ZokuchoSearchFilter, 0x30);

struct ZokuchoSearchDelegate {
    be<u32> mVtable{};
    gptr<void> mObj{};
    be<u16> mDelta{};
    be<s16> mIndex{};
    be<u32> mFunc{};
};
BOTW_CHECK_SIZE(ZokuchoSearchDelegate, 0x10);

struct ZokuchoMaterialHandle {
    be<u32> mWord0{};
    be<u32> mWord1{};
    be<u32> mVtable{};
};
BOTW_CHECK_SIZE(ZokuchoMaterialHandle, 0x0c);

struct ZokuchoSubE8View {
    BOTW_PAD(0x0, 0xe8);
    be<u32> mFlagsE8;
};
BOTW_CHECK_OFFSET(ZokuchoSubE8View, mFlagsE8, 0xe8);

struct ZokuchoNavView {
    BOTW_PAD(0x0, 0xc);
    be<u32> mFieldC;
    BOTW_PAD(0x10, 0x14c);
    sead::Vector3f mVec15C;
    sead::Vector3f mVec168;
    BOTW_PAD(0x174, 0x23);
    u8 mFlag197;
    u8 mLock198[0x3c];
    be<u32> mFlags1D4;
    BOTW_PAD(0x1d8, 0x18);
    sead::Vector3f mVec1F0;
    BOTW_PAD(0x1fc, 0x4c);
    u8 mFlag248;
    BOTW_PAD(0x249, 0x37);
    be<f32> mVal280;
};
BOTW_CHECK_OFFSET(ZokuchoNavView, mFieldC, 0xc);
BOTW_CHECK_OFFSET(ZokuchoNavView, mVec15C, 0x15c);
BOTW_CHECK_OFFSET(ZokuchoNavView, mVec168, 0x168);
BOTW_CHECK_OFFSET(ZokuchoNavView, mFlag197, 0x197);
BOTW_CHECK_OFFSET(ZokuchoNavView, mLock198, 0x198);
BOTW_CHECK_OFFSET(ZokuchoNavView, mFlags1D4, 0x1d4);
BOTW_CHECK_OFFSET(ZokuchoNavView, mVec1F0, 0x1f0);
BOTW_CHECK_OFFSET(ZokuchoNavView, mFlag248, 0x248);
BOTW_CHECK_OFFSET(ZokuchoNavView, mVal280, 0x280);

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

void ZokuchoSunazarashi::calc_() {
    if (botw::abi::call<u32>(0x0378da88u, &mLink3C) == 0u) {
        if (void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c244u>())) {
            botw::GuestLocal<be<u32>> found_actor(0u);
            botw::GuestLocal<ZokuchoSearchFilter> filter;
            void* filter_cfg = &botw::global_at<u8, 0x10177a10u>();
            void* zero_vec = &botw::global_at<u8, 0x10549dd0u>();
            botw::abi::call<void>(0x033927c8u, filter.ptr(), filter_cfg, rawPtr(mActor),
                                  found_actor.ptr(), zero_vec);

            botw::GuestLocal<ZokuchoSearchDelegate> cb;
            cb->mVtable = 0x101779acu;
            cb->mObj = filter.ptr();
            cb->mDelta = 0u;
            cb->mIndex = -1;
            cb->mFunc = 0x03392aa4u;

            botw::GuestLocal<be<u32>> search_kind(12u);
            void* search_name = &botw::global_at<u8, 0x104f5dd0u>();
            botw::abi::call<void>(0x0378fb68u, mgr, search_name, cb.ptr(), search_kind.ptr());

            if (const u32 found = static_cast<u32>(*found_actor); found != 0u) {
                botw::abi::call<void>(0x0378dce8u, &mLink3C, found, 0u);
                botw::abi::call<void>(0x0378af8cu, rawPtr(mActor), found, 0u);
            }
        }
    }

    if (void* sub = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor))) {
        const auto* mat_src = botw::abi::call<const be<u32>*>(0x0344bf90u, sub);
        botw::GuestLocal<ZokuchoMaterialHandle> mat;
        mat->mVtable = 0x102b3138u;
        mat->mWord0 = mat_src[0];
        mat->mWord1 = mat_src[1];

        const u32 is_sand = (botw::abi::call<u32>(0x02b11dccu, mat.ptr()) != 0u) ? 1u : 0u;
        auto* actor = reinterpret_cast<ZokuchoActorView*>(rawPtr(mActor));
        botw::abi::call<void>(0x03713120u, rawPtr(actor->mSub394), 66u, 10u, is_sand, 0u);

        void* as_ctrl = rawPtr(reinterpret_cast<ZokuchoActorView*>(rawPtr(mActor))->mSub394);
        const f32 spd = botw::abi::call<f32>(0x0344a2c0u, sub);
        botw::abi::call<void>(0x03713060u, as_ctrl, 10u, 0u, spd / 30.0f);

        void* as_ctrl2 = rawPtr(reinterpret_cast<ZokuchoActorView*>(rawPtr(mActor))->mSub394);
        botw::abi::call<void>(0x03713060u, as_ctrl2, 2u, 0u, 0.0f);

        botw::abi::call<void>(0x0333bcecu, mat.ptr(), 2u);
    }

    if (botw::abi::call<u32>(0x0378db34u, &mLink3C) != 0u) {
        botw::abi::call<void>(0x029a4f18u, this);
        botw::abi::call<void>(0x029a5078u, this);
    } else {
        virtualCall<void>(this, 0xcu, 34u);
    }
}

void ZokuchoSunazarashi::leave_() {
    if (botw::abi::call<u32>(0x0378af4cu, rawPtr(mActor)) != 0u)
        botw::abi::call<void>(0x0378b19cu, rawPtr(mActor), 0u);

    if (void* comp = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor)); comp != nullptr) {
        botw::abi::call<void>(0x03448b44u, comp, 0.0f);
        botw::abi::call<void>(0x0344afc8u, comp,
                              &botw::global_at<const sead::Vector3f, 0x10549dd0u>());
        botw::abi::call<void>(0x0344eb70u, comp, 1.0f);
    }

    if (auto* nav = virtualCall<ZokuchoNavView*>(rawPtr(mActor), 0xe8u, 44u); nav != nullptr) {
        botw::abi::call<void>(0x030bb668u, nav->mLock198);
        nav->mFlags1D4 = (static_cast<u32>(nav->mFlags1D4) | 0x00010000u) & 0xffdfefffu;
        nav->mFlag248 = 0u;

        auto& nan_guard = botw::global_at<be<u32>, 0x10485d38u>();
        if (static_cast<u32>(nan_guard) == 0u) {
            nan_guard = 1u;
            botw::global_at<be<u32>, 0x10486b1cu>() = 0x7fc00000u;
        }
        const f32 nan0 = botw::global_at<be<f32>, 0x10486b1cu>();
        nav->mVec15C.x = nan0;
        nav->mVec15C.y = nan0;
        nav->mVec15C.z = nan0;

        if (static_cast<u32>(nan_guard) == 0u) {
            nan_guard = 1u;
            botw::global_at<be<u32>, 0x10486b1cu>() = 0x7fc00000u;
        }
        const f32 nan1 = botw::global_at<be<f32>, 0x10486b1cu>();
        nav->mVec1F0.x = 0.0f;
        nav->mVec168.x = nan1;
        nav->mVec1F0.y = 0.0f;
        nav->mVec168.y = nan1;
        nav->mVec1F0.z = 0.0f;
        nav->mVec168.z = nan1;
        nav->mFlag197 = 0u;
        nav->mVal280 = 0.0f;
        botw::abi::call<void>(0x030bb69cu, nav->mLock198);
    }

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

        botw::GuestLocal<be<u32>> msg(0x08000090u);
        void* dest = botw::abi::call<void*>(0x030e0414u, ref.ptr());
        botw::abi::call<void>(0x037d6ab8u, mSub70, dest, msg.ptr(), 0u, 0u);
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
    }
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
BOTW_EXPORT(0x029a5fa4, &ZokuchoSunazarashi::calc_);
BOTW_EXPORT(0x029a61b4, &ZokuchoSunazarashi::leave_);
BOTW_EXPORT(0x029a648c, &ZokuchoSunazarashi::loadParams_);

BOTW_EXPORT(0x029a7990, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029a79d8, &ZokuchoSunazarashi::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
