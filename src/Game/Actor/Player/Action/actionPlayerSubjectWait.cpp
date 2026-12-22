// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSubjectWait.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct SubjectWaitPlayerView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x83c - 0x398);
    be<u32> mFlags83c{};
    be<u32> mFlags840{};
    BOTW_PAD(0x844, 0x8dc - 0x844);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    be<u32> mFlags8e4{};
    BOTW_PAD(0x8e8, 0x901 - 0x8e8);
    be<u8> mFlag901{};
    BOTW_PAD(0x902, 0x91c - 0x902);
    sead::SafeString mStr91c{};
    BOTW_PAD(0x924, 0x948 - 0x924);
    sead::SafeString mStr948{};
    BOTW_PAD(0x950, 0x1ae4 - 0x950);
    be<f32> mField1ae4{};
    be<f32> mField1ae8{};
};
BOTW_CHECK_OFFSET(SubjectWaitPlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(SubjectWaitPlayerView, mFlags83c, 0x83c);
BOTW_CHECK_OFFSET(SubjectWaitPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(SubjectWaitPlayerView, mFlag901, 0x901);
BOTW_CHECK_OFFSET(SubjectWaitPlayerView, mStr91c, 0x91c);
BOTW_CHECK_OFFSET(SubjectWaitPlayerView, mStr948, 0x948);
BOTW_CHECK_OFFSET(SubjectWaitPlayerView, mField1ae4, 0x1ae4);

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

bool PlayerSubjectWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490054u, 0x104910f0u, 0x101d9c04u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d9bf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d9be4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d9bd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d9bc4u>>(type);
}

void PlayerSubjectWait::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = reinterpret_cast<SubjectWaitPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x1u;
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x80004u;
    player->mFlags8e4 = static_cast<u32>(player->mFlags8e4) | 0x400000u;
    player->mFlags840 = static_cast<u32>(player->mFlags840) | 0x8000u;

    const f32 val = detail::readGlobal<f32>(0x101d9c38u);
    player->mField1ae4 = val;
    player->mField1ae8 = val;

    if (botw::abi::call<u32>(0x02d94010u, detail::ptrOf(mActor)) != 0u)
        botw::abi::call<void>(0x02d97c40u, detail::ptrOf(mActor), 0u, 0u);

    player = reinterpret_cast<SubjectWaitPlayerView*>(detail::ptrOf(mActor));
    if (static_cast<u8>(player->mFlag901) != 0)
        detail::vcallAt<void>(player, 0xe8, 0x724, 0u);

    player = reinterpret_cast<SubjectWaitPlayerView*>(detail::ptrOf(mActor));
    static constexpr u32 kNames[3] = {0x101d9c14u, 0x101d9c20u, 0x101d9c2cu};
    bool matched = false;
    for (u32 addr : kNames) {
        botw::GuestLocal<sead::SafeString> target(
            reinterpret_cast<const char*>(detail::globalPtr(addr)));
        const auto* cur_as = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::ptrOf(player->mSub394), 1u, 1u);
        if (safeStringsEqual(cur_as, target.ptr())) {
            matched = true;
            break;
        }
    }
    if (matched)
        botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);

    botw::abi::call<void>(0x02d4b14cu, detail::ptrOf(mActor), detail::globalPtr(0x101d9c40u), 0u,
                          detail::readGlobal<f32>(0x101d9c3cu));
}

void PlayerSubjectWait::calc_() {
    botw::GuestLocal<be<u32>> input_state;
    botw::abi::call<void>(0x02e65d74u, input_state.ptr());
    botw::abi::call<void>(0x02d66930u, detail::ptrOf(mActor), input_state.ptr());

    auto* player = reinterpret_cast<SubjectWaitPlayerView*>(detail::ptrOf(mActor));
    if ((static_cast<u32>(player->mFlags83c) & 2u) != 0u &&
        static_cast<f32>(player->mField1ae4) != detail::readGlobal<f32>(0x101d9c38u)) {
        detail::setFinished(this);
        player = reinterpret_cast<SubjectWaitPlayerView*>(detail::ptrOf(mActor));
    }

    botw::abi::call<void>(0x02da0208u, player);
    botw::abi::call<void>(0x02d6add8u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02d7ae1cu, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02d96720u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02d97270u, detail::ptrOf(mActor), 0u);
    if (botw::abi::call<bool>(0x02d95d38u, detail::ptrOf(mActor)))
        return;

    player = reinterpret_cast<SubjectWaitPlayerView*>(detail::ptrOf(mActor));
    const auto* first_as = botw::abi::call<const sead::SafeString*>(0x02d331b4u, player, 0u);
    if (!safeStringsEqual(&player->mStr91c, first_as)) {
        detail::setFinished(this);
        return;
    }

    player = reinterpret_cast<SubjectWaitPlayerView*>(detail::ptrOf(mActor));
    const auto* second_as = botw::abi::call<const sead::SafeString*>(0x02d331b4u, player, 0u);
    if (!safeStringsEqual(&player->mStr948, second_as)) {
        detail::setFinished(this);
    }
}

BOTW_EXPORT(0x02cdecb0, &PlayerSubjectWait::enter_);
BOTW_EXPORT(0x02cdefc0, &PlayerSubjectWait::calc_);
BOTW_EXPORT(0x02cdf500, &PlayerSubjectWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cdf640, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cdec4c, &constructActionWithPad<PlayerSubjectWait, 0x101d9c60u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
