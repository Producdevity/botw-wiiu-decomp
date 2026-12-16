// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossLswordFirstCreateFBall.h"

#include "Game/Actor/Action/actionCommon.h"
#include "math/seadVector.h"

namespace uking::action {

namespace {

struct FBallSubF04View {
    BOTW_PAD(0x00, 0x04);
    be<u8> mActive{};
    BOTW_PAD(0x05, 0x03);
    be<f32> mField08{};
    be<f32> mField0c{};
    gptr<char> mNameTop{};
    BOTW_PAD(0x14, 0x04);
    be<s32> mNameBufSize{};
    BOTW_PAD(0x1c, 0x5c - 0x1c);
    be<s32> mAttackPower{};
    be<f32> mTimer{};
    be<f32> mField64{};
    be<f32> mScale1{};
    be<f32> mScale2{};
    be<s32> mMinDamage{};
    sead::Vector3f mBindOffset{};
    be<u32> mField80{};
    BOTW_PAD(0x84, 0x04);
    be<u32> mReadyMask{};
};
BOTW_CHECK_OFFSET(FBallSubF04View, mActive, 0x04);
BOTW_CHECK_OFFSET(FBallSubF04View, mNameTop, 0x10);
BOTW_CHECK_OFFSET(FBallSubF04View, mNameBufSize, 0x18);
BOTW_CHECK_OFFSET(FBallSubF04View, mAttackPower, 0x5c);
BOTW_CHECK_OFFSET(FBallSubF04View, mBindOffset, 0x74);
BOTW_CHECK_OFFSET(FBallSubF04View, mField80, 0x80);
BOTW_CHECK_OFFSET(FBallSubF04View, mReadyMask, 0x88);

struct FBallActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0xedc - 0x398);
    be<s32> mPhase{};
    BOTW_PAD(0xee0, 0xf04 - 0xee0);
    FBallSubF04View mSubF04{};
};
BOTW_CHECK_OFFSET(FBallActorView, mSub394, 0x394);
BOTW_CHECK_OFFSET(FBallActorView, mPhase, 0xedc);
BOTW_CHECK_OFFSET(FBallActorView, mSubF04, 0xf04);

struct FBallPair {
    be<u32> mWord0{};
    be<u32> mWord4{};
};
BOTW_CHECK_SIZE(FBallPair, 0x08);

bool checkFBallEvent(FBallActorView* actor) {
    const auto* src_pair = detail::globalPtr<const FBallPair>(0x100a1fd4u);
    botw::GuestLocal<FBallPair> pair{};
    pair->mWord0 = static_cast<u32>(src_pair->mWord0);
    pair->mWord4 = static_cast<u32>(src_pair->mWord4);
    return botw::abi::call<u32>(0x0370f324u, detail::ptrOf(actor->mSub394), 22u, 0u, 0u, 0u,
                                pair.ptr(), 1u) != 0u;
}

} // namespace

void SiteBossLswordFirstCreateFBall::calc_() {
    if (detail::readGlobal<u32>(0x10487aa4u) == 0u) {
        detail::writeGlobal<u32>(0x10487aa4u, 1u);
        detail::writeGlobal<u32>(0x10487aa0u, 0x100a204cu);
    }

    auto* actor = reinterpret_cast<FBallActorView*>(detail::ptrOf(mActor));
    if (actor != nullptr &&
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x10487aa0u)) != 0u) {
        const s32 create_num = static_cast<s32>(*detail::ptrOf(mCreateNum_s));
        bool all_ready = true;
        if (create_num != 0) {
            const u32 mask = static_cast<u32>(actor->mSubF04.mReadyMask);
            for (u32 i = 0; i < static_cast<u32>(create_num); ++i) {
                if ((mask & (1u << i)) == 0u) {
                    all_ready = false;
                    break;
                }
            }
        }
        if (all_ready) {
            mAllReady = 1;
            if (!checkFBallEvent(reinterpret_cast<FBallActorView*>(detail::ptrOf(mActor))))
                detail::setFinished(this);
            botw::abi::call<void>(0x037924b4u, &mTimer0);
            if (!(static_cast<f32>(mTimer0) > detail::readGlobal<f32>(0x100a2070u)))
                detail::setFinished(this);
            return;
        }
    }

    if (static_cast<u8>(mAllReady) != 0 &&
        !checkFBallEvent(reinterpret_cast<FBallActorView*>(detail::ptrOf(mActor)))) {
        detail::setFinished(this);
    }

    botw::abi::call<void>(0x037924b4u, &mTimer0);
    if (!(static_cast<f32>(mTimer0) > detail::readGlobal<f32>(0x100a2070u)))
        detail::setFinished(this);
}

void SiteBossLswordFirstCreateFBall::loadParams_() {
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mCreateNum_s, "CreateNum");
    getStaticParam(&mAddAttackPower_s, "AddAttackPower");
    getStaticParam(&mFireBallScale_s, "FireBallScale");
    getStaticParam(&mThrowActorName_s, "ThrowActorName");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mBindPosOffset_s, "BindPosOffset");
}

bool SiteBossLswordFirstCreateFBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a71cu, 0x1048a720u, 0x100a1ffcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a1fecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a1fdcu>>(type);
}

BOTW_EXPORT(0x023c95a0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023c98dc, &SiteBossLswordFirstCreateFBall::calc_);
BOTW_EXPORT(0x023c9a90, &SiteBossLswordFirstCreateFBall::loadParams_);
BOTW_EXPORT(0x023c9e8c, &SiteBossLswordFirstCreateFBall::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
