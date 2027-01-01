// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLadderDownStart.h"

#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Player/Action/playerLadder.h"

namespace uking::action {

void PlayerLadderDownStart::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* p = ladder::getPlayer(this);
    p->mFlags8e0 = static_cast<u32>(p->mFlags8e0) | 0x00200200u;
    p->mFlags8dc = static_cast<u32>(p->mFlags8dc) | 0x00000010u;
    botw::abi::call<void>(0x02d69d08u, p);
    botw::abi::call<void>(0x02d4ad40u, p, detail::globalPtr(0x101d2378u), 1u, -1.0f);
    p->mAligned = 0;
    p->mCurrent = p->mPosition;
    p->mTarget.x = p->mLadderOrigin.x;
    p->mTarget.y = p->mPosition.y;
    p->mTarget.z = p->mLadderOrigin.z;
    botw::abi::call<void>(0x037ce3bcu, &p->mTarget, &p->mLadderYaw, 0.4000000059604645f);
    if (auto* sub = botw::abi::call<void*>(0x037966a8u, p)) {
        botw::GuestLocal<be<s32>> mode;
        *mode = 8;
        botw::abi::call<void>(0x0344ba94u, sub, mode.ptr());
    }
    const u32 mask = *reinterpret_cast<const be<u32>*>(detail::globalPtr(0x1031c9f4u));
    botw::GuestLocal<be<u32>> oppAngle;
    *oppAngle = (static_cast<u32>(p->mLadderYaw) + 0x80000000u) & mask;
    botw::abi::call<void>(0x02d66930u, p, oppAngle.ptr());
    p->mYaw = p->mLadderYaw;
}

void PlayerLadderDownStart::calc_() {
    auto* player = ladder::getPlayer(this);
    if (player->mAligned != 0) {
        botw::GuestLocal<sead::Vector3f> motion;
        ladder::getRootMotion(this, motion.ptr());
        ladder::applyMotion(this, *motion);
    } else {
        const f32 step = detail::readGlobal<f32>(0x101d2388u) * detail::getWorldDelta();
        if (botw::abi::call<u8>(0x020077e4u, &player->mCurrent, &player->mTarget, step) != 0) {
            ladder::getPlayer(this)->mAligned = 1;
            player = ladder::getPlayer(this);
            player->mTarget = player->mLadderOrigin;
            const f32 offset =
                -(detail::readGlobal<f32>(0x101e5fa4u) + detail::readGlobal<f32>(0x101e5fa8u));
            botw::abi::call<void>(0x037ce3bcu, &player->mTarget, &player->mLadderYaw, offset);
            player = ladder::getPlayer(this);
            player->mTarget.y =
                std::fma(detail::readGlobal<f32>(0x101e5fa0u), detail::readGlobal<f32>(0x101d238cu),
                         static_cast<f32>(player->mTarget.y));
        }
    }

    ladder::setPosition(this);
    const auto* rotation = botw::abi::call<const sead::Vector3f*>(
        0x0370edecu, detail::ptrOf(ladder::getPlayer(this)->mModel));
    botw::abi::call<void>(0x02d68564u, ladder::getPlayer(this), static_cast<f32>(rotation->y));
    player = ladder::getPlayer(this);
    botw::GuestLocal<be<u32>> yaw;
    botw::abi::call<void>(0x02d5a5d8u, player, yaw.ptr());
    player->mYaw = *yaw;
    detail::vcallAt<void>(this, 0x0c, 0x104);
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
BOTW_EXPORT(0x02ca3ac8, &PlayerLadderDownStart::calc_);
BOTW_EXPORT(0x02ca42cc, &PlayerLadderDownStart::isChangeable);
BOTW_EXPORT(0x02ca4138, &PlayerLadderDownStart::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca4278, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ca392c,
            &constructActionWithPad<PlayerLadderDownStart, 0x101d23a4u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
