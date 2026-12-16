// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerHell.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct HellBodyView {
    BOTW_PAD(0x00, 0xe8);
    be<u32> mFlagsE8{};
};
BOTW_CHECK_OFFSET(HellBodyView, mFlagsE8, 0xe8);

struct HellPlayerView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x844 - 0x398);
    be<u32> mFlags844{};
    BOTW_PAD(0x848, 0x908 - 0x848);
    be<s32> mField908{};
};
BOTW_CHECK_OFFSET(HellPlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(HellPlayerView, mFlags844, 0x844);
BOTW_CHECK_OFFSET(HellPlayerView, mField908, 0x908);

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

void PlayerHell::leave_() {
    auto* player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
    player->mFlags844 = static_cast<u32>(player->mFlags844) & ~0x80480000u;

    if (void* mgr = detail::readGlobalPtr(0x10464064u);
        mgr != nullptr && botw::abi::call<u32>(0x02dbef38u, mgr) != 0u &&
        detail::readGlobal<u8>(0x10463ed2u) != 0) {
        player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
        if (static_cast<s32>(player->mField908) == 0)
            botw::abi::call<void>(0x02dbff60u, detail::readGlobalPtr(0x10464064u), 1u);
    }

    player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
    player->mField908 = -1;

    botw::GuestLocal<sead::SafeString> target(
        reinterpret_cast<const char*>(detail::globalPtr(0x101d05ccu)));
    const auto* cur = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::ptrOf(player->mSub394), 3u, 0u);
    if (safeStringsEqual(cur, target.ptr()))
        botw::abi::call<void>(0x02d4b8bcu, detail::ptrOf(mActor), detail::globalPtr(0x101d05c0u));

    if (auto* body = botw::abi::call<HellBodyView*>(0x037966a8u, detail::ptrOf(mActor));
        body != nullptr) {
        body->mFlagsE8 = static_cast<u32>(body->mFlagsE8) | 0x8u;
        botw::abi::call<void>(0x0344ba50u, body);
        botw::abi::call<void>(0x0344a37cu, body, detail::readGlobal<f32>(0x101d05bcu));
        botw::GuestLocal<be<u32>> zero(0u);
        botw::abi::call<void>(0x0344a898u, body, zero.ptr());
    }
}

bool PlayerHell::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff3cu, 0x10490fdcu, 0x101d04ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d04dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d049cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d048cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d047cu>>(type);
}

void PlayerHell::loadParams_() { getDynamicParam(&mIsNoDamage_d, "IsNoDamage"); }

BOTW_EXPORT(0x02c97290, &PlayerHell::leave_);
BOTW_EXPORT(0x02c97478, &PlayerHell::loadParams_);
BOTW_EXPORT(0x02c97a78, &PlayerHell::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c97bb8, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c96580, &constructActionWithPad<PlayerHell, 0x101d05f4u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
