// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLadderDownStart.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"
#include <math/seadVector.h>

namespace uking::action {

namespace {

struct PlayerLadderDownStartActorView {
    BOTW_PAD(0x00, 0x8dc);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    BOTW_PAD(0x8e4, 0x954);
    sead::Vector3f mPos1238{};
    BOTW_PAD(0x1244, 0x64);
    be<u8> mFlag12a8{};
    BOTW_PAD(0x12a9, 0x1f);
    sead::Vector3f mTargetPos12c8{};
    sead::Vector3f mSavedPos12d4{};
    BOTW_PAD(0x12e0, 0x3b4);
    be<u32> mAngle1694{};
    BOTW_PAD(0x1698, 0x18);
    be<u32> mAngle16b0{};
    BOTW_PAD(0x16b4, 0x648);
    sead::Vector3f mPos1cfc{};
};
BOTW_CHECK_OFFSET(PlayerLadderDownStartActorView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(PlayerLadderDownStartActorView, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(PlayerLadderDownStartActorView, mPos1238, 0x1238);
BOTW_CHECK_OFFSET(PlayerLadderDownStartActorView, mFlag12a8, 0x12a8);
BOTW_CHECK_OFFSET(PlayerLadderDownStartActorView, mTargetPos12c8, 0x12c8);
BOTW_CHECK_OFFSET(PlayerLadderDownStartActorView, mSavedPos12d4, 0x12d4);
BOTW_CHECK_OFFSET(PlayerLadderDownStartActorView, mAngle1694, 0x1694);
BOTW_CHECK_OFFSET(PlayerLadderDownStartActorView, mAngle16b0, 0x16b0);
BOTW_CHECK_OFFSET(PlayerLadderDownStartActorView, mPos1cfc, 0x1cfc);

} // namespace

void PlayerLadderDownStart::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* p = reinterpret_cast<PlayerLadderDownStartActorView*>(detail::ptrOf(mActor));
    p->mFlags8e0 = static_cast<u32>(p->mFlags8e0) | 0x00200200u;
    p->mFlags8dc = static_cast<u32>(p->mFlags8dc) | 0x00000010u;
    botw::abi::call<void>(0x02d69d08u, p);
    botw::abi::call<void>(0x02d4ad40u, p, detail::globalPtr(0x101d2378u), 1u, -1.0f);
    p->mFlag12a8 = 0;
    p->mSavedPos12d4.x = static_cast<f32>(static_cast<f64>(static_cast<f32>(p->mPos1238.x)));
    p->mSavedPos12d4.y = static_cast<f32>(static_cast<f64>(static_cast<f32>(p->mPos1238.y)));
    p->mSavedPos12d4.z = static_cast<f32>(static_cast<f64>(static_cast<f32>(p->mPos1238.z)));
    p->mTargetPos12c8.x = static_cast<f32>(static_cast<f64>(static_cast<f32>(p->mPos1cfc.x)));
    p->mTargetPos12c8.y = static_cast<f32>(static_cast<f64>(static_cast<f32>(p->mPos1238.y)));
    p->mTargetPos12c8.z = static_cast<f32>(static_cast<f64>(static_cast<f32>(p->mPos1cfc.z)));
    botw::abi::call<void>(0x037ce3bcu, &p->mTargetPos12c8, &p->mAngle16b0, 0.4000000059604645f);
    if (auto* sub = botw::abi::call<void*>(0x037966a8u, p)) {
        botw::GuestLocal<be<s32>> mode;
        *mode = 8;
        botw::abi::call<void>(0x0344ba94u, sub, mode.ptr());
    }
    const u32 mask = *reinterpret_cast<const be<u32>*>(detail::globalPtr(0x1031c9f4u));
    botw::GuestLocal<be<u32>> oppAngle;
    *oppAngle = (static_cast<u32>(p->mAngle16b0) + 0x80000000u) & mask;
    botw::abi::call<void>(0x02d66930u, p, oppAngle.ptr());
    p->mAngle1694 = p->mAngle16b0;
}

bool PlayerLadderDownStart::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff7cu, 0x1049101cu, 0x101d2360u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d2350u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d2340u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d2330u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d2320u>>(type);
}

bool PlayerLadderDownStart::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02ca3990, &PlayerLadderDownStart::enter_);
BOTW_EXPORT(0x02ca42cc, &PlayerLadderDownStart::isChangeable);
BOTW_EXPORT(0x02ca4138, &PlayerLadderDownStart::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca4278, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ca392c,
            &constructActionWithPad<PlayerLadderDownStart, 0x101d23a4u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
