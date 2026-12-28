// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDownSwingAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct DownSwingAttackActorView {
    BOTW_PAD(0x00, 0x39c);
    gptr<void> mAiParam{};
};
BOTW_CHECK_OFFSET(DownSwingAttackActorView, mAiParam, 0x39c);

struct DownSwingDropParam {
    be<u32> u00{1u};
    be<u32> u04{0u};
    be<f32> f08{};
    be<f32> f0c{};
    be<s32> i10{-1};
    u8 b14{0u};
    u8 pad15[3]{};
    be<u32> u18{1u};
    be<u32> u1c{1u};
    be<u32> u20{0u};
    be<u32> u24{1u};
    u8 b28{0u};
    u8 pad29[3]{};
};
BOTW_CHECK_SIZE(DownSwingDropParam, 0x2c);

} // namespace

void DownSwingAttack::calc_() {
    void* actor = detail::ptrOf(mActor);
    if (botw::abi::call<u32>(0x029504f4u, actor) != 0u) {
        detail::setFailed(this);
        return;
    }

    const s32 weapon_idx = static_cast<s32>(*detail::ptrOf(mWeaponIdx_s));
    const f32 weapon_reach = botw::abi::call<f32>(0x02b6c000u, actor, weapon_idx);
    const f32 check_len = static_cast<f32>(*detail::ptrOf(mJustAvoidCheckLength_s)) + weapon_reach;
    const f32 check_angle = static_cast<f32>(*detail::ptrOf(mJustAvoidCheckAngle_s));
    botw::abi::call<void>(0x0294ffa8u, actor, 0u, check_len, check_len, check_angle);

    botw::abi::call<void>(0x02166ac8u, this);
    botw::abi::call<void>(0x02166b98u, this);

    const u32 state = static_cast<u32>(mState);
    if (state == 0u) {
        botw::GuestLocal<sead::SafeString> empty_str(sead::SafeString::fromGuestAddr(0x10263a00u));
        const u32 active = botw::abi::call<u32>(0x02953430u, actor, empty_str.ptr(), 0u, 0u);
        const f32 neg_one = detail::readGlobal<f32>(0x100338f8u);
        if (active != 0u) {
            botw::GuestLocal<be<u8>> is_special(
                detail::readBool(*detail::ptrOf(mIsSpecialAttack_s)) ? 1u : 0u);
            botw::abi::call<void>(
                0x0294d048u, actor, static_cast<s32>(*detail::ptrOf(mWeaponIdx_s)), 2u,
                empty_str.ptr(), is_special.ptr(), 1u, 1u, 0u, neg_one, neg_one, 1u);
            mFlagA1 = 1u;
        } else if (botw::abi::call<u32>(0x02953484u, actor, 0u, 0u, 0u) != 0u) {
            botw::GuestLocal<DownSwingDropParam> drop;
            drop->f08 = neg_one;
            drop->f0c = neg_one;
            botw::abi::call<void>(0x0294cbccu, actor,
                                  static_cast<s32>(*detail::ptrOf(mWeaponIdx_s)), drop.ptr());
        }

        if (botw::abi::call<u32>(0x02953354u, actor, 41u, 0u, 0u, 0u) != 0u) {
            mFlagA0 = 0u;
            botw::abi::call<void>(0x02166c58u, this);
        } else if (botw::abi::call<u32>(0x02953444u, actor, 41u, 0u, 0u, 0u) != 0u) {
            mFlagA0 = 1u;
            botw::abi::call<void>(0x0216701cu, this);
        } else if (mFlagA0 == 0u) {
            botw::abi::call<void>(0x02166c58u, this);
        } else {
            botw::abi::call<void>(0x0216701cu, this);
        }

        if (detail::readBool(*detail::ptrOf(mIsSpecialAttack_s)) && mFlagA1 != 0u &&
            mFlagA2 == 0u) {
            botw::GuestLocal<sead::Vector3f> hit_pos;
            if (botw::abi::call<u32>(0x02167078u, this, hit_pos.ptr()) != 0u) {
                botw::abi::call<void>(0x0216731cu, this, hit_pos.ptr());
            }
        }
        if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
            botw::abi::call<void>(0x02167450u, this);
        }
        return;
    }

    if (state == 1u) {
        botw::abi::call<void>(0x0216701cu, this);
        botw::abi::call<void>(0x037924b4u, &mTimer);
        if (!(static_cast<f32>(mTimer) > detail::readGlobal<f32>(0x100338dcu))) {
            botw::abi::call<void>(0x02167624u, this);
        }
        return;
    }

    if (state == 2u) {
        botw::abi::call<void>(0x0216701cu, this);
        if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
            detail::setFinished(this);
        }
    }
}

void DownSwingAttack::loadParams_() {
    if (!reinterpret_cast<const DownSwingAttackActorView*>(detail::ptrOf(mActor))->mAiParam)
        return;
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mStopSpeedRatio_s, "StopSpeedRatio");
    getStaticParam(&mStopRotSpeedRatio_s, "StopRotSpeedRatio");
    getStaticParam(&mJustAvoidCheckLength_s, "JustAvoidCheckLength");
    getStaticParam(&mJustAvoidCheckAngle_s, "JustAvoidCheckAngle");
    getStaticParam(&mLoopTime_s, "LoopTime");
    getStaticParam(&mLoopTimeRand_s, "LoopTimeRand");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mIsSpecialAttack_s, "IsSpecialAttack");
    getStaticParam(&mSpecialAttackRadius_s, "SpecialAttackRadius");
    getStaticParam(&mSpineControlOffsetY_s, "SpineControlOffsetY");
}

bool DownSwingAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f80u, 0x10487f7cu, 0x10033788u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10033750u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10033740u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10033730u>>(type);
}

BOTW_EXPORT(0x0216667c, &DownSwingAttack::loadParams_);
BOTW_EXPORT(0x02167674, &DownSwingAttack::calc_);
BOTW_EXPORT(0x02168034, &DownSwingAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
