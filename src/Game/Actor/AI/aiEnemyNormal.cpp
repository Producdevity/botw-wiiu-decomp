// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyNormal.h"

#include <bit>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct EnemyNormalActorView {
    BOTW_PAD(0x00, 0x364);
    be<u32> mFlags364{};
    BOTW_PAD(0x368, 0x24);
    gptr<void> mSub38C{};
    BOTW_PAD(0x390, 0x0c);
    gptr<void> mSub39C{};
};
BOTW_CHECK_OFFSET(EnemyNormalActorView, mFlags364, 0x364);
BOTW_CHECK_OFFSET(EnemyNormalActorView, mSub38C, 0x38c);
BOTW_CHECK_OFFSET(EnemyNormalActorView, mSub39C, 0x39c);

void acquireGuestSpinLock(void* lock_addr) {
#if BOTW_GUEST_LAYOUT
    auto* atomic_word = reinterpret_cast<u32*>(lock_addr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = 0u;
    while (!__atomic_compare_exchange_n(atomic_word, &expected, kBeOne, false, __ATOMIC_ACQUIRE,
                                        __ATOMIC_RELAXED)) {
        expected = 0u;
    }
#else
    (void)lock_addr;
#endif
}

void releaseGuestSpinLock(void* lock_addr) {
#if BOTW_GUEST_LAYOUT
    auto* atomic_word = reinterpret_cast<u32*>(lock_addr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = kBeOne;
    while (!__atomic_compare_exchange_n(atomic_word, &expected, 0u, false, __ATOMIC_RELEASE,
                                        __ATOMIC_RELAXED)) {
        expected = kBeOne;
    }
#else
    (void)lock_addr;
#endif
}

} // namespace

void EnemyNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* av = reinterpret_cast<EnemyNormalActorView*>(rawPtr(mActor));
    if (void* sub = rawPtr(av->mSub38C)) {
        const f32 arg = vcallSelf<f32, 0x14cu>(this);
        botw::abi::call<void>(0x0317f638u, sub, arg);
    }

    mActiveTerritory290 =
        (static_cast<f32>(*mTerritoryArea_m) > 0.0f) ? mTerritoryArea_m : mTerritoryArea_s;
    mFloat250 = 0.0f;
    mFloat24C = 0.0f;

    vcallSelf<void, 0x114u>(this);

    mFlags28C = 0u;
    mFloat254 = 15.0f;

    auto* av2 = reinterpret_cast<EnemyNormalActorView*>(rawPtr(mActor));
    if ((static_cast<u32>(av2->mFlags364) & 0x02000000u) != 0u) {
        mFlags28C = static_cast<u32>(mFlags28C) | 1u;
    } else {
        mFlags28C = static_cast<u32>(mFlags28C) & ~1u;
    }
    botw::abi::call<void>(0x025c239cu, this, 1u);

    const s32 t_min = *mNoActionReactTimeMin_s;
    const s32 t_max = *mNoActionReactTimeMax_s;
    const s32 lo = (t_min < t_max) ? t_min : t_max;
    const s32 hi = (t_max > t_min) ? t_max : t_min;
    mReactMinA0 = lo;
    mReactMaxA4 = hi;

    const s32 chosen = (lo == hi)
                           ? lo
                           : static_cast<s32>(randomU32(globalRandom(), static_cast<u32>(hi - lo)) +
                                              static_cast<u32>(lo));
    mTimer9C = static_cast<f32>(chosen);
    mFlagA8 = 0u;
    mFlag1D4 = 0u;
    botw::abi::call<void>(0x0378da14u, mSub1B8);
    virtualCall<void>(mSub1B8, 0x20u, 2);
}

void EnemyNormal::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSoundLostTimer_s, "SoundLostTimer");
    getStaticParam(&mNoActionReactTimeMin_s, "NoActionReactTimeMin");
    getStaticParam(&mNoActionReactTimeMax_s, "NoActionReactTimeMax");
    getStaticParam(&mTerritoryArea_s, "TerritoryArea");
    getStaticParam(&mNpcTerritoryArea_s, "NpcTerritoryArea");
    getStaticParam(&mNoPlayerTerritoryArea_s, "NoPlayerTerritoryArea");
    getStaticParam(&mSpreadDist_s, "SpreadDist");
    getStaticParam(&mEnlargeAwnRatio_s, "EnlargeAwnRatio");
    getStaticParam(&mNoticeTerrorLevel_s, "NoticeTerrorLevel");
    getStaticParam(&mSpeadDist2_s, "SpeadDist2");
    getStaticParam(&mHomePosRadius_s, "HomePosRadius");
    getStaticParam(&mSubsTerritoryArea_s, "SubsTerritoryArea");
    getStaticParam(&mLostExtinguishFireDist_s, "LostExtinguishFireDist");
    getStaticParam(&mShortRangeTerritoryArea_s, "ShortRangeTerritoryArea");
    getStaticParam(&mCloseRangeTerritoryArea_s, "CloseRangeTerritoryArea");
    getStaticParam(&mPressBreakObject_s, "PressBreakObject");
    getStaticParam(&mTerritoryHeight_s, "TerritoryHeight");
    getStaticParam(&mIsMindDoubtTarget_s, "IsMindDoubtTarget");
    getStaticParam(&mFortressTag_s, "FortressTag");
    getMapUnitParam(&mTerritoryArea_m, "TerritoryArea");
    getAITreeVariable(&mPlayerSoundSealRefCount_a, "PlayerSoundSealRefCount");
    getAITreeVariable(&mSealNoPlayerAwnRequestCount_a, "SealNoPlayerAwnRequestCount");
}

bool EnemyNormal::handleMessage_(const ksys::Message& message) {
    if (msgType(message) == 0x080000bfu) {
        if (void* data = msgData(message)) {
            void* lock_addr = &fieldAt<be<u32>>(data, 0x0cu);
            acquireGuestSpinLock(lock_addr);
            botw::abi::call<void>(0x0378dc60u, &fieldAt<u8>(this, 0x230u), data);
            botw::abi::call<void>(0x04005140u);
            releaseGuestSpinLock(lock_addr);

            fieldAt<u8>(this, 0x228u) = 1u;
            const void* sender = msgSender(message);
            for (u32 i = 0u; i < 4u; ++i)
                fieldAt<be<u32>>(this, 0x218u + i * 4u) = fieldAt<be<u32>>(sender, i * 4u);

            if (void* sub_comp = botw::abi::call<void*>(0x0294f338u, rawPtr(mActor)))
                botw::abi::call<void>(0x02498cccu, sub_comp, &fieldAt<u8>(this, 0x230u), 64u);

            fieldAt<u8>(this, 0x228u) = 0u;
            botw::abi::call<void>(0x0378da14u, &fieldAt<u8>(this, 0x20cu));
            virtualCall<void>(&fieldAt<u8>(this, 0x20cu), 0x20u, 2u);
            return true;
        }
    }

    if (fieldAt<u8>(this, 0x10cu) != 0u)
        return false;
    if (vcallSelf<u32, 0x24cu>(this) != 0u)
        return false;

    if (botw::abi::call<u32>(0x02b33a1cu, &fieldAt<u8>(this, 0xf0u), &message) != 0u) {
        botw::GuestLocal<LocalStorage<0x10u>> pos_out;
        vcallSelf<void, 0x184u>(this, pos_out.ptr());
        if (vcallSelf<u32, 0x16cu>(this, &fieldAt<u8>(this, 0x134u), &fieldAt<u8>(this, 0x114u),
                                   0u) != 0u) {
            fieldAt<u8>(this, 0x10cu) = 0u;
            botw::abi::call<void>(0x0378da14u, &fieldAt<u8>(this, 0xf0u));
            virtualCall<void>(&fieldAt<u8>(this, 0xf0u), 0x20u, 2u);
            return false;
        }

        if (void* mgr = rawPtr(botw::global_at<gptr<void>, 0x10463578u>())) {
            if (botw::abi::call<u32>(0x029fc3b4u, mgr, &fieldAt<u8>(this, 0x134u), 1u) != 0u)
                return false;
        }

        mFlag1D4 = 0u;
        botw::abi::call<void>(0x0378da14u, mSub1B8);
        virtualCall<void>(mSub1B8, 0x20u, 2u);
        if (fieldAt<u8>(this, 0x164u) == 0u) {
            const f32 r = randomF32(globalRandom());
            mFloat250 = std::fma(r, 12.0f, 8.0f);
            botw::abi::call<void>(0x025c239cu, this, 0u);
        }
        return ((fieldAt<u8>(this, 0x140u) >> 1) & 1u) == 0u;
    }

    if (fieldAt<u8>(this, 0x164u) == 0u &&
        botw::abi::call<u32>(0x02b36164u, &fieldAt<u8>(this, 0x148u), &message) != 0u) {
        if (fieldAt<u8>(this, 0x10cu) == 0u) {
            const f32 r = randomF32(globalRandom());
            mFlag1D4 = 0u;
            mFloat250 = std::fma(r, 12.0f, 8.0f);
            botw::abi::call<void>(0x0378da14u, mSub1B8);
            virtualCall<void>(mSub1B8, 0x20u, 2u);
            botw::abi::call<void>(0x025c239cu, this, 0u);
        }
        return true;
    }

    auto* av = reinterpret_cast<EnemyNormalActorView*>(rawPtr(mActor));
    void* sub78 = rawPtr(fieldAt<gptr<void>>(rawPtr(av->mSub39C), 0x78u));
    auto& buf = fieldAt<sead::Buffer<gptr<void>>>(sub78, 0x240u);
    void* entry2 = rawPtr(buf[2u]);
    if (fieldAt<u8>(entry2, 0x120u) == 0u)
        return false;
    if (mFlag1D4 != 0u)
        return false;
    if (msgType(message) != 0x080000b3u)
        return false;

    void* data = msgData(message);
    if (data == nullptr)
        return false;

    void* lock_addr = &fieldAt<be<u32>>(data, 0x0cu);
    acquireGuestSpinLock(lock_addr);
    botw::abi::call<void>(0x0378dc60u, &fieldAt<u8>(this, 0x1dcu), data);
    botw::abi::call<void>(0x04005140u);
    releaseGuestSpinLock(lock_addr);

    mFlag1D4 = 1u;
    const void* sender = msgSender(message);
    for (u32 i = 0u; i < 4u; ++i)
        fieldAt<be<u32>>(this, 0x1c4u + i * 4u) = fieldAt<be<u32>>(sender, i * 4u);

    if (fieldAt<u8>(this, 0x10cu) == 0u && fieldAt<u8>(this, 0x164u) == 0u) {
        const f32 r = randomF32(globalRandom());
        mFloat250 = std::fma(r, 22.0f, 18.0f);
        botw::abi::call<void>(0x025c239cu, this, 0u);
    }
    return true;
}

bool EnemyNormal::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x100ed560u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ed550u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ed540u>>(type);
}

BOTW_EXPORT(0x025c2408, &EnemyNormal::enter_);
BOTW_EXPORT(0x025c6c6c, &EnemyNormal::loadParams_);
BOTW_EXPORT(0x025c6f80, &EnemyNormal::handleMessage_);
BOTW_EXPORT(0x025cb960, &EnemyNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
