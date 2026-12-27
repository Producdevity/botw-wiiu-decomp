// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossSpearAttackRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct SiteBossSpearActorView {
    BOTW_PAD(0x00, 0xedc);
    be<u32> mStateEdc{};
    BOTW_PAD(0xee0, 0x20);
    be<u32> mFlagsF00{};
    BOTW_PAD(0xf04, 0x9cc);
    sead::Vector3f mPos18d0{};
};
BOTW_CHECK_OFFSET(SiteBossSpearActorView, mStateEdc, 0xedc);
BOTW_CHECK_OFFSET(SiteBossSpearActorView, mFlagsF00, 0xf00);
BOTW_CHECK_OFFSET(SiteBossSpearActorView, mPos18d0, 0x18d0);

} // namespace

void SiteBossSpearAttackRoot::calc_() {
    botw::GuestLocal<sead::Vector3f> actor_pos;
    botw::abi::call<void>(0x0379864cu, detail::ptrOf(mActor), actor_pos.ptr());

    void* cur_actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> forward_vec;
    detail::writeField<u32>(forward_vec.ptr(), 0x0, detail::readField<u32>(cur_actor, 0x204));
    detail::writeField<u32>(forward_vec.ptr(), 0x4, detail::readField<u32>(cur_actor, 0x214));
    detail::writeField<u32>(forward_vec.ptr(), 0x8, detail::readField<u32>(cur_actor, 0x224));
    botw::abi::call<void>(0x03c6fd44u, forward_vec.ptr(), actor_pos.ptr());

    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    if (!child)
        return;

    botw::GuestLocal<sead::Vector3f> target_pos;
    callVirtual<void>(0x114u, target_pos.ptr());

    botw::GuestLocal<sead::SafeString> key_target_pos(sead::SafeString::fromGuestAddr(0x10159490u));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter_pmf;
    setter_pmf->delta = 0;
    setter_pmf->index = -1;
    setter_pmf->fn_or_vptr_off = 0x028d2708u;
    child->setDynamicParamImpl<0x028d2a58u>(target_pos.ptr(), key_target_pos.ptr(),
                                            setter_pmf.ptr());

    botw::GuestLocal<sead::SafeString> key_first(sead::SafeString::fromGuestAddr(0x10159468u));
    if (botw::abi::call<u32>(0x037b82e8u, this, key_first.ptr()) != 0u) {
        if (botw::abi::call<u32>(0x028d17d0u, this) != 0u) {
            botw::abi::call<void>(0x028d0b2cu, this, target_pos.ptr());
            return;
        }
        if (botw::abi::call<u32>(0x028d129cu, this) != 0u &&
            botw::abi::call<u32>(0x02488020u) != 0u) {
            botw::abi::call<void>(0x028d0c9cu, this, target_pos.ptr());
            return;
        }
    }

    if (void* sub = botw::abi::call<void*>(0x02b62bc8u, detail::ptrOf(mActor))) {
        if (detail::vcallAt<s32>(sub, 0x1c, 0x24) > 0) {
            mCounter78 = static_cast<s32>(mCounter78) + 1;
        }
    }

    if (child->callVirtual<u32>(0x2cu) == 0u && child->callVirtual<u32>(0x24u) == 0u)
        return;

    botw::GuestLocal<sead::SafeString> key_first_done(sead::SafeString::fromGuestAddr(0x10159468u));
    if (botw::abi::call<u32>(0x037b82e8u, this, key_first_done.ptr()) != 0u) {
        if (child->callVirtual<u32>(0x24u) != 0u) {
            setFailed();
            return;
        }
        auto* boss =
            action::dynamicCastActor<SiteBossSpearActorView, 0x10487aa4u, 0x10487aa0u, 0x101592b8u>(
                detail::ptrOf(mActor));
        if (boss && ((static_cast<u32>(boss->mFlagsF00) >> 13) & 1u) != 0u) {
            botw::abi::call<void>(0x028d073cu, this);
            return;
        }
        if (botw::abi::call<u32>(0x028d08b0u, this) == 0u &&
            botw::abi::call<u32>(0x028d0c2cu, this) != 0u) {
            botw::abi::call<void>(0x028cfdecu, this, target_pos.ptr());
            return;
        }
        if (botw::abi::call<u32>(0x028d13a0u, this, 0u) != 0u)
            return;
        setFinished();
        return;
    }

    botw::GuestLocal<sead::SafeString> key_second(sead::SafeString::fromGuestAddr(0x10159470u));
    if (botw::abi::call<u32>(0x037b82e8u, this, key_second.ptr()) != 0u) {
        botw::abi::call<void>(0x028d073cu, this);
        return;
    }

    botw::GuestLocal<sead::SafeString> key_third(sead::SafeString::fromGuestAddr(0x10159480u));
    if (botw::abi::call<u32>(0x037b82e8u, this, key_third.ptr()) != 0u) {
        if (auto* boss = action::dynamicCastActor<SiteBossSpearActorView, 0x10487aa4u, 0x10487aa0u,
                                                  0x101592b8u>(detail::ptrOf(mActor))) {
            const u32 old_flags = static_cast<u32>(boss->mFlagsF00);
            u32 new_flags = old_flags & 0xfffbbfffu;
            boss->mFlagsF00 = new_flags;
            if (((old_flags >> 20) & 1u) != 0u) {
                if (void* sub3a0 = detail::readPtr(detail::ptrOf(mActor), 0x3a0)) {
                    botw::abi::call<void>(0x034c44a4u, sub3a0,
                                          detail::readField<u32>(sub3a0, 0xd0));
                    new_flags = static_cast<u32>(boss->mFlagsF00);
                }
            }
            if (((new_flags >> 13) & 1u) != 0u) {
                botw::abi::call<void>(0x028d073cu, this);
                return;
            }
        }
        if (botw::abi::call<u32>(0x028d13a0u, this, 1u) == 0u) {
            botw::abi::call<void>(0x028cfc98u, this, target_pos.ptr());
        }
        return;
    }

    if (mFlag73 != 0u) {
        mFlag73 = 0u;
        botw::abi::call<void>(0x028d18d0u, this);
        botw::abi::call<void>(0x028cfdecu, this, target_pos.ptr());
        return;
    }

    if (auto* boss =
            action::dynamicCastActor<SiteBossSpearActorView, 0x10487aa4u, 0x10487aa0u, 0x101592b8u>(
                detail::ptrOf(mActor))) {
        if (((static_cast<u32>(boss->mFlagsF00) >> 13) & 1u) != 0u) {
            botw::abi::call<void>(0x028cfdecu, this, target_pos.ptr());
            return;
        }
    }

    botw::GuestLocal<sead::Vector3f> pos_src;
    u32 hit = 0u;
    if (auto* boss =
            action::dynamicCastActor<SiteBossSpearActorView, 0x10487aa4u, 0x10487aa0u, 0x101592b8u>(
                detail::ptrOf(mActor))) {
        detail::writeField<u32>(pos_src.ptr(), 0x0, detail::readField<u32>(boss, 0x18d0));
        detail::writeField<u32>(pos_src.ptr(), 0x4, detail::readField<u32>(boss, 0x18d4));
        detail::writeField<u32>(pos_src.ptr(), 0x8, detail::readField<u32>(boss, 0x18d8));
        const u32 flag_arg = ((static_cast<u32>(boss->mStateEdc) - 4u) < 4u) ? 1u : 0u;
        hit = botw::abi::call<u32>(0x02486054u, detail::ptrOf(mActor), pos_src.ptr(),
                                   target_pos.ptr(), detail::ptrOf(mChaseDist_s),
                                   detail::ptrOf(mChaseDistOffset_s), flag_arg);
    } else {
        botw::abi::call<void>(0x0379864cu, detail::ptrOf(mActor), pos_src.ptr());
        hit = botw::abi::call<u32>(0x02486054u, detail::ptrOf(mActor), pos_src.ptr(),
                                   target_pos.ptr(), detail::ptrOf(mChaseDist_s),
                                   detail::ptrOf(mChaseDistOffset_s), 0u);
    }

    if (hit != 0u) {
        setFinished();
        return;
    }
    setFailed();
}

void SiteBossSpearAttackRoot::loadParams_() {
    getStaticParam(&mThrowSpearRate_s, "ThrowSpearRate");
    getStaticParam(&mBeamRate_s, "BeamRate");
    getStaticParam(&mIceBulletRate_s, "IceBulletRate");
    getStaticParam(&mSweepRateAtFar_s, "SweepRateAtFar");
    getStaticParam(&mSweepRateAtNear_s, "SweepRateAtNear");
    getStaticParam(&mReturnWaitCount_s, "ReturnWaitCount");
    getStaticParam(&mBeamPatternChangeHP_s, "BeamPatternChangeHP");
    getStaticParam(&mFarDistanceAttackRange_s, "FarDistanceAttackRange");
    getStaticParam(&mNearDistanceAttackRange_s, "NearDistanceAttackRange");
    getStaticParam(&mVerticalAttackRange_s, "VerticalAttackRange");
    getStaticParam(&mOnIceBlockHeight_s, "OnIceBlockHeight");
    getStaticParam(&mIsBowAimedCounterOn_s, "IsBowAimedCounterOn");
    getStaticParam(&mIsIceBulletOn_s, "IsIceBulletOn");
    getStaticParam(&mWarpAnchorFirstSuffix_s, "WarpAnchorFirstSuffix");
    getStaticParam(&mWarpAnchorAfterSuffix_s, "WarpAnchorAfterSuffix");
    getStaticParam(&mChaseDist_s, "ChaseDist");
    getStaticParam(&mChaseDistOffset_s, "ChaseDistOffset");
    getDynamicParam(&mIsAttackPatternFixed_d, "IsAttackPatternFixed");
}

bool SiteBossSpearAttackRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db64u, 0x1048db60u, 0x10159258u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10159248u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10159238u>>(type);
}

BOTW_EXPORT(0x028d1958, &SiteBossSpearAttackRoot::calc_);
BOTW_EXPORT(0x028d2044, &SiteBossSpearAttackRoot::loadParams_);

BOTW_EXPORT(0x028d2ba4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028d2bec, &SiteBossSpearAttackRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
