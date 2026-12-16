// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDead.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct DeadEffectNode {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mGen{};
    gptr<void> mEmitter{};
    gptr<const be<u32>> mIndexPtr{};
};
BOTW_CHECK_OFFSET(DeadEffectNode, mGen, 0x0c);
BOTW_CHECK_OFFSET(DeadEffectNode, mEmitter, 0x10);
BOTW_CHECK_OFFSET(DeadEffectNode, mIndexPtr, 0x14);

struct DeadSub3a0View {
    BOTW_PAD(0x00, 0x10);
    be<u32> mFlags10{};
};
BOTW_CHECK_OFFSET(DeadSub3a0View, mFlags10, 0x10);

struct DeadBodyView {
    BOTW_PAD(0x00, 0xe8);
    be<u32> mFlagsE8{};
};
BOTW_CHECK_OFFSET(DeadBodyView, mFlagsE8, 0xe8);

struct DeadPlayerView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x08);
    gptr<DeadSub3a0View> mSub3a0{};
    BOTW_PAD(0x3a4, 0x844 - 0x3a4);
    be<u32> mFlags844{};
    be<u32> mFlags848{};
    BOTW_PAD(0x84c, 0x8ec - 0x84c);
    be<u32> mField8ec{};
    BOTW_PAD(0x8f0, 0x908 - 0x8f0);
    be<s32> mField908{};
    BOTW_PAD(0x90c, 0x1568 - 0x90c);
    u8 mField1568[0x0c]{};
    BOTW_PAD(0x1574, 0x1d6c - 0x1574);
    gptr<void> mEffectHandle{};
    be<u32> mEffectGen{};
};
BOTW_CHECK_OFFSET(DeadPlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(DeadPlayerView, mSub3a0, 0x3a0);
BOTW_CHECK_OFFSET(DeadPlayerView, mFlags844, 0x844);
BOTW_CHECK_OFFSET(DeadPlayerView, mFlags848, 0x848);
BOTW_CHECK_OFFSET(DeadPlayerView, mField8ec, 0x8ec);
BOTW_CHECK_OFFSET(DeadPlayerView, mField908, 0x908);
BOTW_CHECK_OFFSET(DeadPlayerView, mField1568, 0x1568);
BOTW_CHECK_OFFSET(DeadPlayerView, mEffectHandle, 0x1d6c);
BOTW_CHECK_OFFSET(DeadPlayerView, mEffectGen, 0x1d70);

struct DeadPair {
    be<u32> mWord0{};
    be<u32> mWord4{};
};
BOTW_CHECK_SIZE(DeadPair, 0x08);

struct DeadMatrix34 {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(DeadMatrix34, 0x30);

void releaseDeadEffect(DeadPlayerView* player) {
    auto* eff = reinterpret_cast<DeadEffectNode*>(detail::ptrOf(player->mEffectHandle));
    if (eff == nullptr || static_cast<u32>(eff->mGen) != static_cast<u32>(player->mEffectGen))
        return;
    void* emitter = detail::ptrOf(eff->mEmitter);
    const void* fmt = detail::globalPtr(0x101cbc98u);
    botw::abi::call<void>(0x03b9f470u, emitter, fmt,
                          static_cast<u32>(*detail::ptrOf(eff->mIndexPtr)));
    auto* eff2 = reinterpret_cast<DeadEffectNode*>(detail::ptrOf(player->mEffectHandle));
    botw::abi::call<void>(0x03ba12a8u, emitter, eff2, fmt,
                          static_cast<u32>(*detail::ptrOf(eff2->mIndexPtr)));
    botw::abi::call<void>(0x03b95ad8u, detail::ptrOf(player->mEffectHandle), -1);
}

} // namespace

void PlayerDead::leave_() {
    const f32 f_val = detail::readGlobal<f32>(0x101cbe98u);
    auto* player = reinterpret_cast<DeadPlayerView*>(detail::ptrOf(mActor));
    player->mFlags848 = static_cast<u32>(player->mFlags848) & ~0x00040000u;

    const auto* src_pair = detail::globalPtr<const DeadPair>(0x101cbbf4u);
    static constexpr u32 kSlots[5][2] = {{0u, 0u}, {1u, 0u}, {0u, 1u}, {1u, 1u}, {2u, 0u}};
    for (const auto& s : kSlots) {
        botw::GuestLocal<DeadPair> pair{};
        pair->mWord0 = static_cast<u32>(src_pair->mWord0);
        pair->mWord4 = static_cast<u32>(src_pair->mWord4);
        botw::abi::call<void>(0x0370e720u, detail::ptrOf(player->mSub394), s[0], s[1], pair.ptr(),
                              f_val);
    }

    void* cam = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x83c);
    botw::abi::call<void>(0x0335d460u, cam);

    player = reinterpret_cast<DeadPlayerView*>(detail::ptrOf(mActor));
    player->mField908 = -1;

    releaseDeadEffect(player);

    player = reinterpret_cast<DeadPlayerView*>(detail::ptrOf(mActor));
    auto* sub3a0 = detail::ptrOf(player->mSub3a0);
    sub3a0->mFlags10 = static_cast<u32>(sub3a0->mFlags10) & ~0x00020000u;

    botw::GuestLocal<DeadMatrix34> mtx{};
    if (auto* body = botw::abi::call<DeadBodyView*>(0x037966a8u, detail::ptrOf(mActor));
        body != nullptr) {
        if (detail::readGlobal<u8>(0x10463e69u) != 0) {
            botw::abi::call<void>(0x02d6dbf4u, detail::ptrOf(mActor));
            botw::abi::call<void>(0x0344ba50u, body);
            player = reinterpret_cast<DeadPlayerView*>(detail::ptrOf(mActor));
            player->mField8ec = 0u;
        }
        botw::abi::call<void>(0x0344e6a0u, body, mtx.ptr());
        botw::abi::call<void>(0x0344a37cu, body, f_val);
        body->mFlagsE8 = static_cast<u32>(body->mFlagsE8) | 0x8u;
        botw::abi::call<void>(0x0344bafcu, body);
        player = reinterpret_cast<DeadPlayerView*>(detail::ptrOf(mActor));
        player->mFlags844 = static_cast<u32>(player->mFlags844) & ~0x00400000u;
    }
    player = reinterpret_cast<DeadPlayerView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x03c6fe5cu, mtx.ptr(), player->mField1568);

    detail::writeGlobal<u8>(0x10463e6cu, 0);
    player = reinterpret_cast<DeadPlayerView*>(detail::ptrOf(mActor));
    releaseDeadEffect(player);
    botw::abi::call<void>(0x02e175a4u, 0u, 0u);
}

void PlayerDead::loadParams_() { getStaticParam(&mRagdollChangeTime_s, "RagdollChangeTime"); }

bool PlayerDead::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048feb4u, 0x10490f30u, 0x101cbc7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cbc6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cbc2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cbc1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cbc0cu>>(type);
}

bool PlayerDead::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c79c38, &PlayerDead::leave_);
BOTW_EXPORT(0x02c7ab28, &PlayerDead::isChangeable);
BOTW_EXPORT(0x02c79f0c, &PlayerDead::loadParams_);

BOTW_EXPORT(0x02c7a994, &PlayerDead::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c7aad4, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
