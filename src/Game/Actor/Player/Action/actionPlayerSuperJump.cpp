// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSuperJump.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct SuperJumpSubActorView {
    BOTW_PAD(0x00, 0x3d8);
    gptr<void> mTransceiverId{};
};
BOTW_CHECK_OFFSET(SuperJumpSubActorView, mTransceiverId, 0x3d8);

struct SuperJumpWindView {
    BOTW_PAD(0x00, 0x114);
    be<f32> mWindScale{};
};
BOTW_CHECK_OFFSET(SuperJumpWindView, mWindScale, 0x114);

struct SuperJumpParamEntry {
    BOTW_PAD(0x00, 0x6dc);
    be<f32> mRechargeTime{};
    BOTW_PAD(0x6e0, 0x96c - 0x6e0);
    be<s32> mMaxCount{};
};
BOTW_CHECK_OFFSET(SuperJumpParamEntry, mRechargeTime, 0x6dc);
BOTW_CHECK_OFFSET(SuperJumpParamEntry, mMaxCount, 0x96c);

struct SuperJumpSub78View {
    BOTW_PAD(0x00, 0x240);
    be<u32> mCount{};
    gptr<gptr<SuperJumpParamEntry>> mEntries{};
};
BOTW_CHECK_OFFSET(SuperJumpSub78View, mCount, 0x240);
BOTW_CHECK_OFFSET(SuperJumpSub78View, mEntries, 0x244);

struct SuperJumpSub39cView {
    BOTW_PAD(0x00, 0x78);
    gptr<SuperJumpSub78View> mSub78{};
};
BOTW_CHECK_OFFSET(SuperJumpSub39cView, mSub78, 0x78);

struct SuperJumpPlayerView {
    BOTW_PAD(0x00, 0x260);
    be<f32> mVelY{};
    BOTW_PAD(0x264, 0x394 - 0x264);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x04);
    gptr<SuperJumpSub39cView> mSub39c{};
    BOTW_PAD(0x3a0, 0x8dc - 0x3a0);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    BOTW_PAD(0x8e4, 0x08);
    be<u32> mFlags8ec{};
    BOTW_PAD(0x8f0, 0x123c - 0x8f0);
    be<f32> mPosY{};
    BOTW_PAD(0x1240, 0x12b8 - 0x1240);
    be<f32> mStartPosY{};
    BOTW_PAD(0x12bc, 0x16ea - 0x12bc);
    be<u8> mFlag16ea{};
    BOTW_PAD(0x16eb, 0x09);
    be<s32> mRemainCount{};
    BOTW_PAD(0x16f8, 0x1820 - 0x16f8);
    be<f32> mRechargeTimer0{};
    be<f32> mRechargeTimer1{};
    be<f32> mRechargeTimer2{};
    BOTW_PAD(0x182c, 0x1ae4 - 0x182c);
    be<f32> mField1ae4{};
    be<f32> mField1ae8{};
    BOTW_PAD(0x1aec, 0x234c - 0x1aec);
    u8 mSub234c[0x10]{};
};
BOTW_CHECK_OFFSET(SuperJumpPlayerView, mVelY, 0x260);
BOTW_CHECK_OFFSET(SuperJumpPlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(SuperJumpPlayerView, mSub39c, 0x39c);
BOTW_CHECK_OFFSET(SuperJumpPlayerView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(SuperJumpPlayerView, mFlags8ec, 0x8ec);
BOTW_CHECK_OFFSET(SuperJumpPlayerView, mPosY, 0x123c);
BOTW_CHECK_OFFSET(SuperJumpPlayerView, mStartPosY, 0x12b8);
BOTW_CHECK_OFFSET(SuperJumpPlayerView, mFlag16ea, 0x16ea);
BOTW_CHECK_OFFSET(SuperJumpPlayerView, mRemainCount, 0x16f4);
BOTW_CHECK_OFFSET(SuperJumpPlayerView, mRechargeTimer0, 0x1820);
BOTW_CHECK_OFFSET(SuperJumpPlayerView, mField1ae4, 0x1ae4);
BOTW_CHECK_OFFSET(SuperJumpPlayerView, mSub234c, 0x234c);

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

bool PlayerSuperJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049005cu, 0x104910f8u, 0x101d9f70u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d9f60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d9f40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d9f30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d9f20u>>(type);
}

void PlayerSuperJump::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = reinterpret_cast<SuperJumpPlayerView*>(detail::ptrOf(mActor));
    player->mFlags8dc = static_cast<u32>(player->mFlags8dc) | 0x8002u;
    player->mFlags8e0 = static_cast<u32>(player->mFlags8e0) | 0x1004u;
    player->mFlags8ec = static_cast<u32>(player->mFlags8ec) & ~1u;
    player->mFlag16ea = 0;

    const f32 blend = detail::readGlobal<f32>(0x101d9f80u);
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d9f8cu), 1u,
                          blend);

    const f32 val = detail::readGlobal<f32>(0x101d9f84u);
    player = reinterpret_cast<SuperJumpPlayerView*>(detail::ptrOf(mActor));
    player->mField1ae4 = val;
    player->mField1ae8 = val;

    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02d97c40u, detail::ptrOf(mActor), 0u, 0u);

    player = reinterpret_cast<SuperJumpPlayerView*>(detail::ptrOf(mActor));
    void* sub_obj = botw::abi::call<void*>(0x0378de50u, player->mSub234c, 0u, 0u);
    if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
        detail::writeGlobal<u32>(0x10485cd8u, 1u);
        detail::writeGlobal<u32>(0x10485cdcu, 0x101d9f50u);
    }
    if (sub_obj != nullptr &&
        detail::vcallAt<u32>(sub_obj, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) != 0u) {
        botw::abi::call<void>(0x0378a540u, sub_obj, 0u);
        botw::GuestLocal<be<u32>> msg_type(0x08000024u);
        auto* sub_view = reinterpret_cast<SuperJumpSubActorView*>(sub_obj);
        botw::abi::call<void>(0x030e9a28u, this, detail::ptrOf(sub_view->mTransceiverId),
                              msg_type.ptr(), 0u);
    }

    player = reinterpret_cast<SuperJumpPlayerView*>(detail::ptrOf(mActor));
    player->mStartPosY = static_cast<f32>(player->mPosY);

    auto* wind = detail::vcallAt<SuperJumpWindView*>(detail::ptrOf(mActor), 0xe8, 0x30c);
    wind->mWindScale = static_cast<f32>(*detail::ptrOf(mWindScale_s));

    player = reinterpret_cast<SuperJumpPlayerView*>(detail::ptrOf(mActor));
    const s32 count = static_cast<s32>(player->mRemainCount) - 1;
    player->mRemainCount = count;
    if (count <= 0) {
        auto* sub78 = detail::ptrOf(detail::ptrOf(player->mSub39c)->mSub78);
        const u32 idx = (static_cast<u32>(sub78->mCount) > 21u) ? 21u : 0u;
        const auto* entry = detail::ptrOf(detail::ptrOf(sub78->mEntries)[idx]);
        const f32 recharge =
            static_cast<f32>(entry->mRechargeTime) * detail::readGlobal<f32>(0x101d9f88u);
        player->mRechargeTimer2 = blend;
        player->mRechargeTimer0 = recharge;
        player->mRechargeTimer1 = recharge;

        player = reinterpret_cast<SuperJumpPlayerView*>(detail::ptrOf(mActor));
        auto* sub78_2 = detail::ptrOf(detail::ptrOf(player->mSub39c)->mSub78);
        const u32 idx2 = (static_cast<u32>(sub78_2->mCount) > 21u) ? 21u : 0u;
        const auto* entry2 = detail::ptrOf(detail::ptrOf(sub78_2->mEntries)[idx2]);
        player->mRemainCount = static_cast<s32>(entry2->mMaxCount);
    }
}

void PlayerSuperJump::calc_() {
    auto* player = reinterpret_cast<SuperJumpPlayerView*>(detail::ptrOf(mActor));
    botw::GuestLocal<sead::SafeString> start_as(
        reinterpret_cast<const char*>(detail::globalPtr(0x101d9f9cu)));
    const auto* cur_as = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::ptrOf(player->mSub394), 0u, 0u);
    if (safeStringsEqual(cur_as, start_as.ptr())) {
        player = reinterpret_cast<SuperJumpPlayerView*>(detail::ptrOf(mActor));
        if (botw::abi::call<u32>(0x0370e3bcu, detail::ptrOf(player->mSub394), 0u, 0u) != 0u) {
            botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101d9fa8u), 1u,
                                  detail::readGlobal<f32>(0x101d9f80u));
        }
        return;
    }

    player = reinterpret_cast<SuperJumpPlayerView*>(detail::ptrOf(mActor));
    if (!(static_cast<f32>(player->mVelY) > detail::readGlobal<f32>(0x101d9f98u)))
        detail::setFinished(this);

    player = reinterpret_cast<SuperJumpPlayerView*>(detail::ptrOf(mActor));
    const f32 dy = static_cast<f32>(player->mPosY) - static_cast<f32>(player->mStartPosY);
    if (static_cast<f32>(*detail::ptrOf(mJumpHeight_s)) < dy)
        detail::setFinished(this);
}

void PlayerSuperJump::loadParams_() {
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mWindScale_s, "WindScale");
}

BOTW_EXPORT(0x02ce0188, &PlayerSuperJump::enter_);
BOTW_EXPORT(0x02ce03d0, &PlayerSuperJump::calc_);
BOTW_EXPORT(0x02ce0628, &PlayerSuperJump::loadParams_);
BOTW_EXPORT(0x02ce0960, &PlayerSuperJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ce0aa0, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ce0118, &constructActionWithPad<PlayerSuperJump, 0x101d9fe0u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
