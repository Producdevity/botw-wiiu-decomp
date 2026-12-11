// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHorseFollow.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "botw/globals.h"
#include <cstring>

namespace uking::ai {

namespace {

struct HorseFollowLinkEntry {
    gptr<void> mMgr{};
    be<s32> mIndex{};
    u8 mFlag{};
    u8 mPad[3]{};
};
BOTW_CHECK_SIZE(HorseFollowLinkEntry, 0x0c);

struct HorseFollowActorRef {
    u8 mFlag0{};
    u8 mPad1[3]{};
    gptr<void> mActor{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(HorseFollowActorRef, 0x0c);

struct HorseFollowActorView {
    BOTW_PAD(0x00, 0x788);
    u8 mTargetLink788[0x0c]{};
};
BOTW_CHECK_OFFSET(HorseFollowActorView, mTargetLink788, 0x788);

u8 rawBoolByte(gptr<const be<bool>> ptr) {
    u8 v = 0u;
    std::memcpy(&v, rawPtr(ptr), 1);
    return v;
}

const sead::RuntimeTypeInfo::Interface* getHorseFollowTypeInfo() {
    auto& guard = botw::global_at<be<u32>, 0x1048b2b4u>();
    auto& info = botw::global_at<be<u32>, 0x1048b2b8u>();
    if (static_cast<u32>(guard) == 0u) {
        guard = 1u;
        info = 0x1010f688u;
    }
    return reinterpret_cast<const sead::RuntimeTypeInfo::Interface*>(&info);
}

} // namespace

void HorseFollow::loadParams_() {
    getStaticParam(&mDistanceSuccessEnd_s, "DistanceSuccessEnd");
    getStaticParam(&mDistanceMovingToward_s, "DistanceMovingToward");
    getStaticParam(&mDistanceRequestingPath_s, "DistanceRequestingPath");
    getStaticParam(&mDistanceGivingUp_s, "DistanceGivingUp");
    getStaticParam(&mDistanceThresholdCry_s, "DistanceThresholdCry");
    getStaticParam(&mDistanceCheckAvoidance_s, "DistanceCheckAvoidance");
    getStaticParam(&mTargetVelocitySuccessEnd_s, "TargetVelocitySuccessEnd");
    getStaticParam(&mUpdateTargetPosFrames_s, "UpdateTargetPosFrames");
    getStaticParam(&mUpdateTargetPosFramesNear_s, "UpdateTargetPosFramesNear");
    getStaticParam(&mSuccessEndDelays_s, "SuccessEndDelays");
    getStaticParam(&mSideDistance_s, "SideDistance");
    getStaticParam(&mTargetVelocityDistanceSec_s, "TargetVelocityDistanceSec");
    getStaticParam(&mIsAvoidNavMeshActor_s, "IsAvoidNavMeshActor");
    getStaticParam(&mIsTargetPosEqualToLeaderPos_s, "IsTargetPosEqualToLeaderPos");
    getStaticParam(&mCanIgnorePlayer_s, "CanIgnorePlayer");
    getStaticParam(&mSelfPositionOffsetLocal_s, "SelfPositionOffsetLocal");
    getDynamicParam(&mDistanceKept_d, "DistanceKept");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool HorseFollow::init_(sead::Heap* heap) { return true; }

void HorseFollow::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags7A = 0u;
    mAvoidHandle74 = -1;

    if (rawBoolByte(mIsAvoidNavMeshActor_s) == 0u) {
        if (void* nav = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44)) {
            botw::GuestLocal<HorseFollowActorRef> ref;
            ref->mFlag0 = 0u;
            ref->mActor = nullptr;
            ref->mFlag8 = 0u;

            auto* link = reinterpret_cast<HorseFollowLinkEntry*>(rawPtr(mTargetActor_d));
            if (static_cast<s32>(link->mIndex) != -1) {
                void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mMgr));
                void* targetRaw = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mMgr),
                                                         static_cast<s32>(link->mIndex),
                                                         static_cast<u32>(link->mFlag));
                if (targetRaw != nullptr) {
                    using ActorType =
                        sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1010f698u>;
                    void* target = dynamicCast<ActorType>(targetRaw, 0xe8u);
                    botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
                }
                if (lock != nullptr)
                    botw::abi::call<void>(0x030bb69cu, lock);
            } else {
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), static_cast<void*>(nullptr));
            }

            if (void* target = botw::abi::call<void*>(0x030e16f8u, ref.ptr()))
                mAvoidHandle74 = botw::abi::call<s32>(0x0347145cu, nav, target);
            botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2);
        }
    }

    using HorseType = sead::RuntimeTypeInfo::TypeNode<0x1048688cu, 0x104868f0u, 0x1010f6a8u>;
    if (void* horse = dynamicCast<HorseType>(rawPtr(mActor), 0xe8u)) {
        if (rawBoolByte(mCanIgnorePlayer_s) != 0u &&
            botw::abi::call<s32>(0x032e5fd4u, horse) == 0) {
            botw::abi::call<void>(0x032e5f88u, horse, 1);
            mFlags7A |= 2u;
        }
        auto* horseView = reinterpret_cast<HorseFollowActorView*>(horse);
        if (botw::abi::call<s32>(0x0378daccu, horseView->mTargetLink788, rawPtr(mTargetActor_d)) !=
            0) {
            mFlags7A |= 4u;
        }
    }

    const auto* selfType = getHorseFollowTypeInfo();
    if (vcallSelf<const sead::RuntimeTypeInfo::Interface*, 0x14u>(this) == selfType) {
        vcallSelf<void, 0x11cu>(this);
        if (vcallSelf<void*, 0xd4u>(this) == nullptr)
            aiChangeChildRaw(this, rodataStr<0x1010f6c4u>("Wander"), nullptr);
    }

    mFloat70 = 100000000.0f;
    mFloat6C = -1.0f;
    mFloat68 = 0.0f;
}

bool HorseFollow::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b2b4u, 0x1048b2b8u, 0x1010f688u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010f678u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010f668u>>(type);
}

BOTW_EXPORT(0x026b40f0, &HorseFollow::loadParams_);

BOTW_EXPORT(0x026b3778, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026b37cc, &HorseFollow::init_);
BOTW_EXPORT(0x026b37d4, &HorseFollow::enter_);
BOTW_EXPORT(0x026b63a0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026b63e8, &HorseFollow::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
