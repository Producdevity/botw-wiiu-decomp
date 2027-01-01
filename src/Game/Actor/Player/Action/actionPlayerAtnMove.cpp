// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerAtnMove.h"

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

void PlayerAtnMove::enter_(ksys::act::ai::InlineParamPack* params) {
    const u32 prevState = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x5e4);
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* p = attention::getPlayer(this);
    p->mFlags8dc = static_cast<u32>(p->mFlags8dc) | 0x18000000u;
    p->mFlags8e0 = static_cast<u32>(p->mFlags8e0) | 0x00000204u;
    p->mFlags8e4 = static_cast<u32>(p->mFlags8e4) | 0x00406010u;
    const f32 targetSpd = botw::abi::call<f32>(0x02d9f388u, p);
    botw::GuestLocal<be<f32>> spdArg;
    *spdArg = targetSpd;
    botw::abi::call<void>(0x037941a4u, &p->mSpeed1ae4, spdArg.ptr());
    if (prevState == 0 && static_cast<f32>(p->mTimer17fc) < 2.0f) {
        p->mTimer1800 = 2.0f;
        p->mTimer17fc = 2.0f;
        p->mTimer1804 = -1.0f;
    }
    p->mGroundNormal.x = 0.0f;
    p->mGroundNormal.y = 1.0f;
    p->mGroundNormal.z = 0.0f;
    if ((static_cast<u32>(p->mFlags850) & 4u) != 0) {
        p->mTimer189c = 15.0f;
        p->mTimer1898 = 15.0f;
    }
}

void PlayerAtnMove::calc_() {
    attention::updateTimer(this, detail::readGlobal<f32>(0x101c8510u));
    auto* player = attention::getPlayer(this);
    bool keep_direction = false;
    if (static_cast<f32>(player->mSwimDepth) > detail::readGlobal<f32>(0x101c8514u)) {
        botw::GuestLocal<be<u32>> yaw;
        botw::abi::call<void>(0x02d5a5d8u, player, yaw.ptr());
        const u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
        botw::GuestLocal<be<u32>> delta(
            (static_cast<u32>(player->mTargetYaw) - static_cast<u32>(*yaw)) & mask);
        botw::GuestLocal<be<u32>> limit(0x20000000u & mask);
        keep_direction = botw::abi::call<u32>(0x02d69d4cu, player, delta.ptr(), limit.ptr()) == 0;
        player = attention::getPlayer(this);
    }
    const u32 flags = player->mFlags8e0;
    player->mFlags8e0 = keep_direction ? flags | 0x400u : flags & ~0x400u;

    attention::updateRunes(this);
    botw::abi::call<void>(0x02da0208u, attention::getPlayer(this));
    if (botw::abi::call<u32>(0x02d82148u, attention::getPlayer(this)) != 0)
        botw::abi::call<void>(0x02d7ae1cu, attention::getPlayer(this));
    attention::updateGroundNormal(this);
}

void PlayerAtnMove::leave_() {
    auto* p = attention::getPlayer(this);
    botw::GuestLocal<sead::SafeString> target1(
        reinterpret_cast<const char*>(detail::globalPtr(0x101c852cu)));
    const auto* cur1 =
        botw::abi::call<const sead::SafeString*>(0x0370e458u, detail::ptrOf(p->mSub394), 1u, 1u);
    if (safeStringsEqual(cur1, target1.ptr()))
        botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);

    p = attention::getPlayer(this);
    botw::GuestLocal<sead::SafeString> target2(
        reinterpret_cast<const char*>(detail::globalPtr(0x101c8518u)));
    const auto* cur2 =
        botw::abi::call<const sead::SafeString*>(0x0370e458u, detail::ptrOf(p->mSub394), 1u, 1u);
    if (safeStringsEqual(cur2, target2.ptr()))
        botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
}

bool PlayerAtnMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe4cu, 0x10490ec0u, 0x101c84ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c84dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c84ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c84bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c84acu>>(type);
}

BOTW_EXPORT(0x02c609ac, &PlayerAtnMove::enter_);
BOTW_EXPORT(0x02c60b24, &PlayerAtnMove::calc_);
BOTW_EXPORT(0x02c60f68, &PlayerAtnMove::leave_);
BOTW_EXPORT(0x02c61410, &PlayerAtnMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c61550, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c60948, &constructActionWithPad<PlayerAtnMove, 0x101c854cu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
