// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinBossRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct AssassinActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mAsList394{};
};
BOTW_CHECK_OFFSET(AssassinActorView, mAsList394, 0x394);

struct AssassinAsCheckArg {
    be<u32> mVal0{};
    be<u32> mVal4{};
};
BOTW_CHECK_SIZE(AssassinAsCheckArg, 0x08);

s32 truncF32ToS32(f32 v) {
    if (v >= 2147483648.0f)
        return 0x7fffffff;
    if (v <= -2147483648.0f)
        return static_cast<s32>(0x80000000u);
    if (!(v == v))
        return static_cast<s32>(0x80000000u);
    return static_cast<s32>(v);
}

} // namespace

void AssassinBossRoot::calc_() {
    if (mFlag201 != 0u || mFlag1E8 != 0u) {
        mFlag201 = 0u;
        mFlag1E8 = 0u;
    }

    auto* life_ptr = virtualCall<be<s32>*>(rawPtr(mActor), 0xe8u, 86);
    const s32 cur_life = (life_ptr != nullptr) ? static_cast<s32>(*life_ptr) : 1;

    const s32 max_life0 = virtualCall<s32>(rawPtr(mActor), 0xe8u, 29);
    const s32 threshold0 =
        truncF32ToS32(static_cast<f32>(max_life0) * static_cast<f32>(*mLifeRatio134));
    if (cur_life < threshold0) {
        botw::abi::call<void>(0x0294f720u, rawPtr(mActor), 4u, &mField204);
        botw::abi::call<void>(0x024f68c4u, this);
    } else {
        const s32 max_life1 = virtualCall<s32>(rawPtr(mActor), 0xe8u, 29);
        const s32 threshold1 =
            truncF32ToS32(static_cast<f32>(max_life1) * static_cast<f32>(*mLifeRatio134));
        botw::abi::call<void>(0x024f7124u, this, threshold1);
    }

    botw::GuestLocal<sead::SafeString> naraku_key(rodataStr<0x100ced9cu>("奈落"));
    if (botw::abi::call<u32>(0x037b82e8u, this, naraku_key.ptr()) != 0u) {
        void* child = vcallSelf<void*, 0xd4u>(this);
        if (virtualCall<u32>(child, 0x0cu, 4) == 0u && virtualCall<u32>(child, 0x0cu, 3) == 0u)
            return;
        if (void* phys = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor)))
            botw::abi::call<void>(0x0344f3d8u, phys, 1u, -1);
    }

    botw::abi::call<void>(0x024f60dcu, this);

    botw::GuestLocal<sead::SafeString> retreat_key(rodataStr<0x100ceda4u>("撤退"));
    if (botw::abi::call<u32>(0x037b82e8u, this, retreat_key.ptr()) != 0u)
        return;

    auto* av = reinterpret_cast<AssassinActorView*>(rawPtr(mActor));
    botw::GuestLocal<AssassinAsCheckArg> as_arg;
    as_arg->mVal0 = 65535u;
    as_arg->mVal4 = 57763392u;
    if (botw::abi::call<u32>(0x0370f324u, rawPtr(av->mAsList394), 14u, 0u, 0u, 0u, as_arg.ptr(),
                             1u) != 0u) {
        if (mFlag294 == 0u) {
            botw::GuestLocal<sead::SafeString> barrier_key(rodataStr<0x100cedacu>("TgtBarrier"));
            botw::abi::call<void>(0x02c1a6bcu, av, barrier_key.ptr());
            mFlag294 = 1u;
        }
    } else if (mFlag294 != 0u) {
        botw::GuestLocal<sead::SafeString> barrier_key(rodataStr<0x100cedacu>("TgtBarrier"));
        botw::abi::call<void>(0x02c1a8b0u, av, barrier_key.ptr());
        mFlag294 = 0u;
        mFlag200 = 0u;
    }

    botw::GuestLocal<sead::SafeString> react_key(rodataStr<0x100cedb8u>("リアクション"));
    if (botw::abi::call<u32>(0x037b82e8u, this, react_key.ptr()) != 0u) {
        botw::abi::call<void>(0x024f3a30u, this);
        return;
    }

    if (void* phys = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor))) {
        botw::GuestLocal<sead::SafeString> naraku_key2(rodataStr<0x100ced9cu>("奈落"));
        if (botw::abi::call<u32>(0x037b82e8u, this, naraku_key2.ptr()) == 0u)
            botw::abi::call<void>(0x0344f3d8u, phys, 1u, -1);
    }
}

void AssassinBossRoot::loadParams_() {
    botw::abi::call<void>(0x024f6a10u, this); // uking::ai::AssassinBossRootBase::loadParams_
    getStaticParam(&mIronBallNum_s, "IronBallNum");
    getStaticParam(&mBattleAvoidNum_s, "BattleAvoidNum");
}

BOTW_EXPORT(0x024f3aec, &AssassinBossRoot::calc_);
BOTW_EXPORT(0x024f3ef0, &AssassinBossRoot::loadParams_);

BOTW_EXPORT(0x024f57c8, &aiHandlePendingChildChange);

} // namespace uking::ai
