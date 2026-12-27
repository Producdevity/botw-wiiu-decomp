// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerMove.h"

#include <bit>
#include <cstring>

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
    BOTW_PAD(0x848, 0x8dc - 0x848);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    be<u32> mFlags8e4{};
    BOTW_PAD(0x8e8, 0x04);
    be<u32> mFlags8ec{};
    BOTW_PAD(0x8f0, 0x12a8 - 0x8f0);
    u8 mField12a8{};
    BOTW_PAD(0x12a9, 0x12b8 - 0x12a9);
    be<u32> mField12b8{};
    BOTW_PAD(0x12bc, 0x12c8 - 0x12bc);
    be<u32> mField12c8{};
    be<u32> mField12cc{};
    be<u32> mField12d0{};
    BOTW_PAD(0x12d4, 0x12ec - 0x12d4);
    be<u32> mField12ec{};
    BOTW_PAD(0x12f0, 0x12fc - 0x12f0);
    be<u32> mField12fc{};
    be<u32> mField1300{};
    be<u32> mField1304{};
    be<u32> mField1308{};
    be<u32> mField130c{};
    be<u32> mField1310{};
    be<f32> mField1314{};
    be<f32> mField1318{};
    be<u32> mField131c{};
    BOTW_PAD(0x1320, 0x16a0 - 0x1320);
    be<u32> mField16a0{};
    BOTW_PAD(0x16a4, 0x17fc - 0x16a4);
    be<f32> mField17fc{};
    be<u32> mField1800{};
    be<u32> mField1804{};
    BOTW_PAD(0x1808, 0x1ac4 - 0x1808);
    be<f32> mField1ac4{};
    BOTW_PAD(0x1ac8, 0x04);
    be<u32> mField1acc{};
    BOTW_PAD(0x1ad0, 0x1b4c - 0x1ad0);
    be<f32> mField1b4c{};
    BOTW_PAD(0x1b50, 0x04);
    be<f32> mField1b54{};
};
BOTW_CHECK_OFFSET(MovePlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(MovePlayerView, mSub39c, 0x39c);
BOTW_CHECK_OFFSET(MovePlayerView, mFlags83c, 0x83c);
BOTW_CHECK_OFFSET(MovePlayerView, mFlags844, 0x844);
BOTW_CHECK_OFFSET(MovePlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(MovePlayerView, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(MovePlayerView, mFlags8e4, 0x8e4);
BOTW_CHECK_OFFSET(MovePlayerView, mFlags8ec, 0x8ec);
BOTW_CHECK_OFFSET(MovePlayerView, mField12a8, 0x12a8);
BOTW_CHECK_OFFSET(MovePlayerView, mField12b8, 0x12b8);
BOTW_CHECK_OFFSET(MovePlayerView, mField12c8, 0x12c8);
BOTW_CHECK_OFFSET(MovePlayerView, mField12ec, 0x12ec);
BOTW_CHECK_OFFSET(MovePlayerView, mField12fc, 0x12fc);
BOTW_CHECK_OFFSET(MovePlayerView, mField1314, 0x1314);
BOTW_CHECK_OFFSET(MovePlayerView, mField16a0, 0x16a0);
BOTW_CHECK_OFFSET(MovePlayerView, mField17fc, 0x17fc);
BOTW_CHECK_OFFSET(MovePlayerView, mField1ac4, 0x1ac4);
BOTW_CHECK_OFFSET(MovePlayerView, mField1acc, 0x1acc);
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

void PlayerMove::enter_(ksys::act::ai::InlineParamPack* params) {
    const u32 check_state = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x5e4);
    PlayerAction::enter_(params);

    auto* player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x08000000u;
    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x10000000u;
    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x00000004u;
    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    player->mFlags8e4 = static_cast<u32>(player->mFlags8e4) | 0x00000010u;
    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x00000200u;
    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    player->mFlags8e4 = static_cast<u32>(player->mFlags8e4) | 0x00400000u;
    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x00000400u;
    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    player->mFlags8e4 = static_cast<u32>(player->mFlags8e4) | 0x00002000u;
    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    player->mFlags8e4 = static_cast<u32>(player->mFlags8e4) | 0x00004000u;
    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    player->mFlags8ec = static_cast<u32>(player->mFlags8ec) | 0x00000001u;

    const u32 init_bits = detail::readGlobal<u32>(0x101d49f8u);
    const be<u32> init_be(init_bits);
    std::memcpy(&mField2c, &init_be, sizeof(mField2c));
    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    player->mField1acc = init_bits;

    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    botw::GuestLocal<sead::SafeString> target1(sead::SafeString::fromGuestAddr(0x101d4a18u));
    const auto* cur1 = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::ptrOf(player->mSub394), 0u, 0u);
    const u32 neg_one_bits = detail::readGlobal<u32>(0x101d49fcu);
    const f32 neg_one = std::bit_cast<f32>(neg_one_bits);

    if (!safeStringsEqual(cur1, target1.ptr())) {
        if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x704) == 0u) {
            botw::GuestLocal<be<u32>> cur_yaw{};
            botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), cur_yaw.ptr());
            player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
            const u32 ang_mask = detail::readGlobal<u32>(0x1031c9f4u);
            botw::GuestLocal<be<u32>> yaw_diff(
                (static_cast<u32>(player->mField16a0) - static_cast<u32>(*cur_yaw)) & ang_mask);
            const u32 angle_bits = botw::abi::call<u32>(0x037cd5acu, yaw_diff.ptr());
            const u64 packed_u64 =
                (0x43300000ull << 32) | static_cast<u64>(angle_bits ^ 0x80000000u);
            const f64 angle_d =
                std::bit_cast<f64>(packed_u64) - detail::readGlobal<f64>(0x101d4a00u);
            const f32 turn_deg = static_cast<f32>(angle_d) * detail::readGlobal<f32>(0x1058039cu);

            player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
            botw::abi::call<void>(0x0370f05cu, detail::ptrOf(player->mSub394), 6u, 0u, 0u,
                                  turn_deg);
            player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
            botw::abi::call<void>(0x03713060u, detail::ptrOf(player->mSub394), 6u, 0u, turn_deg);
            botw::abi::call<void>(0x02d9fab8u, detail::ptrOf(mActor));

            player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
            bool played_alt = false;
            if (static_cast<f32>(player->mField1ac4) > detail::readGlobal<f32>(0x101d4a08u)) {
                botw::GuestLocal<be<u32>> cur_yaw2{};
                botw::abi::call<void>(0x02d5a5d8u, player, cur_yaw2.ptr());
                botw::GuestLocal<be<u32>> yaw_diff2(
                    (static_cast<u32>(player->mField16a0) - static_cast<u32>(*cur_yaw2)) &
                    ang_mask);
                botw::GuestLocal<be<u32>> thresh2(ang_mask & 0x20000000u);
                if (botw::abi::call<s32>(0x02d69d4cu, player, yaw_diff2.ptr(), thresh2.ptr()) ==
                    1) {
                    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
                    botw::GuestLocal<sead::SafeString> target2(
                        sead::SafeString::fromGuestAddr(0x101d4a30u));
                    const auto* cur2 = botw::abi::call<const sead::SafeString*>(
                        0x0370e458u, detail::ptrOf(player->mSub394), 0u, 0u);
                    if (safeStringsEqual(cur2, target2.ptr())) {
                        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                              detail::globalPtr(0x101d4a20u), 1u, neg_one);
                        played_alt = true;
                    }
                }
            }
            if (!played_alt) {
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101d4a28u), 1u, neg_one);
            }
        }
    }

    if (check_state == 0u) {
        player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
        const u32 thresh_bits = detail::readGlobal<u32>(0x101d4a0cu);
        const f32 thresh = std::bit_cast<f32>(thresh_bits);
        if (static_cast<f32>(player->mField17fc) < thresh) {
            player->mField1800 = thresh_bits;
            player->mField1804 = neg_one_bits;
            player->mField17fc = thresh;
        }
    }

    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    player->mField12a8 = 0u;
    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    player->mField12ec = 0u;
    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    player->mField12b8 = detail::readGlobal<u32>(0x101d4a10u);

    const u32 fall_offset_bits = detail::readGlobal<u32>(0x101d4a14u);
    const f32 fall_offset = std::bit_cast<f32>(fall_offset_bits);
    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    player->mField12c8 = init_bits;
    player->mField12cc = fall_offset_bits;
    player->mField12d0 = init_bits;
    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    player->mField12fc = init_bits;
    player->mField1300 = init_bits;
    player->mField1304 = neg_one_bits;
    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    player->mField1308 = init_bits;
    player->mField130c = init_bits;
    player->mField1310 = neg_one_bits;

    const f32 fall_frame = static_cast<f32>(*detail::ptrOf(mInvalidFallFrame_s)) - fall_offset;
    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    player->mField1314 = fall_frame;
    player->mField1318 = fall_frame;
    player->mField131c = neg_one_bits;

    botw::abi::call<void>(0x02d699ccu, detail::ptrOf(mActor));
}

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

BOTW_EXPORT(0x02cb3180, &PlayerMove::enter_);
BOTW_EXPORT(0x02cb5c78, &PlayerMove::leave_);
BOTW_EXPORT(0x02cb5f5c, &PlayerMove::loadParams_);

BOTW_EXPORT(0x02cb6314, &PlayerMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cb6454, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cb64a8, &PlayerMove::isChangeable);

} // namespace uking::action
