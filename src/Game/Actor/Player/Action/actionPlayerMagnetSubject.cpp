// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerMagnetSubject.h"

#include <array>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct MagnetSubjectPlayerView {
    BOTW_PAD(0x00, 0xfc);
    be<u32> mFieldFc{};
    BOTW_PAD(0x100, 0x394 - 0x100);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x4fc - 0x398);
    gptr<be<u32>> mSub4fc{};
    BOTW_PAD(0x500, 0x8dc - 0x500);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    be<u32> mFlags8e4{};
    BOTW_PAD(0x8e8, 0x91c - 0x8e8);
    sead::BufferedSafeString mStr91c{};
    BOTW_PAD(0x928, 0x1298 - 0x928);
    gptr<void> mSub1298{};
    BOTW_PAD(0x129c, 0x12a8 - 0x129c);
    be<u8> mState12a8{};
    be<u8> mState12a9{};
    be<u8> mState12aa{};
    BOTW_PAD(0x12ab, 0x0d);
    be<f32> mParam12b8{};
    be<f32> mParam12bc{};
    be<f32> mParam12c0{};
    be<f32> mParam12c4{};
    BOTW_PAD(0x12c8, 0x1ac4 - 0x12c8);
    be<f32> mSwimDepth{};
    BOTW_PAD(0x1ac8, 0x1ae4 - 0x1ac8);
    be<f32> mSpeedA{};
    BOTW_PAD(0x1ae8, 0x1b1c - 0x1ae8);
    be<f32> mMagnetVal{};
};
BOTW_CHECK_OFFSET(MagnetSubjectPlayerView, mFieldFc, 0xfc);
BOTW_CHECK_OFFSET(MagnetSubjectPlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(MagnetSubjectPlayerView, mSub4fc, 0x4fc);
BOTW_CHECK_OFFSET(MagnetSubjectPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(MagnetSubjectPlayerView, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(MagnetSubjectPlayerView, mFlags8e4, 0x8e4);
BOTW_CHECK_OFFSET(MagnetSubjectPlayerView, mStr91c, 0x91c);
BOTW_CHECK_OFFSET(MagnetSubjectPlayerView, mSub1298, 0x1298);
BOTW_CHECK_OFFSET(MagnetSubjectPlayerView, mState12a8, 0x12a8);
BOTW_CHECK_OFFSET(MagnetSubjectPlayerView, mParam12b8, 0x12b8);
BOTW_CHECK_OFFSET(MagnetSubjectPlayerView, mSwimDepth, 0x1ac4);
BOTW_CHECK_OFFSET(MagnetSubjectPlayerView, mSpeedA, 0x1ae4);
BOTW_CHECK_OFFSET(MagnetSubjectPlayerView, mMagnetVal, 0x1b1c);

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

void copyToBufferedSafeString(sead::BufferedSafeString* dst, const sead::SafeString* src, u8 nul) {
    char* dst_top = const_cast<char*>(detail::ptrOf(dst->mStringTop));
    detail::vcallAt<void>(src, 0x04, 0x1c);
    const char* src_top = detail::ptrOf(src->mStringTop);
    if (dst_top == src_top)
        return;

    detail::vcallAt<void>(src, 0x04, 0x1c);
    src_top = detail::ptrOf(src->mStringTop);
    s32 len = 0;
    while (static_cast<u8>(src_top[len]) != nul) {
        ++len;
        if (len > 0x80000) {
            len = 0;
            break;
        }
    }
    const s32 buf_size = static_cast<s32>(dst->mBufferSize);
    if (len >= buf_size)
        len = buf_size - 1;
    botw::abi::call<void>(0x04004fd0u, dst_top, src_top, static_cast<u32>(len), 0u);
    dst_top[len] = static_cast<char>(nul);
}

} // namespace

void PlayerMagnetSubject::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = reinterpret_cast<MagnetSubjectPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 1u | 0x08000000u;
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 4u;
    player->mFlags8e4 = static_cast<u32>(player->mFlags8e4) | 0x00400000u | 0x20u;
    botw::abi::call<void>(0x02cb0070u, this);
    botw::abi::call<void>(0x02d4b14cu, player, detail::globalPtr(0x101d41ecu), 0u, -1.0f);
    f32 val = 0.0f;
    if (void* mgr = detail::readGlobalPtr(0x10467be0u)) {
        val = botw::abi::call<f32>(0x02e2a238u, mgr, 0.0f);
    }
    player->mMagnetVal = val;
    player->mState12a8 = 0;
    player->mState12a9 = 0;
    player->mState12aa = 0;
    player->mParam12b8 = 0.0f;
    player->mParam12bc = 0.0f;
    player->mParam12c0 = 0.0f;
    player->mParam12c4 = 0.0f;
}

void PlayerMagnetSubject::calc_() {
    void* magne_mgr = detail::readGlobalPtr(0x10467be0u);
    if (magne_mgr == nullptr) {
        setFinished();
        return;
    }

    auto* player = reinterpret_cast<MagnetSubjectPlayerView*>(detail::ptrOf(mActor));
    botw::GuestLocal<sead::SafeString> wait_name(detail::globalPtr<const char>(0x101d4208u));
    const auto* cur_as = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::ptrOf(player->mSub394), 1u, 1u);
    const f32 neg_one = detail::readGlobal<f32>(0x101d41d4u);

    if (safeStringsEqual(cur_as, wait_name.ptr())) {
        player = reinterpret_cast<MagnetSubjectPlayerView*>(detail::ptrOf(mActor));
        if (botw::abi::call<u32>(0x0370e3bcu, detail::ptrOf(player->mSub394), 1u, 1u) != 0u) {
            botw::abi::call<void>(0x02d4b14cu, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101d421cu), 0u, neg_one);
            botw::abi::call<void>(0x02d9f034u, detail::ptrOf(mActor));
            player = reinterpret_cast<MagnetSubjectPlayerView*>(detail::ptrOf(mActor));
            player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x00400000u;
            player->mState12a9 = 1u;
        }
    }

    player = reinterpret_cast<MagnetSubjectPlayerView*>(detail::ptrOf(mActor));
    if (static_cast<u8>(player->mState12a9) != 0u && static_cast<u8>(player->mState12a8) == 0u) {
        if (botw::abi::call<u32>(0x02d35a28u, player) != 0u ||
            botw::abi::call<u32>(0x02de42bcu, detail::ptrOf(player->mSub1298), 0x0eu) != 0u) {
            botw::abi::call<void>(0x02d9a348u, detail::ptrOf(mActor));
            player = reinterpret_cast<MagnetSubjectPlayerView*>(detail::ptrOf(mActor));
            player->mState12a8 = 1u;
        }
    }

    if (botw::abi::call<u32>(0x02e29840u, detail::readGlobalPtr(0x10467be0u)) != 0u) {
        botw::GuestLocal<be<u32>> arg_val(8u);
        player = reinterpret_cast<MagnetSubjectPlayerView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x02d9bd34u, player, 1u, arg_val.ptr(),
                              static_cast<f32>(player->mMagnetVal));
    }

    player = reinterpret_cast<MagnetSubjectPlayerView*>(detail::ptrOf(mActor));
    botw::GuestLocal<sead::SafeString> wait_name2(detail::globalPtr<const char>(0x101d4208u));
    const auto* cur_as2 = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::ptrOf(player->mSub394), 1u, 1u);
    const f32 depth_thresh = detail::readGlobal<f32>(0x101d4200u);

    bool check_turn = false;
    player = reinterpret_cast<MagnetSubjectPlayerView*>(detail::ptrOf(mActor));
    if (safeStringsEqual(cur_as2, wait_name2.ptr()) &&
        !(static_cast<f32>(player->mSwimDepth) > depth_thresh)) {
        botw::abi::call<void>(0x02d9e8ccu, player);
        botw::abi::call<void>(0x02d7a7d4u, detail::ptrOf(mActor));
        check_turn = (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x60c) == 0u);
    } else {
        if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x60c) == 0u) {
            botw::abi::call<void>(0x02da0208u, detail::ptrOf(mActor));
        }
        botw::abi::call<void>(0x02d7a7d4u, detail::ptrOf(mActor));
        check_turn = (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x60c) == 0u);
    }

    bool do_turn = false;
    const f32 zero = detail::readGlobal<f32>(0x101d41c8u);
    if (check_turn && botw::abi::call<u32>(0x02e29840u, magne_mgr) != 0u) {
        player = reinterpret_cast<MagnetSubjectPlayerView*>(detail::ptrOf(mActor));
        const f32 stick_dir = botw::abi::call<f32>(0x02de41bcu, detail::ptrOf(player->mSub1298));
        if (stick_dir != zero) {
            player = reinterpret_cast<MagnetSubjectPlayerView*>(detail::ptrOf(mActor));
            const u8 prev_turn = static_cast<u8>(player->mState12aa);
            botw::GuestLocal<std::array<be<u32>, 2>> out_vec{};
            const f32 val_1a = botw::abi::call<f32>(0x03712f44u, detail::ptrOf(player->mSub394),
                                                    0x1au, out_vec.ptr());
            if (prev_turn != 0u) {
                if (val_1a == zero) {
                    player = reinterpret_cast<MagnetSubjectPlayerView*>(detail::ptrOf(mActor));
                    player->mState12aa = 0u;
                } else {
                    do_turn = true;
                }
            } else if (std::fabs(val_1a) > detail::readGlobal<f32>(0x101d4204u)) {
                do_turn = true;
                player = reinterpret_cast<MagnetSubjectPlayerView*>(detail::ptrOf(mActor));
                player->mState12aa = 1u;
            }
        }
    }

    player = reinterpret_cast<MagnetSubjectPlayerView*>(detail::ptrOf(mActor));
    if (!(static_cast<f32>(player->mSwimDepth) > depth_thresh) &&
        static_cast<f32>(player->mSpeedA) == zero && do_turn) {
        botw::abi::call<void>(0x02d7edbcu, player);
        botw::abi::call<void>(0x02cb0070u, this);
    } else {
        botw::abi::call<void>(0x02d4b63cu, player, neg_one);
        botw::abi::call<void>(0x02cb0070u, this);
    }

    if (void* mgr2 = detail::readGlobalPtr(0x10463798u)) {
        if (botw::abi::call<u32>(0x02e29840u, detail::readGlobalPtr(0x10467be0u)) == 0u &&
            (((detail::readField<u32>(mgr2, 0x4c) >> 4) & 1u) == 0u ||
             botw::abi::call<u32>(0x02a2d920u, mgr2, 2u) == 0u)) {
            setFinished();
        }
        if (botw::abi::call<u32>(0x02a2d920u, mgr2, 2u) == 0u) {
            setFinished();
        }
    }

    player = reinterpret_cast<MagnetSubjectPlayerView*>(detail::ptrOf(mActor));
    if (static_cast<u32>(player->mFieldFc) != 0u ||
        (detail::ptrOf(player->mSub4fc) != nullptr &&
         ((static_cast<u32>(*detail::ptrOf(player->mSub4fc)) >> 17) & 1u) != 0u)) {
        setFinished();
        player = reinterpret_cast<MagnetSubjectPlayerView*>(detail::ptrOf(mActor));
    }

    const auto* rune5 = botw::abi::call<const sead::SafeString*>(0x02d331b4u, player, 5u);
    if (!safeStringsEqual(&player->mStr91c, rune5)) {
        setFinished();
    }

    if (botw::abi::call<u32>(0x02d95cc8u, detail::ptrOf(mActor)) != 0u) {
        setFinished();
    }

    player = reinterpret_cast<MagnetSubjectPlayerView*>(detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x02de42bcu, detail::ptrOf(player->mSub1298), 0x0du) != 0u) {
        botw::abi::call<void>(0x02d9a348u, detail::ptrOf(mActor));
        setFinished();
    }

    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

void PlayerMagnetSubject::leave_() {
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    void* mgr = detail::readGlobalPtr(0x10463798u);
    if (mgr != nullptr && ((detail::readField<u32>(mgr, 0x4c) >> 4) & 1u) != 0u &&
        botw::abi::call<u32>(0x02a2d920u, mgr, 2u) != 0u) {
        auto* player = reinterpret_cast<MagnetSubjectPlayerView*>(detail::ptrOf(mActor));
        const auto* rune6 = botw::abi::call<const sead::SafeString*>(0x02d331b4u, player, 6u);
        copyToBufferedSafeString(&player->mStr91c, rune6, nul);
    } else {
        auto* player = reinterpret_cast<MagnetSubjectPlayerView*>(detail::ptrOf(mActor));
        const auto* rune5 = botw::abi::call<const sead::SafeString*>(0x02d331b4u, player, 5u);
        if (safeStringsEqual(&player->mStr91c, rune5)) {
            player = reinterpret_cast<MagnetSubjectPlayerView*>(detail::ptrOf(mActor));
            const auto* rune0 = botw::abi::call<const sead::SafeString*>(0x02d331b4u, player, 0u);
            copyToBufferedSafeString(&player->mStr91c, rune0, nul);
        }
    }

    auto* player = reinterpret_cast<MagnetSubjectPlayerView*>(detail::ptrOf(mActor));
    botw::GuestLocal<sead::SafeString> target1(detail::globalPtr<const char>(0x101d422cu));
    const auto* cur1 = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::ptrOf(player->mSub394), 1u, 1u);
    bool matched = safeStringsEqual(cur1, target1.ptr());
    if (!matched) {
        player = reinterpret_cast<MagnetSubjectPlayerView*>(detail::ptrOf(mActor));
        botw::GuestLocal<sead::SafeString> target2(detail::globalPtr<const char>(0x101d4240u));
        const auto* cur2 = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::ptrOf(player->mSub394), 1u, 1u);
        matched = safeStringsEqual(cur2, target2.ptr());
    }
    if (matched) {
        botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
    }

    if (botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor)) != 0u) {
        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0u);
    }

    botw::abi::call<void>(0x02d4b63cu, detail::ptrOf(mActor), detail::readGlobal<f32>(0x101d41d4u));
    player = reinterpret_cast<MagnetSubjectPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) & ~0x00400000u;
}

void PlayerMagnetSubject::loadParams_() { getStaticParam(&mDRCEnergy_s, "DRCEnergy"); }

bool PlayerMagnetSubject::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffb0u, 0x10491050u, 0x101d41b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d41a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d4198u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d4188u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d4178u>>(type);
}

bool PlayerMagnetSubject::isChangeable() const { return false; }

bool PlayerMagnetSubject::isFailed() const {
    constexpr u32 kMagneCatchMgr = 0x10467be0u;
    constexpr u32 kIsReleased = 0x02e2a01cu;
    auto* mgr = detail::readGlobalPtr(kMagneCatchMgr);
    return mgr != nullptr && botw::abi::call<u32>(kIsReleased, mgr) != 0u;
}

BOTW_EXPORT(0x02cb07cc, &PlayerMagnetSubject::enter_);
BOTW_EXPORT(0x02cb08e8, &PlayerMagnetSubject::calc_);
BOTW_EXPORT(0x02cb1334, &PlayerMagnetSubject::loadParams_);

BOTW_EXPORT(0x02cb162c, &PlayerMagnetSubject::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cb176c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cb17c0, &PlayerMagnetSubject::isChangeable);

BOTW_EXPORT(0x02caffb4,
            &constructActionWithPad<PlayerMagnetSubject, 0x101d4264u, 0x02c6430cu, 0x4u>);
BOTW_EXPORT(0x02cb0020, &PlayerMagnetSubject::isFailed);

} // namespace uking::action
