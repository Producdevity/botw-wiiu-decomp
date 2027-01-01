// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerAtnWait.h"

#include <array>
#include <cmath>

#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Player/Action/playerAttention.h"

namespace uking::action {

namespace {

bool safeStringsEqual(const sead::SafeString* lhs, const sead::SafeString* rhs) {
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    const char* a = detail::ptrOf(lhs->mStringTop);
    detail::vcallAt<void>(rhs, 0x04, 0x1c);
    const char* b = detail::ptrOf(rhs->mStringTop);
    if (a == b)
        return true;
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == nul)
            return true;
    }
    return false;
}

} // namespace

bool PlayerAtnWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe50u, 0x10490ec4u, 0x101c869cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c868cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c867cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c866cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c865cu>>(type);
}

void PlayerAtnWait::loadParams_() { getStaticParam(&mAtnTurnDiffAng_s, "AtnTurnDiffAng"); }

void PlayerAtnWait::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_1 | 1u)));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_2 | 0x8000000u)));
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_3 | 0x10000000u)));
    u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e0);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e0, static_cast<u32>((val_4 | 4u)));
    u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e0);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e0, static_cast<u32>((val_5 | 0x80u)));
    u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_6 | 0x10u)));
    u32 val_7 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e0);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e0, static_cast<u32>((val_7 | 0x200u)));
    u32 val_8 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_8 | 0x20u)));
    u32 val_9 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_9 | 0x400000u)));
    u32 val_10 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_10 | 0x2000u)));
    u32 val_11 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_11 | 0x4000u)));
    detail::writeField<u8>(detail::ptrOf(mActor), 0x12aa, static_cast<u8>(0u));
    detail::writeField<f32>(detail::ptrOf(mActor), 0x12d0, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x12cc, 1.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x12c8, 0.0f);
}

void PlayerAtnWait::calc_() {
    attention::updateTimer(this, detail::readGlobal<f32>(0x101c86b4u));
    attention::updateRunes(this);
    if (botw::abi::call<u32>(0x02d7e164u, attention::getPlayer(this)) != 0)
        botw::abi::call<void>(0x02da0208u, attention::getPlayer(this));
    else
        botw::abi::call<void>(0x02da0e5cu, attention::getPlayer(this));
    if (botw::abi::call<u32>(0x02d82148u, attention::getPlayer(this)) != 0)
        botw::abi::call<void>(0x02d7aa70u, attention::getPlayer(this));

    auto* player = attention::getPlayer(this);
    const bool turning = player->mTurning != 0;
    f32 threshold = detail::readGlobal<f32>(0x101c86b8u);
    if (!turning &&
        botw::abi::call<u32>(0x02de4280u, detail::ptrOf(player->mEquipment), 13u) != 0 &&
        detail::vcallAt<u32>(player, 0xe8, 0x654) == 0 &&
        (static_cast<u32>(player->mFlags840) & 0x2000u) == 0 &&
        detail::vcallAt<u32>(player, 0xe8, 0x594) == 0 && player->mState900 != 0)
        threshold = *detail::ptrOf(mAtnTurnDiffAng_s);

    botw::GuestLocal<std::array<be<u32>, 2>> key;
    (*key)[0] = detail::readGlobal<u32>(0x101c8654u);
    (*key)[1] = detail::readGlobal<u32>(0x101c8658u);
    const f32 angle = botw::abi::call<f32>(
        0x03712f44u, detail::ptrOf(attention::getPlayer(this)->mSub394), 0x1au, key.ptr(), 0u);
    const bool should_turn =
        turning ? angle != detail::readGlobal<f32>(0x101c86acu) : std::fabs(angle) > threshold;
    if (turning != should_turn)
        attention::getPlayer(this)->mTurning = should_turn;
    if (should_turn)
        botw::abi::call<void>(0x02d7edbcu, attention::getPlayer(this));
    else
        botw::abi::call<void>(0x02d4b63cu, attention::getPlayer(this),
                              detail::readGlobal<f32>(0x101c86bcu));
    attention::updateGroundNormal(this);
}

void PlayerAtnWait::leave_() {
    auto* player = attention::getPlayer(this);
    botw::GuestLocal<sead::SafeString> target(
        reinterpret_cast<const char*>(detail::globalPtr(0x101c86c0u)));
    const auto* cur = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::ptrOf(player->mSub394), 1u, 1u);
    if (safeStringsEqual(cur, target.ptr()))
        botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
    botw::abi::call<void>(0x02d4b63cu, detail::ptrOf(mActor), detail::readGlobal<f32>(0x101c86bcu));
}

BOTW_EXPORT(0x02c6161c, &PlayerAtnWait::enter_);
BOTW_EXPORT(0x02c61724, &PlayerAtnWait::calc_);
BOTW_EXPORT(0x02c61bfc, &PlayerAtnWait::leave_);
BOTW_EXPORT(0x02c61d1c, &PlayerAtnWait::loadParams_);
BOTW_EXPORT(0x02c62020, &PlayerAtnWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c62160, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c615b0, &constructActionWithPad<PlayerAtnWait, 0x101c86f0u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
