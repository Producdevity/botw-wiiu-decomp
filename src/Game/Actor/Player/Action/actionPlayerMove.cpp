// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerMove.h"

#include <bit>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct MoveBodyView {
    BOTW_PAD(0x00, 0x1dc);
    be<f32> mSpeed1dc{};
    BOTW_PAD(0x1e0, 0x1f0 - 0x1e0);
    be<u32> mField1f0{};
};
BOTW_CHECK_OFFSET(MoveBodyView, mSpeed1dc, 0x1dc);
BOTW_CHECK_OFFSET(MoveBodyView, mField1f0, 0x1f0);

struct MoveParamEntryView {
    BOTW_PAD(0x00, 0x10c);
    be<f32> mTurnParam10c{};
    BOTW_PAD(0x110, 0x34c - 0x110);
    be<f32> mSpeedLimit34c{};
    BOTW_PAD(0x350, 0x35c - 0x350);
    be<f32> mField35c{};
    BOTW_PAD(0x360, 0x36c - 0x360);
    be<f32> mAccelRate36c{};
};
BOTW_CHECK_OFFSET(MoveParamEntryView, mTurnParam10c, 0x10c);
BOTW_CHECK_OFFSET(MoveParamEntryView, mSpeedLimit34c, 0x34c);
BOTW_CHECK_OFFSET(MoveParamEntryView, mField35c, 0x35c);
BOTW_CHECK_OFFSET(MoveParamEntryView, mAccelRate36c, 0x36c);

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
    BOTW_PAD(0x848, 0x894 - 0x848);
    be<u32> mFlags894{};
    BOTW_PAD(0x898, 0x8dc - 0x898);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    be<u32> mFlags8e4{};
    BOTW_PAD(0x8e8, 0x04);
    be<u32> mFlags8ec{};
    BOTW_PAD(0x8f0, 0x901 - 0x8f0);
    u8 mByte901{};
    BOTW_PAD(0x902, 0x91c - 0x902);
    sead::SafeString mStateStr{};
    BOTW_PAD(0x924, 0x1298 - 0x924);
    gptr<void> mSub1298{};
    BOTW_PAD(0x129c, 0x12a8 - 0x129c);
    u8 mField12a8{};
    BOTW_PAD(0x12a9, 0x12b8 - 0x12a9);
    be<f32> mField12b8{};
    BOTW_PAD(0x12bc, 0x12c8 - 0x12bc);
    be<f32> mBodyVec12c8{};
    be<f32> mBodyVec12cc{};
    be<f32> mBodyVec12d0{};
    BOTW_PAD(0x12d4, 0x12ec - 0x12d4);
    be<u32> mField12ec{};
    BOTW_PAD(0x12f0, 0x12fc - 0x12f0);
    be<f32> mTimer12fc{};
    be<f32> mTimer1300{};
    be<f32> mTimer1304{};
    be<f32> mTimer1308{};
    be<u32> mField130c{};
    be<u32> mField1310{};
    be<f32> mTimer1314{};
    be<f32> mTimer1318{};
    be<f32> mTimer131c{};
    BOTW_PAD(0x1320, 0x1694 - 0x1320);
    be<u32> mField1694{};
    BOTW_PAD(0x1698, 0x16a0 - 0x1698);
    be<u32> mField16a0{};
    BOTW_PAD(0x16a4, 0x16b0 - 0x16a4);
    be<u32> mField16b0{};
    BOTW_PAD(0x16b4, 0x17fc - 0x16b4);
    be<f32> mField17fc{};
    be<u32> mField1800{};
    be<u32> mField1804{};
    BOTW_PAD(0x1808, 0x1868 - 0x1808);
    be<f32> mField1868{};
    BOTW_PAD(0x186c, 0x19d0 - 0x186c);
    be<f32> mField19d0{};
    BOTW_PAD(0x19d4, 0x1ac4 - 0x19d4);
    be<f32> mField1ac4{};
    BOTW_PAD(0x1ac8, 0x04);
    be<u32> mField1acc{};
    BOTW_PAD(0x1ad0, 0x1ae4 - 0x1ad0);
    be<f32> mField1ae4{};
    be<f32> mField1ae8{};
    BOTW_PAD(0x1aec, 0x1b30 - 0x1aec);
    be<f32> mSpeedScale1b30{};
    BOTW_PAD(0x1b34, 0x1b4c - 0x1b34);
    be<f32> mField1b4c{};
    BOTW_PAD(0x1b50, 0x04);
    be<f32> mField1b54{};
};
BOTW_CHECK_OFFSET(MovePlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(MovePlayerView, mSub39c, 0x39c);
BOTW_CHECK_OFFSET(MovePlayerView, mFlags83c, 0x83c);
BOTW_CHECK_OFFSET(MovePlayerView, mFlags840, 0x840);
BOTW_CHECK_OFFSET(MovePlayerView, mFlags844, 0x844);
BOTW_CHECK_OFFSET(MovePlayerView, mFlags894, 0x894);
BOTW_CHECK_OFFSET(MovePlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(MovePlayerView, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(MovePlayerView, mFlags8e4, 0x8e4);
BOTW_CHECK_OFFSET(MovePlayerView, mFlags8ec, 0x8ec);
BOTW_CHECK_OFFSET(MovePlayerView, mByte901, 0x901);
BOTW_CHECK_OFFSET(MovePlayerView, mStateStr, 0x91c);
BOTW_CHECK_OFFSET(MovePlayerView, mSub1298, 0x1298);
BOTW_CHECK_OFFSET(MovePlayerView, mField12a8, 0x12a8);
BOTW_CHECK_OFFSET(MovePlayerView, mField12b8, 0x12b8);
BOTW_CHECK_OFFSET(MovePlayerView, mBodyVec12c8, 0x12c8);
BOTW_CHECK_OFFSET(MovePlayerView, mField12ec, 0x12ec);
BOTW_CHECK_OFFSET(MovePlayerView, mTimer12fc, 0x12fc);
BOTW_CHECK_OFFSET(MovePlayerView, mTimer1308, 0x1308);
BOTW_CHECK_OFFSET(MovePlayerView, mTimer1314, 0x1314);
BOTW_CHECK_OFFSET(MovePlayerView, mField1694, 0x1694);
BOTW_CHECK_OFFSET(MovePlayerView, mField16a0, 0x16a0);
BOTW_CHECK_OFFSET(MovePlayerView, mField16b0, 0x16b0);
BOTW_CHECK_OFFSET(MovePlayerView, mField17fc, 0x17fc);
BOTW_CHECK_OFFSET(MovePlayerView, mField1868, 0x1868);
BOTW_CHECK_OFFSET(MovePlayerView, mField19d0, 0x19d0);
BOTW_CHECK_OFFSET(MovePlayerView, mField1ac4, 0x1ac4);
BOTW_CHECK_OFFSET(MovePlayerView, mField1acc, 0x1acc);
BOTW_CHECK_OFFSET(MovePlayerView, mField1ae4, 0x1ae4);
BOTW_CHECK_OFFSET(MovePlayerView, mField1ae8, 0x1ae8);
BOTW_CHECK_OFFSET(MovePlayerView, mSpeedScale1b30, 0x1b30);
BOTW_CHECK_OFFSET(MovePlayerView, mField1b4c, 0x1b4c);
BOTW_CHECK_OFFSET(MovePlayerView, mField1b54, 0x1b54);

struct MovePair {
    be<u32> mWord0{};
    be<u32> mWord4{};
};
BOTW_CHECK_SIZE(MovePair, 0x08);

struct MoveVec3 {
    be<f32> x{};
    be<f32> y{};
    be<f32> z{};
};
BOTW_CHECK_SIZE(MoveVec3, 0x0c);

struct CoreTimingMgr {
    BOTW_PAD(0x00, 0xc0);
    gptr<const be<f32>> mDeltaTimePtrs[4]{};
};
BOTW_CHECK_OFFSET(CoreTimingMgr, mDeltaTimePtrs, 0xc0);

constexpr f32 kMoveEpsilon = 1.1920928955078125e-07f;
constexpr f32 kMoveDeadZone = 15.0f;
constexpr f32 kMoveMaxAngle = 30.0f;
constexpr f32 kMoveScaleSlope = 0.6000000238418579f;
constexpr f32 kMoveScaleBase = 1.850000023841858f;
constexpr f32 kMoveLeanDivisor = 0.1899999976158142f;
constexpr f32 kMoveLeanFactor = -0.18000000715255737f;
constexpr f32 kMoveLeanChaseStep = 0.07000000029802322f;
constexpr f32 kPushResetDist = -10000.0f;

constexpr u32 kPlayerFlag83cPush = 0x00100000u;
constexpr u32 kPlayerFlag83cClearPush = 0x00000002u;
constexpr u32 kPlayerFlag83cClimb = 0x40000000u;
constexpr u32 kPlayerFlag840Air = 0x00000100u;
constexpr u32 kPlayerFlag840Brake = 0x80000000u;
constexpr u32 kPlayerFlag844FallDelay = 0x00100000u;
constexpr u32 kPlayerFlag894Push = 0x00004000u;
constexpr u32 kPlayerFlag894PushRoll = 0x00008000u;
constexpr u32 kPlayerFlag894FallTrigger = 0x00010000u;
constexpr u32 kPlayerFlag8e0Check = 0x00000400u;
constexpr u32 kPlayerFlag8ecChecked = 0x00000020u;
constexpr u32 kPlayerFlag8ecPending = 0x00000040u;

MoveParamEntryView* getMoveParamEntry(MovePlayerView* player) {
    auto* sub78 = detail::ptrOf(detail::ptrOf(player->mSub39c)->mSub78);
    auto* arr = detail::ptrOf(sub78->mArr244);
    if (static_cast<u32>(sub78->mCount240) > 21u)
        arr += 21;
    return detail::ptrOf(*arr);
}

f32 getMoveCoreDeltaTime() {
    const auto* mgr = detail::readGlobalPtr<CoreTimingMgr>(0x1047c258u);
    const u32 core_id = botw::abi::call<u32>(0x04005070u);
    const u32 slot = detail::readGlobal<u32>(0x1054aba0u + (core_id << 2));
    const u32 idx = (slot < 3u) ? slot : 0u;
    return static_cast<f32>(*detail::ptrOf(mgr->mDeltaTimePtrs[idx]));
}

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

bool matchesAnimName(const MovePlayerView* player, u32 rodata_addr) {
    botw::GuestLocal<sead::SafeString> target(
        reinterpret_cast<const char*>(detail::globalPtr(rodata_addr)));
    const auto* cur = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::ptrOf(player->mSub394), 0u, 0u);
    return safeStringsEqual(cur, target.ptr());
}

bool matchesStateName(MovePlayerView* player, u32 slot) {
    const auto* cur = botw::abi::call<const sead::SafeString*>(0x02d331b4u, player, slot);
    return safeStringsEqual(&player->mStateStr, cur);
}

void syncPlayerMoveVecIfNeeded(MovePlayerView* player) {
    if (detail::vcallAt<u32>(player, 0xe8, 0x654) == 0u)
        return;
    botw::GuestLocal<MoveVec3> vec{};
    botw::abi::call<void>(0x02e65d74u, vec.ptr());
    botw::abi::call<void>(0x02d66930u, player, vec.ptr());
}

void applyPushState(MovePlayerView* player, const f32* continue_time, const char* anim_name,
                    bool save_prev_16a0) {
    botw::GuestLocal<sead::SafeString> target(anim_name);
    const auto* cur = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::ptrOf(player->mSub394), 0u, 0u);
    if (!safeStringsEqual(cur, target.ptr())) {
        botw::abi::call<void>(0x02d4ad40u, player, anim_name, 1u, -1.0f);
        botw::abi::call<void>(0x02d4b3d4u, player, 1u);
        if (save_prev_16a0)
            player->mField12ec = static_cast<u32>(player->mField16a0);
        botw::abi::call<void>(0x02da33b0u, player);
    }

    botw::GuestLocal<be<u32>> mask_val{};
    const u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
    *mask_val = (static_cast<u32>(player->mField16b0) + 0x80000000u) & mask;
    botw::abi::call<void>(0x02d4db2cu, player, mask_val.ptr(), -1, -1, -1.0f);

    player->mFlags83c =
        (static_cast<u32>(player->mFlags83c) | kPlayerFlag83cPush) & ~kPlayerFlag83cClearPush;
    const f32 push_time = *continue_time;
    player->mTimer1304 = -1.0f;
    player->mTimer1300 = push_time;
    player->mTimer12fc = push_time;
    player->mField12b8 = kPushResetDist;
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
    std::memcpy(&mLeanRate, &init_be, sizeof(mLeanRate));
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
    const be<u32> field12b8_be(detail::readGlobal<u32>(0x101d4a10u));
    std::memcpy(&player->mField12b8, &field12b8_be, sizeof(player->mField12b8));

    const u32 fall_offset_bits = detail::readGlobal<u32>(0x101d4a14u);
    const f32 fall_offset = std::bit_cast<f32>(fall_offset_bits);
    const be<u32> fall_offset_be(fall_offset_bits);
    const be<u32> neg_one_be(neg_one_bits);
    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    std::memcpy(&player->mBodyVec12c8, &init_be, sizeof(player->mBodyVec12c8));
    std::memcpy(&player->mBodyVec12cc, &fall_offset_be, sizeof(player->mBodyVec12cc));
    std::memcpy(&player->mBodyVec12d0, &init_be, sizeof(player->mBodyVec12d0));
    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    std::memcpy(&player->mTimer12fc, &init_be, sizeof(player->mTimer12fc));
    std::memcpy(&player->mTimer1300, &init_be, sizeof(player->mTimer1300));
    std::memcpy(&player->mTimer1304, &neg_one_be, sizeof(player->mTimer1304));
    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    std::memcpy(&player->mTimer1308, &init_be, sizeof(player->mTimer1308));
    player->mField130c = init_bits;
    player->mField1310 = neg_one_bits;

    const f32 fall_frame = static_cast<f32>(*detail::ptrOf(mInvalidFallFrame_s)) - fall_offset;
    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    player->mTimer1314 = fall_frame;
    player->mTimer1318 = fall_frame;
    std::memcpy(&player->mTimer131c, &neg_one_be, sizeof(player->mTimer131c));

    botw::abi::call<void>(0x02d699ccu, detail::ptrOf(mActor));
}

void PlayerMove::updateMoveSpeed_(void* body_ptr) const {
    auto* body = static_cast<MoveBodyView*>(body_ptr);
    auto* player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));

    bool use_idle_speed = false;
    if ((static_cast<u32>(player->mFlags894) & kPlayerFlag894Push) == 0u) {
        use_idle_speed = true;
        if (static_cast<f32>(player->mTimer12fc) > kMoveEpsilon &&
            matchesAnimName(player, 0x101d4a94u)) {
            use_idle_speed = false;
        }
    }

    if (use_idle_speed) {
        auto* p = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x0344a3a4u, body, static_cast<f32>(getMoveParamEntry(p)->mField35c));
    } else {
        auto* p = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
        botw::GuestLocal<be<f32>> speed{};
        *speed = static_cast<f32>(body->mSpeed1dc) * static_cast<f32>(p->mSpeedScale1b30);
        const auto* entry = getMoveParamEntry(p);
        const f32 target = static_cast<f32>(entry->mSpeedLimit34c);
        const f32 rate = static_cast<f32>(entry->mAccelRate36c) *
                         botw::abi::call<f32>(0x02de4170u, detail::ptrOf(p->mSub1298));
        botw::abi::call<u32>(0x02034490u, speed.ptr(), target, rate * getMoveCoreDeltaTime());
        botw::abi::call<void>(0x0344a3a4u, body, static_cast<f32>(*speed));
    }

    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    if ((static_cast<u32>(player->mFlags8ec) & kPlayerFlag8ecChecked) != 0u &&
        detail::vcallAt<u32>(player, 0xe8, 0x65c) != 0u) {
        player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
        player->mFlags8ec = static_cast<u32>(player->mFlags8ec) | kPlayerFlag8ecPending;
    }
}

void PlayerMove::updatePushState_(void* body_ptr) {
    auto* body = static_cast<MoveBodyView*>(body_ptr);
    auto* player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    if (matchesAnimName(player, 0x101d4a8cu)) {
        if (botw::abi::call<u32>(0x02de42bcu, detail::ptrOf(player->mSub1298), 2u) != 0u) {
            player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
            player->mFlags840 = static_cast<u32>(player->mFlags840) | kPlayerFlag840Brake;
        }
    }

    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    if (matchesAnimName(player, 0x101d4a9cu)) {
        player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x02d90a54u, player,
                              static_cast<f32>(getMoveParamEntry(player)->mTurnParam10c), 0u);
        botw::abi::call<void>(0x02cb3634u, this);
        syncPlayerMoveVecIfNeeded(reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor)));
        return;
    }

    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    if (matchesAnimName(player, 0x101d4a94u)) {
        player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x02d90a54u, player,
                              static_cast<f32>(getMoveParamEntry(player)->mTurnParam10c), 0u);
        botw::abi::call<void>(0x02cb41a0u, this);
        syncPlayerMoveVecIfNeeded(reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor)));
        return;
    }

    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    if (static_cast<f32>(player->mTimer1308) > kMoveEpsilon) {
        botw::abi::call<void>(0x037924b4u, &player->mTimer1308);
        player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    }

    const f32 push_threshold = static_cast<f32>(*detail::ptrOf(mForceApplyPushAnm_s));
    if (static_cast<f32>(body->mSpeed1dc) > push_threshold &&
        (static_cast<u32>(player->mFlags894) & kPlayerFlag894Push) != 0u &&
        static_cast<f32>(player->mTimer1308) <= kMoveEpsilon) {
        const f32 continue_time = static_cast<f32>(*detail::ptrOf(mPushContinueTime_s));
        applyPushState(player, &continue_time,
                       reinterpret_cast<const char*>(detail::globalPtr(0x101d4a94u)), false);
        syncPlayerMoveVecIfNeeded(reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor)));
        return;
    }

    if ((static_cast<u32>(player->mFlags894) & kPlayerFlag894PushRoll) != 0u &&
        static_cast<f32>(player->mTimer1308) <= kMoveEpsilon) {
        const f32 continue_time = static_cast<f32>(*detail::ptrOf(mPushContinueTime_s));
        applyPushState(player, &continue_time,
                       reinterpret_cast<const char*>(detail::globalPtr(0x101d4a9cu)), true);
        syncPlayerMoveVecIfNeeded(reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor)));
        return;
    }

    botw::abi::call<void>(0x02da0e5cu, player);
    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    player->mFlags83c = static_cast<u32>(player->mFlags83c) & ~kPlayerFlag83cPush;
    syncPlayerMoveVecIfNeeded(reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor)));
}

void PlayerMove::updateMoveTilt_() {
    auto* player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    bool can_tilt = false;
    if (detail::vcallAt<u32>(player, 0xe8, 0x704) == 0u) {
        const bool climbing = detail::vcallAt<u32>(player, 0xe8, 0xb3c) == 0u &&
                              detail::vcallAt<u32>(player, 0xe8, 0x59c) != 0u &&
                              (static_cast<u32>(player->mFlags83c) & kPlayerFlag83cClimb) == 0u;
        if (!climbing) {
            const bool air_or_flag =
                (static_cast<u32>(player->mFlags840) & kPlayerFlag840Air) == 0u ||
                player->mByte901 != 0u;
            if (air_or_flag && detail::vcallAt<u32>(player, 0xe8, 0x654) == 0u) {
                can_tilt = botw::abi::call<u32>(0x02d33b84u, player) == 0u ||
                           botw::abi::call<u32>(0x02d35a20u, player) == 0u;
            }
        }
    }

    if (!can_tilt) {
        botw::abi::call<void>(0x02d7ae1cu,
                              reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor)));
        return;
    }

    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    const auto* vec_y =
        botw::abi::call<const be<f32>*>(0x0370edecu, detail::ptrOf(player->mSub394));
    botw::abi::call<void>(0x02d68564u, player, static_cast<f32>(vec_y[1]));

    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    if (detail::vcallAt<u32>(player, 0xe8, 0x704) == 0u) {
        const auto* src_pair = detail::globalPtr<const MovePair>(0x101d4990u);
        botw::GuestLocal<MovePair> pair{};
        pair->mWord0 = static_cast<u32>(src_pair->mWord0);
        pair->mWord4 = static_cast<u32>(src_pair->mWord4);
        if (botw::abi::call<u32>(0x0370f324u, detail::ptrOf(player->mSub394), 11u, 0u, 0u, 0u,
                                 pair.ptr(), 1u) == 0u) {
            botw::GuestLocal<be<u32>> counter{};
            botw::abi::call<void>(0x02d5a5d8u, player, counter.ptr());
            player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
            player->mField1694 = static_cast<u32>(*counter);
        }
    }

    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    const void* vel_ptr = botw::abi::call<const void*>(0x0370eda4u, detail::ptrOf(player->mSub394));
    f32 speed = botw::abi::call<f32>(0x03c6fcf0u, vel_ptr);

    const auto* src_pair = detail::globalPtr<const MovePair>(0x101d4988u);
    botw::GuestLocal<MovePair> pair{};
    pair->mWord0 = static_cast<u32>(src_pair->mWord0);
    pair->mWord4 = static_cast<u32>(src_pair->mWord4);
    const f32 ang =
        botw::abi::call<f32>(0x03712f44u, detail::ptrOf(player->mSub394), 21u, pair.ptr(), 0u);
    f32 clamped = 0.0f;
    if (ang > 0.0f) {
        const f32 diff = ang - kMoveDeadZone;
        if (diff > 0.0f)
            clamped = (diff > kMoveMaxAngle) ? kMoveMaxAngle : diff;
    } else {
        const f32 diff = ang + kMoveDeadZone;
        if (diff < -kMoveMaxAngle)
            clamped = -kMoveMaxAngle;
        else
            clamped = (diff >= 0.0f) ? 0.0f : diff;
    }
    const f32 scale =
        (kMoveScaleSlope * (clamped / kMoveMaxAngle) + kMoveScaleBase) / kMoveScaleBase;
    speed *= scale;
    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    player->mField1ae8 = speed;
    player->mField1ae4 = speed;
}

void PlayerMove::updateLeanRate_() {
    auto* player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x02d82148u, player) == 0u) {
        player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
        if (static_cast<f32>(player->mTimer1314) > kMoveEpsilon)
            botw::abi::call<void>(0x037924b4u, &player->mTimer1314);
        else
            player->mFlags844 = static_cast<u32>(player->mFlags844) & ~kPlayerFlag844FallDelay;
    } else {
        player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
        if ((static_cast<u32>(player->mFlags894) & kPlayerFlag894FallTrigger) == 0u) {
            const f32 fall_frames = static_cast<f32>(*detail::ptrOf(mInvalidFallFrame_s));
            if (fall_frames != 0.0f) {
                player->mFlags844 = static_cast<u32>(player->mFlags844) | kPlayerFlag844FallDelay;
                player->mTimer131c = -1.0f;
                player->mTimer1318 = fall_frames - 1.0f;
                player->mTimer1314 = fall_frames - 1.0f;
            }
        } else {
            if (static_cast<f32>(player->mTimer1314) > kMoveEpsilon)
                botw::abi::call<void>(0x037924b4u, &player->mTimer1314);
            else
                player->mFlags844 = static_cast<u32>(player->mFlags844) & ~kPlayerFlag844FallDelay;
        }
    }

    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    const f32 target = (static_cast<f32>(player->mField1ae4) / kMoveLeanDivisor) * kMoveLeanFactor;
    if (static_cast<f32>(mLeanRate) > target) {
        botw::abi::call<u32>(0x02034490u, &mLeanRate, target,
                             kMoveLeanChaseStep * getMoveCoreDeltaTime());
    } else {
        mLeanRate = target;
    }
}

void PlayerMove::calc_() {
    auto* body = botw::abi::call<MoveBodyView*>(0x037966a8u, detail::ptrOf(mActor));
    if (body == nullptr)
        return;

    updateMoveSpeed_(body);
    auto* player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x02da383cu, player);

    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    if (matchesStateName(player, 3u))
        botw::abi::call<void>(0x02d8ba7cu, reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor)),
                              0u);

    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x02d8a680u, player) == 0u) {
        player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
        player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | kPlayerFlag8e0Check;
    } else {
        player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
        player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) & ~kPlayerFlag8e0Check;
    }

    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    if (matchesStateName(player, 6u))
        botw::abi::call<void>(0x02d9e5a4u,
                              reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor)));

    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    if (detail::vcallAt<u32>(player, 0xe8, 0x594) != 0u) {
        if (botw::abi::call<u32>(0x02d95d38u, player) == 0u ||
            static_cast<f32>(player->mField1868) > kMoveEpsilon) {
            botw::abi::call<void>(0x02d90a54u, player,
                                  static_cast<f32>(*detail::ptrOf(mEnergyDash_s)), 0u);
            player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
            if (botw::abi::call<u32>(0x02de42bcu, detail::ptrOf(player->mSub1298), 12u) != 0u) {
                player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
                if (static_cast<f32>(player->mField19d0) != 1.0f &&
                    static_cast<f32>(player->mField1ae4) > 0.10000000149011612f) {
                    botw::abi::call<void>(0x02d908b4u, player,
                                          static_cast<f32>(*detail::ptrOf(mEnergyDashTrig_s)));
                }
            }
        }
    }

    updatePushState_(body);

    if (botw::abi::call<u32>(0x02d82148u,
                             reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor))) != 0u) {
        updateMoveTilt_();
    }

    updateLeanRate_();

    botw::GuestLocal<MoveVec3> out_vec{};
    if (botw::abi::call<u32>(0x0344a538u, body, out_vec.ptr()) != 0u) {
        player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
        player->mBodyVec12c8 = static_cast<f32>(out_vec->x);
        player->mBodyVec12cc = static_cast<f32>(out_vec->y);
        player->mBodyVec12d0 = static_cast<f32>(out_vec->z);
    }

    player = reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x02d89598u, player, static_cast<f32>(player->mBodyVec12cc), 0u);
    botw::abi::call<void>(0x02d6b514u, reinterpret_cast<MovePlayerView*>(detail::ptrOf(mActor)));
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
BOTW_EXPORT(0x02cb4aa0, &PlayerMove::calc_);
BOTW_EXPORT(0x02cb5c78, &PlayerMove::leave_);
BOTW_EXPORT(0x02cb5f5c, &PlayerMove::loadParams_);

BOTW_EXPORT(0x02cb6314, &PlayerMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cb6454, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cb64a8, &PlayerMove::isChangeable);

} // namespace uking::action
