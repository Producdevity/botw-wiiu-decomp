// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerHell.h"

#include <array>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct HellTimePair {
    be<u32> mWord0{};
    be<u32> mWord4{};
};
BOTW_CHECK_SIZE(HellTimePair, 0x08);

struct HellBodyView {
    BOTW_PAD(0x00, 0xe8);
    be<u32> mFlagsE8{};
    BOTW_PAD(0xec, 0x1cc - 0xec);
    be<f32> mField1cc{};
};
BOTW_CHECK_OFFSET(HellBodyView, mFlagsE8, 0xe8);
BOTW_CHECK_OFFSET(HellBodyView, mField1cc, 0x1cc);

struct HellPlayerView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x844 - 0x398);
    be<u32> mFlags844{};
    BOTW_PAD(0x848, 0x850 - 0x848);
    be<u32> mFlags850{};
    BOTW_PAD(0x854, 0x898 - 0x854);
    u8 mLock898[0x3c]{};
    be<u32> mFlags8d4{};
    BOTW_PAD(0x8d8, 0x4);
    be<u32> mFlags8dc{};
    BOTW_PAD(0x8e0, 0x4);
    be<u32> mFlags8e4{};
    BOTW_PAD(0x8e8, 0x908 - 0x8e8);
    be<s32> mField908{};
    BOTW_PAD(0x90c, 0x12a8 - 0x90c);
    u8 mFlag12a8{};
    BOTW_PAD(0x12a9, 0x1ae4 - 0x12a9);
    be<u32> mField1ae4{};
    be<u32> mField1ae8{};
};
BOTW_CHECK_OFFSET(HellPlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(HellPlayerView, mFlags844, 0x844);
BOTW_CHECK_OFFSET(HellPlayerView, mFlags850, 0x850);
BOTW_CHECK_OFFSET(HellPlayerView, mLock898, 0x898);
BOTW_CHECK_OFFSET(HellPlayerView, mFlags8d4, 0x8d4);
BOTW_CHECK_OFFSET(HellPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(HellPlayerView, mFlags8e4, 0x8e4);
BOTW_CHECK_OFFSET(HellPlayerView, mField908, 0x908);
BOTW_CHECK_OFFSET(HellPlayerView, mFlag12a8, 0x12a8);
BOTW_CHECK_OFFSET(HellPlayerView, mField1ae4, 0x1ae4);
BOTW_CHECK_OFFSET(HellPlayerView, mField1ae8, 0x1ae8);

bool safeStringsEqual(const sead::SafeString* lhs, const sead::SafeString* rhs) {
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    const char* a_init = detail::ptrOf(lhs->mStringTop);
    detail::vcallAt<void>(rhs, 0x04, 0x1c);
    const char* b = detail::ptrOf(rhs->mStringTop);
    if (a_init == b)
        return true;
    const char* a = detail::ptrOf(lhs->mStringTop);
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

void PlayerHell::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);

    auto* player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x80000000u;
    player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8e4 = static_cast<u32>(player->mFlags8e4) | 0x80u;
    player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8e4 = static_cast<u32>(player->mFlags8e4) | 0x100u;

    botw::abi::call<void>(0x0359baa8u, detail::ptrOf(mActor), detail::globalPtr(0x101d0514u), 0u);

    player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
    s32 hell_type = static_cast<s32>(player->mField908);
    if (hell_type == 0) {
        botw::abi::call<void>(0x0359baa8u, player, detail::globalPtr(0x101d0504u), 0u);
        player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
        hell_type = static_cast<s32>(player->mField908);
    } else if (hell_type == 3) {
        botw::abi::call<void>(0x0359baa8u, player, detail::globalPtr(0x101d050cu), 0u);
        player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
        hell_type = static_cast<s32>(player->mField908);
    }

    const u32 zero_bits = detail::readGlobal<u32>(0x101d04fcu);
    const f32 blend_time = detail::readGlobal<f32>(0x101d0500u);
    if (hell_type == 2) {
        botw::abi::call<void>(0x02d4b8bcu, player, detail::globalPtr(0x101d0544u));
        player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
        player->mFlags844 = static_cast<u32>(player->mFlags844) | 0x80000000u;
        if (botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u) {
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101d051cu), 1u, blend_time);
        }
        player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
        player->mField1ae4 = zero_bits;
        player->mField1ae8 = zero_bits;
        if (auto* body = botw::abi::call<HellBodyView*>(0x037966a8u, detail::ptrOf(mActor));
            body != nullptr) {
            body->mFlagsE8 = static_cast<u32>(body->mFlagsE8) & ~0x8u;
        }
    }

    if (!detail::readBool(*detail::ptrOf(mIsNoDamage_d))) {
        constexpr std::array<u32, 5> kAnimNames = {
            0x101d052cu, 0x101d0560u, 0x101d0570u, 0x101d0538u, 0x101d0580u,
        };
        bool matched = false;
        for (u32 addr : kAnimNames) {
            botw::GuestLocal<sead::SafeString> target(sead::SafeString::fromGuestAddr(addr));
            player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
            const auto* cur = botw::abi::call<const sead::SafeString*>(
                0x0370e458u, detail::ptrOf(player->mSub394), 0u, 0u);
            if (safeStringsEqual(cur, target.ptr())) {
                matched = true;
                break;
            }
        }
        if (matched) {
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101d0524u), 1u, blend_time);
        }
    } else if (botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u) {
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d0554u),
                              1u, blend_time);
        player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
        player->mField1ae4 = zero_bits;
        player->mField1ae8 = zero_bits;
    }

    player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
    player->mFlag12a8 = 0u;
}

void PlayerHell::calc_() {
    if (botw::abi::call<u32>(0x02d32f64u, detail::ptrOf(mActor)) == 0u)
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));

    auto* player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x030bb668u, player->mLock898);
    player->mFlags8d4 = static_cast<u32>(player->mFlags8d4) | 0x8u;
    botw::abi::call<void>(0x030bb69cu, player->mLock898);

    player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
    if (player->mFlag12a8 != 0u) {
        setFinished();
        return;
    }

    auto* body = botw::abi::call<HellBodyView*>(0x037966a8u, player);
    const u32 is_water = botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor));
    const u32 zero_bits = detail::readGlobal<u32>(0x101d04fcu);
    const f32 zero_f = detail::readGlobal<f32>(0x101d04fcu);

    if (is_water != 0u) {
        player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
        const f32 blend_time = detail::readGlobal<f32>(0x101d0500u);
        if (static_cast<s32>(player->mField908) == 2) {
            if (static_cast<f32>(body->mField1cc) < detail::readGlobal<f32>(0x101e5f90u)) {
                botw::GuestLocal<sead::SafeString> target(
                    sead::SafeString::fromGuestAddr(0x101d058cu));
                const auto* cur = botw::abi::call<const sead::SafeString*>(
                    0x0370e458u, detail::ptrOf(player->mSub394), 0u, 0u);
                if (!safeStringsEqual(cur, target.ptr())) {
                    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                          detail::globalPtr(0x101d058cu), 1u, blend_time);
                    player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
                    player->mField1ae4 = zero_bits;
                    player->mField1ae8 = zero_bits;
                }
            }
        } else {
            constexpr std::array<u32, 4> kWaterAnims = {
                0x101d0594u,
                0x101d058cu,
                0x101d059cu,
                0x101d05acu,
            };
            bool matched = false;
            for (u32 addr : kWaterAnims) {
                botw::GuestLocal<sead::SafeString> target(sead::SafeString::fromGuestAddr(addr));
                player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
                const auto* cur = botw::abi::call<const sead::SafeString*>(
                    0x0370e458u, detail::ptrOf(player->mSub394), 0u, 0u);
                if (safeStringsEqual(cur, target.ptr())) {
                    matched = true;
                    break;
                }
            }
            if (!matched) {
                player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
                player->mField1ae8 = zero_bits;
                player->mField1ae4 = zero_bits;
                botw::abi::call<void>(0x0344ae90u, body, detail::globalPtr(0x10549dd0u));
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101d05acu), 1u, blend_time);
                void* cam = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x83c);
                botw::abi::call<void>(0x0335d224u, cam, detail::globalPtr(0x10549dd0u),
                                      detail::globalPtr(0x10549dd0u), 0u);
            }
        }
    }

    const void* global_mgr = detail::readGlobalPtr(0x1047e650u);
    const u32 count = detail::readField<u32>(global_mgr, 0x14);
    const gptr<void>* entries = detail::readPtr<const gptr<void>>(global_mgr, 0x18);
    void* entry = detail::ptrOf(entries[count > 0x45u ? 0x45u : 0u]);
    using HellMgrType = sead::RuntimeTypeInfo::TypeNode<0x10486f94u, 0x10488388u, 0x101d04ccu>;
    const auto* type = HellMgrType::get();
    if (entry != nullptr && !detail::vcallAt<bool>(entry, 0x0c, 0x14, type))
        entry = nullptr;

    if (botw::abi::call<u32>(0x03a3e880u, entry) == 0u)
        return;

    player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8e4 = static_cast<u32>(player->mFlags8e4) | 0x400u;

    if (botw::abi::call<u32>(0x02d32f64u, detail::ptrOf(mActor)) != 0u) {
        void* cam = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x83c);
        botw::abi::call<void>(0x0335d250u, cam);
        botw::GuestLocal<be<s32>> mode1(1);
        botw::abi::call<void>(0x0344a898u, body, mode1.ptr());
        botw::abi::call<void>(0x0344ae90u, body, detail::globalPtr(0x10549dd0u));
        botw::abi::call<void>(0x0344a37cu, body, zero_f);
        botw::GuestLocal<be<s32>> mode3(3);
        botw::abi::call<void>(0x0344a898u, body, mode3.ptr());
        return;
    }

    player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
    player->mFlag12a8 = 1u;

    if (!detail::readBool(*detail::ptrOf(mIsNoDamage_d))) {
        player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
        player->mFlags850 = static_cast<u32>(player->mFlags850) | 2u;
        botw::abi::call<void>(0x03713060u, detail::ptrOf(player->mSub394), 9u, 0u, zero_f);
        player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x0371143cu, detail::ptrOf(player->mSub394));
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d059cu),
                              1u, zero_f);
    } else {
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d0594u),
                              1u, zero_f);
    }

    const auto* src_pair = detail::globalPtr<const HellTimePair>(0x101d0474u);
    for (u32 slot : {0u, 1u}) {
        botw::GuestLocal<HellTimePair> pair{};
        pair->mWord0 = static_cast<u32>(src_pair->mWord0);
        pair->mWord4 = static_cast<u32>(src_pair->mWord4);
        player = reinterpret_cast<HellPlayerView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x0370e720u, detail::ptrOf(player->mSub394), slot, 0u, pair.ptr(),
                              zero_f);
    }
    botw::abi::call<void>(0x02d6dbf4u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x0344a37cu, body, zero_f);
    setFinished();
}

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

BOTW_EXPORT(0x02c965ec, &PlayerHell::enter_);
BOTW_EXPORT(0x02c96b14, &PlayerHell::calc_);
BOTW_EXPORT(0x02c97290, &PlayerHell::leave_);
BOTW_EXPORT(0x02c97478, &PlayerHell::loadParams_);
BOTW_EXPORT(0x02c97a78, &PlayerHell::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c97bb8, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c96580, &constructActionWithPad<PlayerHell, 0x101d05f4u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
