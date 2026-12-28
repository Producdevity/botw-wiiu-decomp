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

#if BOTW_GUEST_LAYOUT
void initCallback20(void* base, u32 offset, u32 vtable) {
    for (u32 off = 0u; off <= 0x0cu; off += 4u)
        fieldAt<be<u32>>(base, offset + off) = 0u;
    fieldAt<be<u32>>(base, offset + 0x10u) = vtable;
}
#endif

} // namespace

AssassinBossRoot* AssassinBossRoot::construct(AssassinBossRoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<AssassinBossRoot*>(kOperatorNew, 0x298u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x024f5b70u, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x100cee38u);

    fieldAt<be<u32>>(self, 0x1b4u) = 0u;
    fieldAt<be<u32>>(self, 0x1b8u) = 0u;

    initCallback20(self, 0x1bcu, 0x100cefb8u);
    fieldAt<u8>(self, 0x1d0u) = 0u;
    fieldAt<u8>(self, 0x1d1u) = 0u;
    fieldAt<u8>(self, 0x1d2u) = 0u;
    fieldAt<u8>(self, 0x1d3u) = 0u;

    initCallback20(self, 0x1d4u, 0x100cefe0u);
    fieldAt<u8>(self, 0x1e8u) = 0u;

    initCallback20(self, 0x1ecu, 0x100cf008u);
    fieldAt<u8>(self, 0x200u) = 0u;
    fieldAt<u8>(self, 0x201u) = 0u;

    initCallback20(self, 0x204u, 0x100cf030u);

    const u32 actor0 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x218u) = actor0 + 0x3d4u;
    fieldAt<be<u32>>(self, 0x21cu) = 0x08000008u;
    fieldAt<u8>(self, 0x220u) = 0u;
    fieldAt<be<u32>>(self, 0x224u) = 0x100cec88u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x228u);
    fieldAt<be<u32>>(self, 0x234u) = 0u;

    const u32 actor1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x238u) = actor1 + 0x3d4u;
    fieldAt<be<u32>>(self, 0x23cu) = 0x08000037u;
    fieldAt<u8>(self, 0x240u) = 0u;
    fieldAt<be<u32>>(self, 0x244u) = 0x100ceca0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x248u);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x254u);
    fieldAt<sead::Vector3f>(self, 0x260u) = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    fieldAt<be<u32>>(self, 0x284u) = 0u;
    fieldAt<be<u32>>(self, 0x288u) = 0u;
    fieldAt<be<u32>>(self, 0x28cu) = 0u;
    fieldAt<be<u32>>(self, 0x290u) = 0u;

    fieldAt<u8>(self, 0x294u) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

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
    }
    mFlag200 = mFlag294;

    botw::GuestLocal<sead::SafeString> react_key(rodataStr<0x100cedb8u>("リアクション"));
    if (botw::abi::call<u32>(0x037b82e8u, this, react_key.ptr()) != 0u) {
        botw::abi::call<void>(0x024f3a30u, this);
        return;
    }

    if (void* phys = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor))) {
        botw::GuestLocal<sead::SafeString> naraku_key2(rodataStr<0x100ced9cu>("奈落"));
        if (botw::abi::call<u32>(0x037b82e8u, this, naraku_key2.ptr()) != 1u)
            botw::abi::call<void>(0x0344f3d8u, phys, 1u, -1);
    }
}

void AssassinBossRoot::loadParams_() {
    botw::abi::call<void>(0x024f6a10u, this); // uking::ai::AssassinBossRootBase::loadParams_
    getStaticParam(&mIronBallNum_s, "IronBallNum");
    getStaticParam(&mBattleAvoidNum_s, "BattleAvoidNum");
}

BOTW_EXPORT(0x024f2f68, &AssassinBossRoot::construct);
BOTW_EXPORT(0x024f3aec, &AssassinBossRoot::calc_);
BOTW_EXPORT(0x024f3ef0, &AssassinBossRoot::loadParams_);

BOTW_EXPORT(0x024f57c8, &aiHandlePendingChildChange);

} // namespace uking::ai
