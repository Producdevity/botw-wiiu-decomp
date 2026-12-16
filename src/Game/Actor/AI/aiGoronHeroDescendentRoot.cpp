// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGoronHeroDescendentRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using BaseActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x10104a80u>;

struct GoronActorView {
    BOTW_PAD(0x00, 0x54);
    u8 mState54{};
    BOTW_PAD(0x55, 0x21f);
    u8 mSub274[0x0c]{};
    BOTW_PAD(0x280, 0xe4);
    be<u32> mFlags364{};
    BOTW_PAD(0x368, 0x2c);
    gptr<void> mAsList394{};
    BOTW_PAD(0x398, 0x38);
    gptr<void> mSub3D0{};
};
BOTW_CHECK_OFFSET(GoronActorView, mState54, 0x54);
BOTW_CHECK_OFFSET(GoronActorView, mSub274, 0x274);
BOTW_CHECK_OFFSET(GoronActorView, mFlags364, 0x364);
BOTW_CHECK_OFFSET(GoronActorView, mAsList394, 0x394);
BOTW_CHECK_OFFSET(GoronActorView, mSub3D0, 0x3d0);

struct GoronActorLink {
    gptr<void> mMgr{};
    be<s32> mIndex{};
    u8 mFlag{};
    u8 mPad[3]{};
};
BOTW_CHECK_SIZE(GoronActorLink, 0x0c);

struct GoronActorRef {
    u8 mFlag0{};
    u8 mPad1[3]{};
    be<u32> mVal4{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(GoronActorRef, 0x0c);

struct GoronMtx48 {
    be<u32> mWords[12]{};
};
BOTW_CHECK_SIZE(GoronMtx48, 0x30);

} // namespace

void GoronHeroDescendentRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (botw::abi::call<u32>(0x030ea2f4u, this) != 0u)
        mFlag198 = 0u;

    auto* av = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
    if (av->mState54 != 1u) {
        botw::GuestLocal<sead::Vector3f> v1;
        botw::GuestLocal<sead::Vector3f> v2;
        if (botw::abi::call<u32>(0x0266a698u, this, v2.ptr(), v1.ptr()) != 0u) {
            auto* av2 = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
            botw::GuestLocal<GoronMtx48> mtx;
            botw::abi::call<void>(0x0243f28cu, mtx.ptr(), av2->mSub274, v1.ptr(), v2.ptr());
            auto* av3 = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
            virtualCall<void>(av3, 0xe8u, 84, mtx.ptr(), 1u, 1u);
            botw::abi::call<void>(0x037b4ddcu, av3);
        }
    }

    auto* av4 = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
    if (void* sub3d0 = rawPtr(av4->mSub3D0)) {
        botw::GuestLocal<sead::SafeString> talk_key(rodataStr<0x10104e18u>("Talk"));
        if (void* slot = botw::abi::call<void*>(0x03171cd8u, sub3d0, talk_key.ptr()))
            botw::abi::call<void>(0x03170798u, slot, mSub19C);

        auto* av5 = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
        botw::GuestLocal<sead::SafeString> lock_key(rodataStr<0x10104e20u>("LockOn"));
        if (void* slot = botw::abi::call<void*>(0x03171cd8u, rawPtr(av5->mSub3D0), lock_key.ptr()))
            botw::abi::call<void>(0x03170798u, slot, mSub19C);
    }

    botw::abi::call<void*>(0x02b62a40u);

    botw::GuestLocal<GoronActorRef> ref;
    ref->mFlag0 = 0u;
    ref->mFlag8 = 0u;
    ref->mVal4 = 0u;

    if (void* nav = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44)) {
        auto* pl_link = botw::abi::call<GoronActorLink*>(0x02b62ba8u);
        void* acquired = nullptr;
        if (static_cast<s32>(pl_link->mIndex) == -1) {
            botw::abi::call<void*>(0x031f9dc0u, ref.ptr(), static_cast<void*>(nullptr));
        } else {
            void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(pl_link->mMgr));
            void* raw_target = botw::abi::call<void*>(0x0378d8dcu, rawPtr(pl_link->mMgr),
                                                      static_cast<s32>(pl_link->mIndex),
                                                      static_cast<u32>(pl_link->mFlag));
            if (raw_target != nullptr) {
                void* casted = dynamicCast<BaseActorTypeNode>(raw_target, 0xe8u);
                acquired = botw::abi::call<void*>(0x031f9dc0u, ref.ptr(), casted);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);
            if (acquired != nullptr) {
                if (void* target = botw::abi::call<void*>(0x030e16f8u, ref.ptr()))
                    botw::abi::call<void>(0x03471444u, nav, target);
            }
        }
    }

    auto* av6 = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
    mFlag4B = 0u;
    if ((static_cast<u32>(av6->mFlags364) & 0x20u) == 0u)
        mFlag4A = 0u;

    mFlag144 = 0u;
    mFieldC0 = 0x08000000u;
    botw::abi::call<void>(0x0378da14u, mSub128);
    virtualCall<void>(mSub128, 0x20u, 2);

    mFlag168 = 0u;
    botw::abi::call<void>(0x0378da14u, mSub14C);
    virtualCall<void>(mSub14C, 0x20u, 2);

    mFloatD4 = -1.0f;
    mFloatD8 = 0.0f;
    mFloatD0 = -1.0f;
    botw::abi::call<void>(0x0339bf38u, rawPtr(mActor));

    botw::GuestLocal<sead::SafeString> normal_key(rodataStr<0x10104e28u>("Normal"));
    auto* av7 = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
    botw::abi::call<void>(0x0370ee34u, rawPtr(av7->mAsList394), 55u, normal_key.ptr(), 0u);
    auto* av8 = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
    botw::abi::call<void>(0x0370ee34u, rawPtr(av8->mAsList394), 56u, normal_key.ptr(), 0u);

    botw::abi::call<void>(0x0266a970u, this);
    mFlag49 = 0u;
    mFlag48 = 0u;

    auto* av9 = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
    botw::abi::call<void>(0x0370e02cu, rawPtr(av9->mAsList394));

    if (botw::abi::call<u32>(0x037b84ecu, this) == 0u) {
        if (botw::abi::call<u32>(0x0266aa78u, this) != 0u) {
            aiChangeChildRaw(this, rodataStr<0x10104e30u>("屈む"), nullptr);
        } else if (mFlag4A != 0u) {
            aiChangeChildRaw(this, rodataStr<0x10104e38u>("砲台内"), nullptr);
        } else {
            botw::abi::call<void>(0x0266ad88u, this);
        }
    }

    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
}

bool GoronHeroDescendentRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c300u, 0x1048c2fcu, 0x10104a70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10104928u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10104918u>>(type);
}

void GoronHeroDescendentRoot::leave_() {
    struct TargetView {
        BOTW_PAD(0x00, 0x24);
        gptr<void> mField24{};
    };
    BOTW_CHECK_OFFSET(TargetView, mField24, 0x24);
    auto* target = botw::abi::call<TargetView*>(0x037966a8u, rawPtr(mActor));
    if (!target)
        return;
    auto* param = botw::abi::call<be<f32>*>(0x03456f8cu, rawPtr(target->mField24));
    *param = 50.0f;
}

void GoronHeroDescendentRoot::loadParams_() {
    getStaticParam(&mGuardEndDelayTime_s, "GuardEndDelayTime");
    getStaticParam(&mWhistleReactTimeGo_s, "WhistleReactTimeGo");
    getStaticParam(&mWhistleReactTimeStop_s, "WhistleReactTimeStop");
    getStaticParam(&mAppearWaitTime_s, "AppearWaitTime");
    getStaticParam(&mPlayerNearDist_s, "PlayerNearDist");
    getStaticParam(&mPlayerLeaveDist_s, "PlayerLeaveDist");
    getStaticParam(&mPlayerSeparateDist_s, "PlayerSeparateDist");
    getStaticParam(&mFollowModeFlagName_s, "FollowModeFlagName");
    getStaticParam(&mPlayerFollowOffset_s, "PlayerFollowOffset");
}

BOTW_EXPORT(0x0266f7a4, &GoronHeroDescendentRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0266ae14, &GoronHeroDescendentRoot::enter_);
BOTW_EXPORT(0x0266da60, &GoronHeroDescendentRoot::leave_);
BOTW_EXPORT(0x0266daa0, &GoronHeroDescendentRoot::loadParams_);

} // namespace uking::ai
