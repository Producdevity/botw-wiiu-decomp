// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWait.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct WaitPlayerView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x844 - 0x398);
    be<u32> mFlags844{};
    BOTW_PAD(0x848, 0x18bc - 0x848);
    be<f32> mField18bc{};
    be<f32> mField18c0{};
    be<f32> mField18c4{};
};
BOTW_CHECK_OFFSET(WaitPlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(WaitPlayerView, mFlags844, 0x844);
BOTW_CHECK_OFFSET(WaitPlayerView, mField18bc, 0x18bc);
BOTW_CHECK_OFFSET(WaitPlayerView, mField18c4, 0x18c4);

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

void PlayerWait::leave_() {
    const f32 f1 = detail::readGlobal<f32>(0x101dc378u);
    auto* player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
    player->mFlags844 = static_cast<u32>(player->mFlags844) & ~0x80u;

    const f32 f0 = detail::readGlobal<f32>(0x101dc380u);
    player->mField18c4 = f1;
    player->mField18c0 = f0;
    player->mField18bc = f0;

    botw::GuestLocal<sead::SafeString> target1(
        reinterpret_cast<const char*>(detail::globalPtr(0x101dc3c4u)));
    const auto* cur1 = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::ptrOf(player->mSub394), 1u, 1u);
    bool matched = safeStringsEqual(cur1, target1.ptr());
    if (!matched) {
        player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
        botw::GuestLocal<sead::SafeString> target2(
            reinterpret_cast<const char*>(detail::globalPtr(0x101dc3d0u)));
        const auto* cur2 = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::ptrOf(player->mSub394), 1u, 1u);
        matched = safeStringsEqual(cur2, target2.ptr());
    }
    if (matched)
        botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);

    botw::abi::call<void>(0x02d4b63cu, detail::ptrOf(mActor), f1);
    botw::abi::call<void>(0x02d69b1cu, detail::ptrOf(mActor));
}

bool PlayerWait::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900a4u, 0x10491148u, 0x101dc368u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dc358u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dc348u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dc338u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dc328u>>(type);
}

bool PlayerWait::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02cf0610, &PlayerWait::leave_);
BOTW_EXPORT(0x02cf0c8c, &PlayerWait::isChangeable);
BOTW_EXPORT(0x02cf0af8, &PlayerWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cf0c38, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cefb7c, &constructActionWithPad<PlayerWait, 0x101dc3f0u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
