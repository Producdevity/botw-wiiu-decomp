// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossActorGiantRoot.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiPriestBossActorNormalMode.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

constexpr u32 kGiantRootBaseInit = 0x0280c420u;
constexpr u32 kAllocHeap = 0x0308e5c8u;
constexpr u32 kActionChoicePoolCtor = 0x02b61c18u;
constexpr u32 kActionChoicePoolAlloc = 0x02b61d8cu;
constexpr u32 kGiantRootAllocTag = 0x1013a858u;
constexpr u32 kActionChoicePoolSize = 0x20u;
constexpr ActionChoiceVtbls kGiantRootVtbls{0x1013a97cu, 0x1013a964u, 0x1013a994u};
constexpr s32 kGiantActionChoiceCapacity = 11;
constexpr s32 kGiantActionChoiceCount = 9;
constexpr u16 kGiantFirstRateVtableSlot = 37;

struct GiantPoolCapacityArg {
    be<s32> baseIndex{};
    be<s32> capacity{};
};
BOTW_CHECK_SIZE(GiantPoolCapacityArg, 0x08);

using EnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x1013a954u>;

struct ActorRefLocal {
    u8 flag0{};
    u8 pad1[3]{};
    be<u32> ptr4{};
    u8 flag8{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(ActorRefLocal, 0x0c);

struct EnemyGiantView {
    BOTW_PAD(0x00, 0x840);
    u8 targetSlot[0x70]{};
    be<s32> mode{};
};
BOTW_CHECK_OFFSET(EnemyGiantView, targetSlot, 0x840);
BOTW_CHECK_OFFSET(EnemyGiantView, mode, 0x8b0);

} // namespace

bool PriestBossActorGiantRoot::init_(sead::Heap* heap) {
    if (botw::abi::call<u32>(kGiantRootBaseInit, this, heap) == 0u)
        return false;

    void* pool_mem =
        botw::abi::call<void*>(kAllocHeap, kActionChoicePoolSize, heap, kGiantRootAllocTag);
    ActionChoicePool* pool =
        pool_mem != nullptr ? botw::abi::call<ActionChoicePool*>(kActionChoicePoolCtor, pool_mem)
                            : nullptr;
    mActionChoices = pool;
    if (pool == nullptr)
        return false;

    botw::GuestLocal<GiantPoolCapacityArg> cap;
    cap->baseIndex = 0;
    cap->capacity = kGiantActionChoiceCapacity;
    if (botw::abi::call<u32>(kActionChoicePoolAlloc, pool, cap.ptr(), heap) == 0u)
        return false;

    for (s32 action_id = 0; action_id < kGiantActionChoiceCount; ++action_id) {
        registerActionChoiceNode(rawPtr(mActionChoices), this, action_id,
                                 static_cast<u16>(kGiantFirstRateVtableSlot + action_id),
                                 kGiantRootVtbls);
    }
    return true;
}

void PriestBossActorGiantRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0280c424u, this, params);
    const u8 isFree = *reinterpret_cast<const u8*>(rawPtr(mIsFreeMoving_s));
    botw::abi::call<void>(0x02b50a38u, static_cast<u32>(isFree), rawPtr(mActor));

    botw::GuestLocal<ActorRefLocal> targetRef;
    targetRef->flag8 = 0;
    targetRef->ptr4 = 0;
    targetRef->flag0 = 0;
    botw::abi::call<void>(0x02d41c94u, targetRef.ptr());

    if (auto* enemy =
            reinterpret_cast<EnemyGiantView*>(dynamicCast<EnemyTypeNode>(rawPtr(mActor), 0xe8u))) {
        void* argB = botw::abi::call<void*>(0x02b62ba8u);
        void* argC = botw::abi::call<void*>(0x030e3a9cu, targetRef.ptr());
        void* argD = botw::abi::call<void*>(0x030e3b74u, targetRef.ptr());
        botw::abi::call<void>(0x024984f8u, enemy->targetSlot, argB, argC, argD);
        enemy->mode = 5;
    }

    *rawPtr(mIsActive_a) = true;
    auto* facePos = rawPtr(mFacePos_a);
    const auto* pos = botw::abi::call<const sead::Vector3f*>(0x0294e940u, rawPtr(mActor));
    facePos->x = pos->x;
    facePos->y = pos->y;
    facePos->z = pos->z;
    *rawPtr(mKeepDistFromGround_a) = -1.0f;

    if (static_cast<s32>(mState) == 7) {
        mTimerB = 900.0f;
        mTimerA = 900.0f;
    }

    botw::GuestLocal<be<s32>> nextArg;
    if (vcallSelf<u32, 0x114u>(this) != 0) {
        mState = 9;
        *nextArg = 9;
        botw::abi::call<void>(0x02802944u, this, nextArg.ptr());
    } else {
        mState = 1;
        const s32 subState = vcallSelf<s32, 0x174u>(this);
        mNextState = subState;
        if (subState == 7) {
            mState = 2;
            *nextArg = 2;
            botw::abi::call<void>(0x02802944u, this, nextArg.ptr());
        } else {
            botw::abi::call<void>(0x0280292cu, this, rawPtr(mDestinationPos_a));
            *nextArg = mState;
            botw::abi::call<void>(0x02802944u, this, nextArg.ptr());
        }
    }

    botw::abi::call<void>(0x031f9d70u, targetRef.ptr(), 2);
}

void PriestBossActorGiantRoot::loadParams_() {
    botw::abi::call<void>(0x0280c430u, this); // base::loadParams_
    getStaticParam(&mFreqIronBallAttack_s, "FreqIronBallAttack");
    getStaticParam(&mFreqBigEarthReleaseAttack_s, "FreqBigEarthReleaseAttack");
    getStaticParam(&mFreqEyeBeamAttack_s, "FreqEyeBeamAttack");
    getStaticParam(&mFreqStageRotation_s, "FreqStageRotation");
    getStaticParam(&mFloatDistFromPlayer_s, "FloatDistFromPlayer");
    getStaticParam(&mIsFreeMoving_s, "IsFreeMoving");
    getAITreeVariable(&mKeepDistFromGround_a, "KeepDistFromGround");
    getAITreeVariable(&mIsActive_a, "IsActive");
    getAITreeVariable(&mIsArrivedAtDestination_a, "IsArrivedAtDestination");
    getAITreeVariable(&mDestinationPos_a, "DestinationPos");
    getAITreeVariable(&mFacePos_a, "FacePos");
}

BOTW_EXPORT(0x0280320c, &PriestBossActorGiantRoot::init_);
BOTW_EXPORT(0x028045bc, &PriestBossActorGiantRoot::enter_);
BOTW_EXPORT(0x02804a60, &PriestBossActorGiantRoot::loadParams_);

BOTW_EXPORT(0x0280195c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0280c3ccu>);
BOTW_EXPORT(0x0280541c, &aiHandlePendingChildChange);

} // namespace uking::ai
