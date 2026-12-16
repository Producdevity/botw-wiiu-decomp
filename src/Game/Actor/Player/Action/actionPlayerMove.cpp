// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct MoveBodyView {
    BOTW_PAD(0x00, 0x1f0);
    be<u32> mField1f0{};
};
BOTW_CHECK_OFFSET(MoveBodyView, mField1f0, 0x1f0);

struct MoveParamEntryView {
    BOTW_PAD(0x00, 0x35c);
    be<f32> mField35c{};
};
BOTW_CHECK_OFFSET(MoveParamEntryView, mField35c, 0x35c);

struct MoveSub78View {
    BOTW_PAD(0x00, 0x240);
    be<u32> mCount240{};
    gptr<gptr<MoveParamEntryView>> mArr244{};
};
BOTW_CHECK_OFFSET(MoveSub78View, mCount240, 0x240);
BOTW_CHECK_OFFSET(MoveSub78View, mArr244, 0x244);

struct MoveSub39cView {
    BOTW_PAD(0x00, 0x78);
    gptr<MoveSub78View> mSub78{};
};
BOTW_CHECK_OFFSET(MoveSub39cView, mSub78, 0x78);

struct MovePlayerView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x04);
    gptr<MoveSub39cView> mSub39c{};
    BOTW_PAD(0x3a0, 0x83c - 0x3a0);
    be<u32> mFlags83c{};
    be<u32> mFlags840{};
    be<u32> mFlags844{};
    BOTW_PAD(0x848, 0x1b4c - 0x848);
    be<f32> mField1b4c{};
    BOTW_PAD(0x1b50, 0x04);
    be<f32> mField1b54{};
};
BOTW_CHECK_OFFSET(MovePlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(MovePlayerView, mSub39c, 0x39c);
BOTW_CHECK_OFFSET(MovePlayerView, mFlags83c, 0x83c);
BOTW_CHECK_OFFSET(MovePlayerView, mFlags844, 0x844);
BOTW_CHECK_OFFSET(MovePlayerView, mField1b4c, 0x1b4c);
BOTW_CHECK_OFFSET(MovePlayerView, mField1b54, 0x1b54);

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

void PlayerMove::leave_() {
    if (auto* body = botw::abi::call<MoveBodyView*>(0x037966a8u, detail::ptrOf(mActor));
        body != nullptr) {
        body->mField1f0 = 0u;
        auto* player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
        auto* sub78 = detail::ptrOf(detail::ptrOf(player->mSub39c)->mSub78);
        auto* arr = detail::ptrOf(sub78->mArr244);
        if (static_cast<u32>(sub78->mCount240) > 21u)
            arr += 21;
        auto* entry = detail::ptrOf(*arr);
        botw::abi::call<void>(0x0344a3a4u, body, static_cast<f32>(entry->mField35c));
    }

    auto* player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    player->mFlags844 = static_cast<u32>(player->mFlags844) & ~0x00100000u;
    player->mFlags83c = static_cast<u32>(player->mFlags83c) & ~0x00100000u;
    player->mFlags840 = static_cast<u32>(player->mFlags840) & ~0x80000000u;

    const f32 f_val = detail::readGlobal<f32>(0x101d49f8u);
    player->mField1b4c = f_val;
    player->mField1b54 = f_val;

    botw::GuestLocal<sead::SafeString> target1(
        reinterpret_cast<const char*>(detail::globalPtr(0x101d4aa8u)));
    const auto* cur1 = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::ptrOf(player->mSub394), 1u, 1u);
    bool matched12 = safeStringsEqual(cur1, target1.ptr());
    if (!matched12) {
        player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
        botw::GuestLocal<sead::SafeString> target2(
            reinterpret_cast<const char*>(detail::globalPtr(0x101d4ab4u)));
        const auto* cur2 = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::ptrOf(player->mSub394), 1u, 1u);
        matched12 = safeStringsEqual(cur2, target2.ptr());
    }
    if (matched12)
        botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);

    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    botw::GuestLocal<sead::SafeString> target3(
        reinterpret_cast<const char*>(detail::globalPtr(0x101d4ac0u)));
    const auto* cur3 = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::ptrOf(player->mSub394), 1u, 1u);
    if (safeStringsEqual(cur3, target3.ptr()))
        botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);

    botw::abi::call<void>(0x02d69b1cu, detail::ptrOf(mActor));
}

void PlayerMove::loadParams_() {
    getStaticParam(&mEnergyDash_s, "EnergyDash");
    getStaticParam(&mForceApplyPushAnm_s, "ForceApplyPushAnm");
    getStaticParam(&mEnergyDashTrig_s, "EnergyDashTrig");
    getStaticParam(&mPushContinueTime_s, "PushContinueTime");
    getStaticParam(&mPushStopDistY_s, "PushStopDistY");
    getStaticParam(&mInvalidFallFrame_s, "InvalidFallFrame");
}

bool PlayerMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffbcu, 0x1049105cu, 0x101d49e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d49d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d49b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d49a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d4998u>>(type);
}

bool PlayerMove::isChangeable() const { return true; }

BOTW_EXPORT(0x02cb5c78, &PlayerMove::leave_);
BOTW_EXPORT(0x02cb5f5c, &PlayerMove::loadParams_);

BOTW_EXPORT(0x02cb6314, &PlayerMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cb6454, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cb64a8, &PlayerMove::isChangeable);

} // namespace uking::action
