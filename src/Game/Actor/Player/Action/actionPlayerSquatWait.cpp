// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSquatWait.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct SquatWaitPlayerView {
    BOTW_PAD(0x00, 0x388);
    gptr<void> mSub388{};
    BOTW_PAD(0x38c, 0x08);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x1700 - 0x398);
    be<u32> mField1700{};
};
BOTW_CHECK_OFFSET(SquatWaitPlayerView, mSub388, 0x388);
BOTW_CHECK_OFFSET(SquatWaitPlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(SquatWaitPlayerView, mField1700, 0x1700);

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

void PlayerSquatWait::leave_() {
    if (void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)); body != nullptr) {
        auto* player = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x0344a830u, body, static_cast<u32>(player->mField1700));
    }

    auto* player = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
    void* ctrl = detail::vcallAt<void*>(detail::ptrOf(player->mSub388), 0x04, 0x44);
    detail::vcallAt<void>(ctrl, 0x00, 0x54, 0u, 0u);

    botw::abi::call<void>(0x02d4b63cu, detail::ptrOf(mActor), detail::readGlobal<f32>(0x101d9040u));

    player = reinterpret_cast<SquatWaitPlayerView*>(detail::ptrOf(mActor));
    botw::GuestLocal<sead::SafeString> target(
        reinterpret_cast<const char*>(detail::globalPtr(0x101d90c0u)));
    const auto* cur = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::ptrOf(player->mSub394), 1u, 1u);
    if (safeStringsEqual(cur, target.ptr()))
        botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
}

bool PlayerSquatWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490038u, 0x104910d4u, 0x101d9008u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d8ff8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d8fe8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d8fd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d8fc8u>>(type);
}

void PlayerSquatWait::loadParams_() {
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mAtnTurnDiffAng_s, "AtnTurnDiffAng");
}

bool PlayerSquatWait::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02cda5f4, &PlayerSquatWait::leave_);
BOTW_EXPORT(0x02cdac34, &PlayerSquatWait::isChangeable);
BOTW_EXPORT(0x02cda768, &PlayerSquatWait::loadParams_);
BOTW_EXPORT(0x02cdaaa0, &PlayerSquatWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cdabe0, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cd93b0, &constructActionWithPad<PlayerSquatWait, 0x101d90fcu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
