// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordAfterImageMove.h"
#include "Game/Actor/messageHelpers.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

/// Content of the message that starts a move.
struct AfterImageMove {
    BOTW_PAD(0x00, 0x04);
    sead::Vector3f mTargetPos;
    BOTW_PAD(0x10, 0x04);
    be<u8> mFlags[4];
};
BOTW_CHECK_OFFSET(AfterImageMove, mFlags, 0x14);

} // namespace

namespace {

struct SiteBossSub398View {
    BOTW_PAD(0x00, 0x90);
    be<u32> mFlags90{};
};
BOTW_CHECK_OFFSET(SiteBossSub398View, mFlags90, 0x90);

struct SiteBossActorView {
    BOTW_PAD(0x00, 0x204);
    be<f32> mPosX{};
    BOTW_PAD(0x208, 0x0c);
    be<f32> mPosY{};
    BOTW_PAD(0x218, 0x0c);
    be<f32> mPosZ{};
    BOTW_PAD(0x228, 0x364 - 0x228);
    be<u32> mFlags364{};
    BOTW_PAD(0x368, 0x398 - 0x368);
    gptr<SiteBossSub398View> mSub398{};
};
BOTW_CHECK_OFFSET(SiteBossActorView, mPosX, 0x204);
BOTW_CHECK_OFFSET(SiteBossActorView, mPosY, 0x214);
BOTW_CHECK_OFFSET(SiteBossActorView, mPosZ, 0x224);
BOTW_CHECK_OFFSET(SiteBossActorView, mFlags364, 0x364);
BOTW_CHECK_OFFSET(SiteBossActorView, mSub398, 0x398);

} // namespace

void SiteBossSwordAfterImageMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlag40 = 0;
    mFlag41 = 1;
    mFlag42 = 0;
    const u32 pattern = static_cast<u32>(static_cast<s32>(*mPatternID_m));
    if (pattern <= 1u || pattern == 5u || pattern == 6u || pattern == 10u) {
        detail::setFinished(this);
        return;
    }
    auto* actor = reinterpret_cast<SiteBossActorView*>(detail::ptrOf(mActor));
    actor->mFlags364 = static_cast<u32>(actor->mFlags364) | 0x20u;
    auto* sub = detail::ptrOf(actor->mSub398);
    sub->mFlags90 = static_cast<u32>(sub->mFlags90) & ~0x00080000u;
    mElapsedFrame = detail::readGlobal<f32>(0x100a46dcu);
    const f32 move_frame =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(*detail::ptrOf(mMoveFrame_s))));
    mTotalFrame = move_frame;
    mRemainFrame = move_frame;
    mStartPosX = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->mPosX)));
    mStartPosY = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->mPosY)));
    mStartPosZ = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->mPosZ)));
}

bool SiteBossSwordAfterImageMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a7c0u, 0x1048a7c4u, 0x100a4698u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a4688u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a4678u>>(type);
}

void SiteBossSwordAfterImageMove::loadParams_() {
    getStaticParam(&mMoveFrame_s, "MoveFrame");
    getMapUnitParam(&mPatternID_m, "PatternID");
    getAITreeVariable(&mSiteBossSwordAfterImageUnit_a, "SiteBossSwordAfterImageUnit");
}

bool SiteBossSwordAfterImageMove::handleMessage_(const ksys::Message* message) {
    constexpr u32 kMessageStartMove = 0x0800004du;
    constexpr s32 kGetUserData = 0x2c;
    constexpr s32 kGetPriority = 0x34;
    constexpr f32 kReceiveFrames = 5.0f;
    if (message == nullptr || detail::vcallAt<s32>(message, 0x00, kGetPriority) != -1 ||
        actor::getMessageType(message) != kMessageStartMove ||
        detail::vcallAt<void*>(message, 0x00, kGetUserData) == nullptr) {
        return false;
    }
    const auto* move = detail::vcallAt<const AfterImageMove*>(message, 0x00, kGetUserData);
    if (move == nullptr)
        return false;
    mTargetPos = move->mTargetPos;
    mElapsedFrame = -1.0f;
    mIsMoveRequested = 1;
    mRemainFrame = kReceiveFrames;
    mTotalFrame = kReceiveFrames;
    mFlag40 = 1;
    mFlag41 = move->mFlags[0];
    mFlag42 = move->mFlags[1];
    mFlag48 = move->mFlags[2];
    mFlag49 = move->mFlags[3];
    return true;
}

BOTW_EXPORT(0x023da2f8, &SiteBossSwordAfterImageMove::enter_);
BOTW_EXPORT(0x023da8a4, &SiteBossSwordAfterImageMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023da604, &SiteBossSwordAfterImageMove::loadParams_);
BOTW_EXPORT(0x023da698, &SiteBossSwordAfterImageMove::handleMessage_);

} // namespace uking::action
