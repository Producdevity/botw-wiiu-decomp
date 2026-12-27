// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWizzrobeCombat.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "botw/globals.h"

namespace uking::ai {

namespace {

inline void copyVec3Bits(sead::Vector3f* dst, const sead::Vector3f* src) {
    std::memcpy(&dst->x, &src->x, sizeof(dst->x));
    std::memcpy(&dst->y, &src->y, sizeof(dst->y));
    std::memcpy(&dst->z, &src->z, sizeof(dst->z));
}

inline bool isCurrentChildKey(const ksys::act::ai::Ai* self, u32 key_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    return botw::abi::call<u32>(0x037b82e8u, self, key.ptr()) != 0u;
}

inline void setVec3Param(ksys::act::ai::ActionBase* child, u32 key_addr, void* value) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(ksys::act::ai::GhsPmf{0, -1, 0x0298348cu});
    child->setDynamicParamImpl<0x0298364cu>(value, key.ptr(), pmf.ptr());
}

} // namespace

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

void WizzrobeCombat::calc_() {
    if (vcallSelf<u32, 0x2cu>(this) != 0u)
        return;
    if (vcallSelf<u32, 0x24u>(this) != 0u)
        return;

    bool summon_triggered = false;
    if (static_cast<s32>(*rawPtr(mSummonCount_a)) < static_cast<s32>(*rawPtr(mSummonCount_s))) {
        if (static_cast<u32>(mSub50) == 0u && static_cast<u8>(mFlag54) == 0u) {
            botw::abi::call<void>(0x029811a0u, this, 0u);
        } else if (botw::abi::call<u32>(0x0378c788u, &mSub50) != 0u) {
            if (botw::abi::call<u32>(0x029819c8u, this) != 0u)
                summon_triggered = true;
        } else if (botw::abi::call<u32>(0x0378c7b0u, &mSub50) != 0u) {
            botw::abi::call<void>(0x0378c840u, &mSub50);
            botw::abi::call<void>(0x029811a0u, this, 0u);
        }
    }

    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    const auto* target_pos_ptr =
        botw::abi::call<const sead::Vector3f*>(0x0294e940u, rawPtr(mActor));
    botw::GuestLocal<sead::Vector3f> target_pos;
    copyVec3Bits(target_pos.ptr(), target_pos_ptr);

    void* actor = rawPtr(mActor);
    botw::GuestLocal<sead::Vector3f> actor_pos;
    std::memcpy(&actor_pos->x, static_cast<const u8*>(actor) + 0x204u, sizeof(actor_pos->x));
    std::memcpy(&actor_pos->y, static_cast<const u8*>(actor) + 0x214u, sizeof(actor_pos->y));
    std::memcpy(&actor_pos->z, static_cast<const u8*>(actor) + 0x224u, sizeof(actor_pos->z));

    if (child->callVirtual<u32>(0x2cu) != 0u || child->callVirtual<u32>(0x24u) != 0u) {
        if (static_cast<u8>(*rawPtr(mIsWizzrobeInBattleAreaFlag_a)) == 0u ||
            botw::abi::call<u32>(0x0294e318u, rawPtr(mActor)) == 0u) {
            setFailed();
            return;
        }

        if (!isCurrentChildKey(this, 0x10173dd8u)) {
            botw::abi::call<void>(0x029817d0u, this);
            return;
        }

        botw::GuestLocal<sead::Vector3f> diff;
        diff->x = static_cast<f32>(target_pos->x) - static_cast<f32>(actor_pos->x);
        diff->y = static_cast<f32>(target_pos->y) - static_cast<f32>(actor_pos->y);
        diff->z = static_cast<f32>(target_pos->z) - static_cast<f32>(actor_pos->z);
        const f32 dist = botw::abi::call<f32>(0x03c6fcf0u, diff.ptr());
        if (dist > static_cast<f32>(*rawPtr(mAttackLength_s))) {
            botw::abi::call<void>(0x029817d0u, this);
            return;
        }

        if (static_cast<u8>(mFlag319) == 0u) {
            const s32 weather_roll = static_cast<s32>(randomU32(globalRandom(), 99u)) + 1;
            if (weather_roll <= static_cast<s32>(*rawPtr(mWeatherMagicRate_s))) {
                const u32 mgr_addr =
                    static_cast<u32>(botw::global_at<be<u32>, 0x1046378cu>()) + 0x5c0u;
                if (mgr_addr != 0u) {
                    void* mgr = ptrFromGuest<void>(mgr_addr);
                    if (botw::abi::call<u32>(0x02a27ae0u, mgr) == 0u &&
                        botw::abi::call<u32>(0x02a274b4u, mgr, static_cast<u32>(mField310)) != 0u &&
                        botw::abi::call<u32>(0x02a27708u, mgr, rawPtr(mActor),
                                             static_cast<u32>(mField310)) != 0u) {
                        mFlag318 = 1u;
                        botw::abi::call<void>(0x02981b3cu, this);
                        return;
                    }
                }
            }

            if (summon_triggered && botw::abi::call<u32>(0x03191c58u, actor_pos.ptr()) != 0u) {
                const s32 summon_roll = static_cast<s32>(randomU32(globalRandom(), 99u)) + 1;
                if (summon_roll <= static_cast<s32>(*rawPtr(mSummonRate_s)) &&
                    botw::abi::call<u32>(0x02981becu, this) == 0u) {
                    if (botw::abi::call<u32>(0x0298205cu, this) != 0u) {
                        botw::abi::call<void>(0x02982420u, this);
                        return;
                    }
                    const s32 next_count =
                        static_cast<s32>(static_cast<u32>(static_cast<s32>(mField314)) + 1u);
                    mField314 = next_count;
                    if (next_count >= 3)
                        botw::abi::call<void>(0x029811a0u, this, 1u);
                }
            }
        }

        if (botw::abi::call<u32>(0x02981254u, this) == 0u) {
            botw::abi::call<void>(0x029817d0u, this);
            return;
        }
        botw::abi::call<void>(0x029813b4u, this);
        return;
    }

    if (child->callVirtual<u32>(0x34u) != 0u &&
        static_cast<u8>(*rawPtr(mIsWizzrobeInBattleAreaFlag_a)) == 0u) {
        setFailed();
    }

    if (isCurrentChildKey(this, 0x10173dd8u)) {
        botw::GuestLocal<sead::Vector3f> dest_pos;
        botw::abi::call<void>(0x02981710u, dest_pos.ptr(), this);
        setVec3Param(child, 0x10173de8u, dest_pos.ptr());

        void* target_val = botw::abi::call<void*>(0x0294e940u, rawPtr(mActor));
        setVec3Param(child, 0x10173de0u, target_val);
        return;
    }

    if (isCurrentChildKey(this, 0x10173df4u)) {
        void* target_val = botw::abi::call<void*>(0x0294e940u, rawPtr(mActor));
        setVec3Param(child, 0x10173de8u, target_val);
        return;
    }

    setVec3Param(child, 0x10173de8u, target_pos.ptr());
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
BOTW_EXPORT(0x02982500, &WizzrobeCombat::calc_);
BOTW_EXPORT(0x029837e0, &WizzrobeCombat::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02982dec, &WizzrobeCombat::loadParams_);

} // namespace uking::ai
