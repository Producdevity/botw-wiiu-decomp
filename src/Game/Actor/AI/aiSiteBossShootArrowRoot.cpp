// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossShootArrowRoot.h"

#include <cstring>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

using SiteBossShootArrowTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x10158480u>;

} // namespace

bool SiteBossShootArrowRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db54u, 0x1048db50u, 0x10158430u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10158420u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10158410u>>(type);
}

void SiteBossShootArrowRoot::calc_() {
    void* actor = rawPtr(mActor);
    void* boss = dynamicCast<SiteBossShootArrowTypeNode>(actor, 0xe8u);
    if (boss == nullptr) {
        return;
    }

    detail::writeField<u32>(boss, 0xf00, detail::readField<u32>(boss, 0xf00) & ~8u);

    botw::GuestLocal<sead::Vector3f> target_pos{};
    const void* target_src = rawPtr(mTargetPos_d);
    detail::writeField<u32>(target_pos.ptr(), 0x00, detail::readField<u32>(target_src, 0x00));
    detail::writeField<u32>(target_pos.ptr(), 0x04, detail::readField<u32>(target_src, 0x04));
    detail::writeField<u32>(target_pos.ptr(), 0x08, detail::readField<u32>(target_src, 0x08));
    botw::abi::call<void>(0x02950624u, actor, target_pos.ptr());

    auto* child = vcallGetCurrentChild();
    if (child == nullptr) {
        return;
    }

    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10158650u));
        botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x028ca2a8u});
        child->setDynamicParamImpl<0x028ca7dcu>(target_pos.ptr(), key.ptr(), pmf.ptr());
    }

    botw::GuestLocal<be<bool>> is_cancel{};
    detail::writeField<u8>(is_cancel.ptr(), 0x00,
                           detail::readField<u8>(rawPtr(mIsCancelAttack_d), 0x00));
    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10158668u));
        botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x028ca310u});
        child->setDynamicParamImpl<0x028ca928u>(is_cancel.ptr(), key.ptr(), pmf.ptr());
    }

    if (!aiIsChildFinished(child) && !aiIsChildFailed(child)) {
        botw::GuestLocal<sead::SafeString> key_640(sead::SafeString::fromGuestAddr(0x10158640u));
        if (botw::abi::call<bool>(kAiIsCurrentChild, this, key_640.ptr())) {
            botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x8c));
            if (detail::readField<f32>(this, 0x8c) <= detail::readGlobal<f32>(0x10158630u)) {
                const u32 avoid_count = detail::readField<u32>(boss, 0xed8);
                const s32 avoid_max = detail::readField<s32>(rawPtr(mAvoidCountMax_s), 0x00);
                const f32 life_rate = detail::readField<f32>(rawPtr(mAvoidLifeRate_s), 0x00);
                if (botw::abi::call<u32>(0x024880a8u, actor, avoid_count, avoid_max, life_rate) !=
                        0u &&
                    botw::abi::call<u32>(0x024884e8u, boss, detail::readGlobal<f32>(0x10158634u)) ==
                        0u &&
                    botw::abi::call<u32>(0x024884e8u, boss, detail::readGlobal<f32>(0x10158638u)) !=
                        0u) {
                    botw::GuestLocal<u8> out_flag{};
                    *out_flag = 0u;
                    const f32 avoid_angle = detail::readField<f32>(rawPtr(mAvoidAngle_s), 0x00);
                    if (botw::abi::call<u32>(0x02488150u, out_flag.ptr(), actor,
                                             detail::fieldPtr(this, 0xa4), avoid_angle,
                                             detail::readGlobal<f32>(0x1015863cu)) != 0u) {
                        botw::abi::call<void>(0x028c8e5cu, this, static_cast<u32>(*out_flag));
                    }
                }
            }
        }
        return;
    }

    botw::GuestLocal<sead::SafeString> key_678(sead::SafeString::fromGuestAddr(0x10158678u));
    if (botw::abi::call<bool>(kAiIsCurrentChild, this, key_678.ptr())) {
        botw::abi::call<void>(0x028c7d44u, this, 0u);
        detail::writeField<s32>(this, 0x98, detail::readField<s32>(this, 0x98) + 1);
        return;
    }

    botw::GuestLocal<sead::SafeString> key_640(sead::SafeString::fromGuestAddr(0x10158640u));
    if (botw::abi::call<bool>(kAiIsCurrentChild, this, key_640.ptr())) {
        setFinished();
        return;
    }

    botw::GuestLocal<sead::SafeString> key_648(sead::SafeString::fromGuestAddr(0x10158648u));
    if (botw::abi::call<bool>(kAiIsCurrentChild, this, key_648.ptr())) {
        auto* cur_child = vcallGetCurrentChild();
        botw::GuestLocal<sead::SafeString> key_65c(sead::SafeString::fromGuestAddr(0x1015865cu));
        botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x028ca2a8u});
        cur_child->setDynamicParamImpl<0x028ca7dcu>(target_pos.ptr(), key_65c.ptr(), pmf.ptr());

        detail::writeField<s32>(boss, 0xed8, detail::readField<s32>(boss, 0xed8) + 1);

        const f32 wait_rand = detail::readField<f32>(rawPtr(mAvoidWaitCountRand_s), 0x00);
        const f32 wait_base = detail::readField<f32>(rawPtr(mAvoidWaitCount_s), 0x00);
        const u32 rand_u32 = globalRandom()->getU32();
        const u32 rand_bits = (rand_u32 >> 9u) | 0x3f800000u;
        f32 rand_unit{};
        std::memcpy(&rand_unit, &rand_bits, sizeof(rand_unit));
        const f32 wait_frames =
            (rand_unit - detail::readGlobal<f32>(0x1015849cu)) * wait_rand + wait_base;

        detail::writeField<u32>(this, 0x94, detail::readGlobal<u32>(0x101585c8u));
        detail::writeField<f32>(this, 0x8c, wait_frames);
        detail::writeField<f32>(this, 0x90, wait_frames);
        botw::abi::call<void>(0x028c7c64u, this, 0u);
        return;
    }

    mNoWaitWarpAttackKey_s.callAssureTermination();
    botw::GuestLocal<sead::SafeString> no_wait_key(mNoWaitWarpAttackKey_s.cstr());
    if (botw::abi::call<bool>(kAiIsCurrentChild, this, no_wait_key.ptr())) {
        setFinished();
        return;
    }

    botw::abi::call<void>(0x028c7c64u, this, 1u);
}

void SiteBossShootArrowRoot::leave_() {}

void SiteBossShootArrowRoot::loadParams_() {
    getStaticParam(&mChildDeviceMax_s, "ChildDeviceMax");
    getStaticParam(&mChildDeviceSupplyNum_s, "ChildDeviceSupplyNum");
    getStaticParam(&mChildDeviceSupplyInterval_s, "ChildDeviceSupplyInterval");
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mArrowRainBaseDamage_s, "ArrowRainBaseDamage");
    getStaticParam(&mArrowRainAddDamage_s, "ArrowRainAddDamage");
    getStaticParam(&mAvoidCountMax_s, "AvoidCountMax");
    getStaticParam(&mSeqAvoidRate_s, "SeqAvoidRate");
    getStaticParam(&mUpDownAvoidRate_s, "UpDownAvoidRate");
    getStaticParam(&mPatternShiftFirstLifeRate_s, "PatternShiftFirstLifeRate");
    getStaticParam(&mPatternShiftSecondLifeRate_s, "PatternShiftSecondLifeRate");
    getStaticParam(&mPatternShiftThirdLifeRate_s, "PatternShiftThirdLifeRate");
    getStaticParam(&mCancelCreateTornadoHeight_s, "CancelCreateTornadoHeight");
    getStaticParam(&mAvoidAngle_s, "AvoidAngle");
    getStaticParam(&mAvoidLifeRate_s, "AvoidLifeRate");
    getStaticParam(&mAvoidDist_s, "AvoidDist");
    getStaticParam(&mAvoidDistRand_s, "AvoidDistRand");
    getStaticParam(&mAvoidWaitCount_s, "AvoidWaitCount");
    getStaticParam(&mAvoidWaitCountRand_s, "AvoidWaitCountRand");
    getStaticParam(&mTornadoCreateHeight_s, "TornadoCreateHeight");
    getStaticParam(&mNoWaitWarpAttackKey_s, "NoWaitWarpAttackKey");
    getStaticParam(&mChaseDist_s, "ChaseDist");
    getStaticParam(&mChaseDistOffset_s, "ChaseDistOffset");
    getDynamicParam(&mIsAttackPatternFixed_d, "IsAttackPatternFixed");
    getDynamicParam(&mIsCancelAttack_d, "IsCancelAttack");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x028caabc, &SiteBossShootArrowRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028c92a0, &SiteBossShootArrowRoot::calc_);
BOTW_EXPORT(0x028c9978, &SiteBossShootArrowRoot::leave_);
BOTW_EXPORT(0x028c997c, &SiteBossShootArrowRoot::loadParams_);

} // namespace uking::ai
