// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayerTreeClimb.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct TreeClimbTargetView {
    BOTW_PAD(0x00, 0x10c);
    sead::Vector3f mPos{};
};
BOTW_CHECK_OFFSET(TreeClimbTargetView, mPos, 0x10c);

struct TreeClimbSubView {
    BOTW_PAD(0x00, 0x68);
    gptr<TreeClimbTargetView> mTarget{};
};
BOTW_CHECK_OFFSET(TreeClimbSubView, mTarget, 0x68);

struct TreeClimbPlayerView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mAS{};
    BOTW_PAD(0x398, 0x544);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    be<u32> mFlags8e4{};
    BOTW_PAD(0x8e8, 0x950);
    sead::Vector3f mDir1238{};
    BOTW_PAD(0x1244, 0x64);
    be<u8> mFlag12a8{};
    BOTW_PAD(0x12a9, 0x1f);
    sead::Vector3f mPos12c8{};
    sead::Vector3f mDir12d4{};
    BOTW_PAD(0x12e0, 0x0c);
    be<u32> mField12ec{};
    BOTW_PAD(0x12f0, 0x7f4);
    be<f32> mField1ae4{};
    be<f32> mField1ae8{};
};
BOTW_CHECK_OFFSET(TreeClimbPlayerView, mAS, 0x394);
BOTW_CHECK_OFFSET(TreeClimbPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(TreeClimbPlayerView, mDir1238, 0x1238);
BOTW_CHECK_OFFSET(TreeClimbPlayerView, mFlag12a8, 0x12a8);
BOTW_CHECK_OFFSET(TreeClimbPlayerView, mPos12c8, 0x12c8);
BOTW_CHECK_OFFSET(TreeClimbPlayerView, mDir12d4, 0x12d4);
BOTW_CHECK_OFFSET(TreeClimbPlayerView, mField12ec, 0x12ec);
BOTW_CHECK_OFFSET(TreeClimbPlayerView, mField1ae4, 0x1ae4);
BOTW_CHECK_OFFSET(TreeClimbPlayerView, mField1ae8, 0x1ae8);

struct PairU32 {
    be<u32> a{};
    be<u32> b{};
};
BOTW_CHECK_SIZE(PairU32, 0x08);

} // namespace

void PlayerTreeClimb::enter_(ksys::act::ai::InlineParamPack* params) {
    const u32 cond = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x5d4);
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* p0 = reinterpret_cast<TreeClimbPlayerView*>(detail::ptrOf(mActor));
    p0->mFlags8e4 = static_cast<u32>(p0->mFlags8e4) | 2u;
    auto* p1 = reinterpret_cast<TreeClimbPlayerView*>(detail::ptrOf(mActor));
    p1->mFlags8dc = static_cast<u32>(p1->mFlags8dc) | 1u;
    auto* p2 = reinterpret_cast<TreeClimbPlayerView*>(detail::ptrOf(mActor));
    p2->mFlags8e0 = static_cast<u32>(p2->mFlags8e0) | 0x200u;

    auto* sub = detail::vcallAt<TreeClimbSubView*>(detail::ptrOf(mActor), 0xe8, 0x83c);
    if (auto* target = detail::ptrOf(sub->mTarget)) {
        auto* p = reinterpret_cast<TreeClimbPlayerView*>(detail::ptrOf(mActor));
        p->mPos12c8.x = static_cast<f32>(target->mPos.x);
        p->mPos12c8.y = static_cast<f32>(target->mPos.y);
        p->mPos12c8.z = static_cast<f32>(target->mPos.z);
        p->mDir12d4.x = static_cast<f32>(p->mDir1238.x);
        p->mDir12d4.z = static_cast<f32>(p->mDir1238.z);
        p->mDir12d4.y = static_cast<f32>(p->mDir1238.y);
        p->mFlag12a8 = 0;
        botw::GuestLocal<be<u32>> out{};
        auto* p_out = reinterpret_cast<TreeClimbPlayerView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x02e65d74u, out.ptr());
        p_out->mField12ec = static_cast<u32>(*out.ptr());
    }

    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101db35cu), 1u,
                          -1.0f);
    if (cond != 0) {
        botw::GuestLocal<be<u32>> ang{};
        botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), ang.ptr());
        const u32 mask =
            static_cast<u32>(*reinterpret_cast<const be<u32>*>(detail::globalPtr(0x1031c9f4u)));
        botw::GuestLocal<be<u32>> flipped((static_cast<u32>(*ang.ptr()) + 0x80000000u) & mask);
        botw::abi::call<void>(0x02d66930u, detail::ptrOf(mActor), flipped.ptr());

        auto* as =
            detail::ptrOf(reinterpret_cast<TreeClimbPlayerView*>(detail::ptrOf(mActor))->mAS);
        botw::GuestLocal<PairU32> zero_pair{};
        zero_pair->a = 0;
        zero_pair->b = 0;
        const f32 cur = botw::abi::call<f32>(0x03712f44u, as, 6u, zero_pair.ptr(), 0u);
        botw::abi::call<void>(0x03713060u, as, 6u, 0u, cur + 180.0f);
    }
    botw::abi::call<void>(0x02d97c40u, detail::ptrOf(mActor), 0u, 0u);
    auto* p_end = reinterpret_cast<TreeClimbPlayerView*>(detail::ptrOf(mActor));
    p_end->mField1ae4 = 0.0f;
    p_end->mField1ae8 = 0.0f;
    void* sub2 = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x83c);
    botw::abi::call<void>(0x0335d680u, sub2);
}

BOTW_EXPORT(0x02ce9a50, &PlayerTreeClimb::enter_);

} // namespace uking::action
