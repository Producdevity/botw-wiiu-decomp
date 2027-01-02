// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWait.h"

#include <array>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct WaitPlayerView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x39c - 0x398);
    gptr<void> mSub39c{};
    BOTW_PAD(0x3a0, 0x83c - 0x3a0);
    be<u32> mFlags83c{};
    be<u32> mFlags840{};
    be<u32> mFlags844{};
    BOTW_PAD(0x848, 0x8dc - 0x848);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    be<u32> mFlags8e4{};
    BOTW_PAD(0x8e8, 0x901 - 0x8e8);
    u8 mState901{};
    BOTW_PAD(0x902, 0x91c - 0x902);
    sead::BufferedSafeString mStr91c{};
    BOTW_PAD(0x928, 0x12aa - 0x928);
    u8 mState12aa{};
    BOTW_PAD(0x12ab, 0x12c8 - 0x12ab);
    be<u32> mField12c8{};
    be<u32> mField12cc{};
    be<u32> mField12d0{};
    BOTW_PAD(0x12d4, 0x12fc - 0x12d4);
    be<f32> mField12fc{};
    be<f32> mField1300{};
    be<f32> mField1304{};
    BOTW_PAD(0x1308, 0x16a0 - 0x1308);
    be<u32> mField16a0{};
    BOTW_PAD(0x16a4, 0x1730 - 0x16a4);
    be<u32> mField1730{};
    be<u32> mField1734{};
    be<u32> mField1738{};
    BOTW_PAD(0x173c, 0x18bc - 0x173c);
    be<u32> mField18bc{};
    be<u32> mField18c0{};
    be<f32> mField18c4{};
    BOTW_PAD(0x18c8, 0x1ac4 - 0x18c8);
    be<f32> mSwimDepth{};
};
BOTW_CHECK_OFFSET(WaitPlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(WaitPlayerView, mSub39c, 0x39c);
BOTW_CHECK_OFFSET(WaitPlayerView, mFlags83c, 0x83c);
BOTW_CHECK_OFFSET(WaitPlayerView, mFlags840, 0x840);
BOTW_CHECK_OFFSET(WaitPlayerView, mFlags844, 0x844);
BOTW_CHECK_OFFSET(WaitPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(WaitPlayerView, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(WaitPlayerView, mFlags8e4, 0x8e4);
BOTW_CHECK_OFFSET(WaitPlayerView, mState901, 0x901);
BOTW_CHECK_OFFSET(WaitPlayerView, mStr91c, 0x91c);
BOTW_CHECK_OFFSET(WaitPlayerView, mState12aa, 0x12aa);
BOTW_CHECK_OFFSET(WaitPlayerView, mField12c8, 0x12c8);
BOTW_CHECK_OFFSET(WaitPlayerView, mField12fc, 0x12fc);
BOTW_CHECK_OFFSET(WaitPlayerView, mField16a0, 0x16a0);
BOTW_CHECK_OFFSET(WaitPlayerView, mField1730, 0x1730);
BOTW_CHECK_OFFSET(WaitPlayerView, mField18bc, 0x18bc);
BOTW_CHECK_OFFSET(WaitPlayerView, mField18c4, 0x18c4);
BOTW_CHECK_OFFSET(WaitPlayerView, mSwimDepth, 0x1ac4);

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

void applyWaitChannelAndHeight(WaitPlayerView* player, f32 height) {
    void* sub78 = detail::readPtr(detail::ptrOf(player->mSub39c), 0x78);
    const u32 count = detail::readField<u32>(sub78, 0x240);
    void* arr = detail::readPtr(sub78, 0x244);
    if (count > 0x15u)
        arr = detail::fieldPtr(arr, 0x54);
    void* elem = detail::readPtr(arr, 0x00);
    const u32 val_bits = detail::readField<u32>(elem, 0x80c);
    player->mField18c4 = height;
    player->mField18c0 = val_bits;
    player->mField18bc = val_bits;
    botw::abi::call<void>(0x03713120u, detail::ptrOf(player->mSub394), 0x42u, 1u, 1u, 0u);
}

} // namespace

void PlayerWait::enter_(ksys::act::ai::InlineParamPack* params) {
    const u32 wait_res = botw::abi::call<u32>(0x02d8f970u, detail::ptrOf(mActor));
    const f32 neg_one = detail::readGlobal<f32>(0x101dc378u);
    const u32 neg_one_bits = detail::readGlobal<u32>(0x101dc378u);

    bool base_entered = false;
    if (wait_res == 0u) {
        auto* player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
        bool apply_channel = true;
        if (((static_cast<u32>(player->mFlags8e0) >> 25) & 1u) == 0u) {
            botw::GuestLocal<sead::SafeString> target(detail::globalPtr<const char>(0x101dc390u));
            const auto* cur = botw::abi::call<const sead::SafeString*>(
                0x0370e458u, detail::ptrOf(player->mSub394), 0u, 0u);
            if (!safeStringsEqual(cur, target.ptr())) {
                botw::abi::call<void>(0x02c64378u, this, params);
                base_entered = true;
                apply_channel = false;
            }
        }
        if (apply_channel) {
            player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
            applyWaitChannelAndHeight(player, neg_one);
        }
    }

    if (!base_entered) {
        botw::abi::call<void>(0x02c64378u, this, params);
    }

    auto* player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 1u | 0x08000000u | 0x10000000u;
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 4u | 0x80u | 0x200u;
    player->mFlags8e4 = static_cast<u32>(player->mFlags8e4) | 0x10u | 0x20u | 0x40u | 0x00400000u |
                        0x2000u | 0x4000u;

    const u32 zero_bits = detail::readGlobal<u32>(0x101dc380u);
    const u32 val_7c_bits = detail::readGlobal<u32>(0x101dc37cu);
    player->mField1730 = val_7c_bits;
    player->mField1734 = val_7c_bits;
    player->mField1738 = neg_one_bits;
    detail::writeField<u32>(player, 0x12fc, zero_bits);
    detail::writeField<u32>(player, 0x1300, zero_bits);
    detail::writeField<u32>(player, 0x1304, neg_one_bits);

    if (botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u) {
        player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
        const u32 val_84_bits = detail::readGlobal<u32>(0x101dc384u);
        player->mField12d0 = zero_bits;
        player->mField12cc = val_84_bits;
        player->mField12c8 = zero_bits;
    }

    detail::writeField<u8>(this, 0x10, 0u);
    botw::abi::call<void>(0x02d699ccu, detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x030ea2f4u, this) != 0u) {
        botw::abi::call<void>(0x02da0e5cu, detail::ptrOf(mActor));
    }

    if (botw::abi::call<u32>(0x02d95cc8u, detail::ptrOf(mActor)) != 0u) {
        player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
        botw::GuestLocal<sead::SafeString> target1(detail::globalPtr<const char>(0x101dc39cu));
        const auto* cur1 = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::ptrOf(player->mSub394), 1u, 0u);
        bool matched = safeStringsEqual(cur1, target1.ptr());
        if (!matched) {
            player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
            botw::GuestLocal<sead::SafeString> target2(detail::globalPtr<const char>(0x101dc3a8u));
            const auto* cur2 = botw::abi::call<const sead::SafeString*>(
                0x0370e458u, detail::ptrOf(player->mSub394), 1u, 0u);
            matched = safeStringsEqual(cur2, target2.ptr());
        }
        if (matched) {
            player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
            botw::GuestLocal<sead::SafeString> as_name(detail::globalPtr<const char>(0x101dc388u));
            botw::abi::call<void>(0x0370dcf8u, detail::ptrOf(player->mSub394), as_name.ptr(), 1u,
                                  0u, 1u, neg_one, neg_one);
        }
    }
}

void PlayerWait::calc_() {
    botw::abi::call<void>(0x02da383cu, detail::ptrOf(mActor));

    auto* player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
    const auto* rune3 = botw::abi::call<const sead::SafeString*>(0x02d331b4u, player, 3u);
    const f32 neg_one = detail::readGlobal<f32>(0x101dc378u);

    if (safeStringsEqual(&player->mStr91c, rune3)) {
        botw::abi::call<void>(0x02d8ba7cu, detail::ptrOf(mActor), 0u);
        if (botw::abi::call<u32>(0x02d8f970u, detail::ptrOf(mActor)) == 0u &&
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x974) != 0u) {
            player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
            applyWaitChannelAndHeight(player, neg_one);
        }
    }

    player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
    const auto* rune6 = botw::abi::call<const sead::SafeString*>(0x02d331b4u, player, 6u);
    if (safeStringsEqual(&player->mStr91c, rune6)) {
        botw::abi::call<void>(0x02d9e5a4u, detail::ptrOf(mActor));
    }

    botw::abi::call<void>(0x02da0e5cu, detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u) {
        botw::abi::call<void>(0x02d7aa70u, detail::ptrOf(mActor));
    }

    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x654) != 0u) {
        botw::GuestLocal<sead::SafeString> str_buf{};
        botw::abi::call<void>(0x02e65d74u, str_buf.ptr());
        botw::abi::call<void>(0x02d66930u, detail::ptrOf(mActor), str_buf.ptr());
    }

    player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x037924b4u, &player->mField1730);

    bool do_turn = false;
    player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
    const u8 prev_turn = player->mState12aa;
    botw::GuestLocal<std::array<be<u32>, 2>> out_vec{};
    const f32 val_1a =
        botw::abi::call<f32>(0x03712f44u, detail::ptrOf(player->mSub394), 0x1au, out_vec.ptr(), 0u);
    const f32 zero = detail::readGlobal<f32>(0x101dc380u);

    if (prev_turn != 0u) {
        if (val_1a == zero) {
            player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
            player->mState12aa = 0u;
        } else {
            do_turn = true;
        }
    } else if (std::fabs(val_1a) > detail::readGlobal<f32>(0x101dc3b8u)) {
        do_turn = true;
        player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
        player->mState12aa = 1u;
    }

    player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
    bool cond_468 = (detail::vcallAt<u32>(player, 0xe8, 0xb3c) != 0u);
    if (!cond_468) {
        cond_468 = !(detail::vcallAt<u32>(player, 0xe8, 0x59c) != 0u &&
                     ((static_cast<u32>(player->mFlags83c) >> 30) & 1u) == 0u);
    }

    bool do_turn_action = false;
    if (cond_468) {
        player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
        do_turn_action = ((static_cast<u32>(player->mFlags840) >> 8) & 1u) != 0u &&
                         player->mState901 == 0u && do_turn;
    } else {
        do_turn_action = do_turn;
    }

    player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
    if (do_turn_action) {
        botw::abi::call<void>(0x02d7edbcu, player);
    } else {
        botw::abi::call<void>(0x02d4b63cu, player, neg_one);
    }

    player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
    if (static_cast<f32>(player->mField12fc) > detail::readGlobal<f32>(0x101dc3bcu)) {
        botw::abi::call<void>(0x037130a8u, detail::ptrOf(player->mSub394), 0u, 1u, 0u, zero);
        player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x037924b4u, &player->mField12fc);
    } else {
        detail::writeField<u8>(this, 0x10, 1u);
    }

    player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
    if (((static_cast<u32>(player->mFlags844) >> 7) & 1u) != 0u) {
        if (!(static_cast<f32>(player->mSwimDepth) > detail::readGlobal<f32>(0x101dc3c0u))) {
            player->mFlags844 = static_cast<u32>(player->mFlags844) & ~0x80u;
        } else {
            botw::GuestLocal<be<u32>> out_time{};
            botw::abi::call<void>(0x02d5a5d8u, player, out_time.ptr());
            const u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
            botw::GuestLocal<be<u32>> arg_a(
                (static_cast<u32>(player->mField16a0) - static_cast<u32>(*out_time)) & mask);
            botw::GuestLocal<be<u32>> arg_b(mask & 0x20000000u);
            if (botw::abi::call<u32>(0x02d69d4cu, player, arg_a.ptr(), arg_b.ptr()) != 0u) {
                player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
                player->mFlags844 = static_cast<u32>(player->mFlags844) & ~0x80u;
            }
        }
    }

    if (void* phys_body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) {
        botw::GuestLocal<std::array<be<u32>, 3>> normal{};
        if (botw::abi::call<u32>(0x0344a538u, phys_body, normal.ptr()) != 0u) {
            player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
            player->mField12c8 = (*normal)[0];
            player->mField12cc = (*normal)[1];
            player->mField12d0 = (*normal)[2];
        }
        player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x02d89598u, player, 0u, detail::readField<f32>(player, 0x12cc));
    }

    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

void PlayerWait::leave_() {
    const f32 f1 = detail::readGlobal<f32>(0x101dc378u);
    auto* player = reinterpret_cast<WaitPlayerView*>(detail::ptrOf(mActor));
    player->mFlags844 = static_cast<u32>(player->mFlags844) & ~0x80u;

    const u32 f0_bits = detail::readGlobal<u32>(0x101dc380u);
    player->mField18c4 = f1;
    player->mField18c0 = f0_bits;
    player->mField18bc = f0_bits;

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

BOTW_EXPORT(0x02cefbe0, &PlayerWait::enter_);
BOTW_EXPORT(0x02cf006c, &PlayerWait::calc_);
BOTW_EXPORT(0x02cf0610, &PlayerWait::leave_);
BOTW_EXPORT(0x02cf0c8c, &PlayerWait::isChangeable);
BOTW_EXPORT(0x02cf0af8, &PlayerWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cf0c38, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cefb7c, &constructActionWithPad<PlayerWait, 0x101dc3f0u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
