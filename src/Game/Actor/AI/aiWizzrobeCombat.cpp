// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWizzrobeCombat.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "botw/globals.h"

namespace uking::ai {

void WizzrobeCombat::destroy(WizzrobeCombat* self, u32 flags) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x10173eb8u);
    if (botw::global_at<be<u32>, 0x104867bcu>() == 0u) {
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x10173d00u;
    }

    auto* actor = rawPtr(self->mActor);
    if (actor != nullptr &&
        virtualCall<u32>(actor, 0xe8u, 0u, botw::global_ptr_at<u8, 0x104867b8u>()) != 0u &&
        rawPtr(self->mSummonBufferSize_s) != nullptr) {
        botw::GuestLocal<sead::FixedSafeString<64>> buf;
        buf->mStringTop = buf->mBuffer;
        buf->mVtable = gptr<const void>::from_raw(0x10263950u);
        buf->mBufferSize = 0x40;
        botw::abi::call<void>(0x030b0fbcu, buf.ptr());
        buf->mBuffer[0] = static_cast<char>(botw::global_at<u8, 0x10263a00u>());
        buf->mVtable = gptr<const void>::from_raw(0x10173c88u);

        for (s32 i = 0; i < static_cast<s32>(*rawPtr(self->mSummonBufferSize_s)); ++i) {
            self->mSummonBufferKey_s.callAssureTermination();
            botw::abi::call<void>(0x030b0e10u, buf.ptr(),
                                  botw::global_ptr_at<const char, 0x10173d10u>(),
                                  rawPtr(self->mSummonBufferKey_s.mStringTop), i);
            botw::abi::call<void>(0x03126cb0u, &fieldAt<u8>(actor, 0xbf0u), buf.ptr());
        }
    }

    botw::abi::call<void>(0x0420cd64u, &fieldAt<u8>(self, 0x5cu), 2u, 0x158u, 0x029839fcu, 0u, 0u);
    botw::abi::call<void>(0x0378c734u, &self->mSub50);
    botw::abi::call<void>(kAiDtor, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)flags;
#endif
}

bool WizzrobeCombat::init_(sead::Heap* heap) {
    if (botw::global_at<be<u32>, 0x104867bcu>() == 0u) {
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x10173d00u;
    }

    auto* actor = rawPtr(mActor);
    if (actor == nullptr ||
        virtualCall<u32>(actor, 0xe8u, 0u, botw::global_ptr_at<u8, 0x104867b8u>()) == 0u) {
        return false;
    }

    botw::GuestLocal<sead::FixedSafeString<64>> buf(sead::SafeString::NoInitTag{});
    buf->mStringTop = buf->mBuffer;
#if BOTW_GUEST_LAYOUT
    buf->mVtable = gptr<const void>::from_raw(0x10263950u);
#endif
    buf->mBufferSize = 0x40;
    buf->assureTerminationImpl_();
    buf->mBuffer[0] = static_cast<char>(botw::global_at<u8, 0x10263a00u>());
#if BOTW_GUEST_LAYOUT
    buf->mVtable = gptr<const void>::from_raw(0x10173c88u);
#endif

    for (s32 i = 0; i < static_cast<s32>(*rawPtr(mSummonBufferSize_s)); ++i) {
        mSummonBufferKey_s.callAssureTermination();
        botw::abi::call<s32>(0x030b0e10u, buf.ptr(), rodataStr<0x10173d1cu>(""),
                             rawPtr(mSummonBufferKey_s.mStringTop), i);
        if (botw::abi::call<u32>(0x03126af4u, &fieldAt<u8>(actor, 0xbf0u), buf.ptr(), heap) == 0u) {
            return false;
        }
    }

    mField310 = 0u;
    mField58 = 0u;
    botw::abi::call<void>(0x02980780u, this);
    return true;
}

void WizzrobeCombat::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlag318 = 0u;
    if (static_cast<s32>(*rawPtr(mSummonCount_a)) < static_cast<s32>(*rawPtr(mSummonCount_s))) {
        if (static_cast<u32>(mSub50) != 0u || static_cast<u8>(mFlag54) != 0u) {
            if (botw::abi::call<u32>(0x0378c788u, &mSub50) == 0u &&
                botw::abi::call<u32>(0x0378c7b0u, &mSub50) != 0u) {
                botw::abi::call<void>(0x0378c840u, &mSub50);
                botw::abi::call<void>(0x029811a0u, this, 0u);
            }
        } else {
            botw::abi::call<void>(0x029811a0u, this, 0u);
        }
    }

    if (botw::abi::call<u32>(0x030e9a80u, this, 0u) == 0u) {
        mFlag319 = 1u;
        const s32 roll = static_cast<s32>(randomU32(globalRandom(), 99u)) + 1;
        if (roll <= 20 && botw::abi::call<u32>(0x02981254u, this) != 0u) {
            botw::abi::call<void>(0x029813b4u, this);
            return;
        }
    }
    botw::abi::call<void>(0x029817d0u, this);
}

bool WizzrobeCombat::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e2f0u, 0x1048e2f4u, 0x10173cc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10173c48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10173c38u>>(type);
}

void WizzrobeCombat::loadParams_() {
    getStaticParam(&mWeatherMagicRate_s, "WeatherMagicRate");
    getStaticParam(&mSummonRate_s, "SummonRate");
    getStaticParam(&mSummonBufferSize_s, "SummonBufferSize");
    getStaticParam(&mMaxHeightLevel_s, "MaxHeightLevel");
    getStaticParam(&mSummonCount_s, "SummonCount");
    getStaticParam(&mAttackLength_s, "AttackLength");
    getStaticParam(&mHeightOffset_s, "HeightOffset");
    getStaticParam(&mSummonBufferKey_s, "SummonBufferKey");
    getStaticParam(&mTargetOffset_s, "TargetOffset");
    getAITreeVariable(&mSummonCount_a, "SummonCount");
    getAITreeVariable(&mIsWizzrobeInBattleAreaFlag_a, "IsWizzrobeInBattleAreaFlag");
}

BOTW_EXPORT(0x029805f4, &WizzrobeCombat::destroy);
BOTW_EXPORT(0x02980e64, &WizzrobeCombat::init_);
BOTW_EXPORT(0x029818c4, &WizzrobeCombat::enter_);
BOTW_EXPORT(0x029837e0, &WizzrobeCombat::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02982dec, &WizzrobeCombat::loadParams_);

} // namespace uking::ai
