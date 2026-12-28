// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHorse.h"

#include <atomic>
#include <bit>

#include "Game/Actor/AI/aiGuest.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

namespace {

struct HorseInlineParamPack {
    u8 mParams[0x20 * 0x34]{};
    be<s32> mCount{};
};
BOTW_CHECK_SIZE(HorseInlineParamPack, 0x684);

void changeChildWithNegOneInt(Horse* self) {
    botw::GuestLocal<HorseInlineParamPack> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 0x20u, 0x34u, 0x026b2abcu);
    pack->mCount = 0;
    botw::GuestLocal<sead::SafeString> key(rodataStr<0x1010f228u>(""));
    reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr())->addInt(-1, *key, -1);
    aiChangeChildRaw(self, rodataStr<0x1010f1f8u>(""),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 0x20u, 0x34u, 0x026b2b58u, 0u, 0u);
}

void setGdtRiderState(s32 state) {
    botw::GuestLocal<sead::SafeString> gdt_key(rodataStr<0x1010f23cu>(""));
    botw::abi::call<u32>(0x0320400cu, rawPtr(botw::global_at<gptr<u8>, 0x1046d5b0u>()), state,
                         gdt_key.ptr());
}

using HorseCalcTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10487250u, 0x1048724cu, 0x1010f010u>;

constexpr u32 kSafeStringVtbl = 0x10263910u;
constexpr u32 kSafeStringMaxLen = 0x80001u;
constexpr u32 kInlinePackCtor = 0x0420cbd8u;
constexpr u32 kInlinePackDtor = 0x0420cd64u;
constexpr u32 kInlinePackCtorElem = 0x026b2abcu;
constexpr u32 kInlinePackDtorElem = 0x026b2b58u;
constexpr u32 kInlinePackSetS32 = 0x030ec67cu;
constexpr u32 kInlinePackSetVec3 = 0x030ec7dcu;
constexpr u32 kInlinePackSetBool = 0x030ec860u;
constexpr u32 kChangeChild = 0x037b8284u;
constexpr u32 kIsCurrentChild = 0x037b82e8u;
constexpr u32 kIsChildByNameEx = 0x037b83f0u;
constexpr u32 kSafeStringInit = 0x026b2708u;
constexpr u32 kSafeStringDtor = 0x026b26f4u;
constexpr u32 kSafeStringAssign = 0x030b0cb8u;
constexpr u32 kFormatFixedSafeString = 0x026b2768u;
constexpr u32 kSetFlagBit = 0x026b2758u;
constexpr u32 kIsChildDone = 0x026b2bc8u;
constexpr u32 kReadStateByte = 0x026b2cccu;
constexpr u32 kHorsePreUpdate = 0x026afae4u;
constexpr u32 kHorseCalcHelperA = 0x026b0188u;
constexpr u32 kHorseCalcHelperB = 0x026b039cu;
constexpr u32 kGetPrevASName = 0x0370e458u;
constexpr u32 kSetHorseASName = 0x032fe034u;
constexpr u32 kDeathReqCtor = 0x02aeff1cu;
constexpr u32 kMemoryBarrier = 0x04005140u;
constexpr u32 kHorseGetType = 0x032e59d0u;
constexpr u32 kHorseCheckSwimState = 0x032e5c84u;
constexpr u32 kHorseCheckRideFlag = 0x032e5e74u;
constexpr u32 kHorseCheckSwimExit = 0x032e67e4u;
constexpr u32 kHorseStateCheck = 0x0330897cu;
constexpr u32 kHorseCanUnmount = 0x03399fdcu;
constexpr u32 kHorseMgrCheckA = 0x03314cd4u;
constexpr u32 kHorseMgrNotifyDie = 0x03317394u;
constexpr u32 kHorseMgrCheckB = 0x03317670u;
constexpr u32 kHorseMgrClear = 0x03317400u;
constexpr u32 kIsHorseOwned = 0x0331df04u;
constexpr u32 kLogHorseDie = 0x034de3d0u;

struct HorseSafeString {
    gptr<const char> data{};
    be<u32> vtbl{};
};
BOTW_CHECK_SIZE(HorseSafeString, 0x08);

struct HorseFixedSafeString {
    u8 raw[0x120]{};
};

struct HorseDeathRequest {
    u8 head[0x04]{};
    be<s32> life{};
    u8 mid[0x08]{};
    be<s32> paramA{};
    be<s32> paramB{};
    u8 tail[0x18]{};
};
BOTW_CHECK_SIZE(HorseDeathRequest, 0x30);

f32 getHorseGuestNaN() {
    auto& guard = botw::global_at<be<u32>, 0x10485d38u>();
    if (static_cast<u32>(guard) == 0u) {
        guard = 1u;
        botw::global_at<be<u32>, 0x10486b1cu>() = 0x7fc00000u;
    }
    return static_cast<f32>(botw::global_at<be<f32>, 0x10486b1cu>());
}

void atomicOrU32(be<u32>& target, u32 bits) {
    static_assert(sizeof(target) == sizeof(u32));
    static_assert(alignof(be<u32>) >= std::atomic_ref<u32>::required_alignment);
    const u32 bits_be = std::bit_cast<u32>(be<u32>(bits));
    std::atomic_ref<u32>(*reinterpret_cast<u32*>(&target))
        .fetch_or(bits_be, std::memory_order_acq_rel);
}

void atomicAndU32(be<u32>& target, u32 mask) {
    static_assert(sizeof(target) == sizeof(u32));
    static_assert(alignof(be<u32>) >= std::atomic_ref<u32>::required_alignment);
    const u32 mask_be = std::bit_cast<u32>(be<u32>(mask));
    std::atomic_ref<u32>(*reinterpret_cast<u32*>(&target))
        .fetch_and(mask_be, std::memory_order_acq_rel);
}

void spinLockAcquire(be<u32>& lock) {
    static_assert(sizeof(lock) == sizeof(u32));
    static_assert(alignof(be<u32>) >= std::atomic_ref<u32>::required_alignment);
    const u32 unlocked = std::bit_cast<u32>(be<u32>(0u));
    const u32 locked = std::bit_cast<u32>(be<u32>(1u));
    std::atomic_ref<u32> lock_word(*reinterpret_cast<u32*>(&lock));
    while (lock_word.load(std::memory_order_acquire) == locked) {
    }
    u32 expected = unlocked;
    while (!lock_word.compare_exchange_weak(expected, locked, std::memory_order_acquire,
                                            std::memory_order_relaxed)) {
        expected = unlocked;
    }
}

void spinLockRelease(be<u32>& lock) {
    const u32 unlocked = std::bit_cast<u32>(be<u32>(0u));
    const u32 locked = std::bit_cast<u32>(be<u32>(1u));
    std::atomic_ref<u32> lock_word(*reinterpret_cast<u32*>(&lock));
    u32 expected = locked;
    while (!lock_word.compare_exchange_weak(expected, unlocked, std::memory_order_release,
                                            std::memory_order_relaxed)) {
        expected = locked;
    }
}

bool safeStringEqualsSSHorse(const HorseSafeString& lhs, const HorseSafeString& rhs) {
    virtualCall<void>(&lhs, 4u, 2u);
    virtualCall<void>(&lhs, 4u, 2u);
    virtualCall<void>(&rhs, 4u, 2u);
    const char* a = rawPtr(lhs.data);
    const char* b = rawPtr(rhs.data);
    if (a == b)
        return true;
    for (u32 i = 0; i < kSafeStringMaxLen; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == 0u)
            return true;
    }
    return false;
}

bool isHorseChildFinished(const ksys::act::ai::ActionBase* child) {
    return virtualCall<bool>(child, 0x0cu, 4u);
}

bool isHorseChildFailed(const ksys::act::ai::ActionBase* child) {
    return virtualCall<bool>(child, 0x0cu, 3u);
}

} // namespace

bool Horse::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c5a4u, 0x1048c5a8u, 0x1010efe0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010ef68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010ef58u>>(type);
}

void Horse::sendDeathRequest_(void* horse, s32 param_a, s32 param_b) {
    botw::GuestLocal<HorseDeathRequest> req;
    botw::abi::call<void>(kDeathReqCtor, req.ptr());
    const auto* life_ptr = virtualCall<be<s32>*>(horse, 0xe8u, 86u);
    req->life = (life_ptr != nullptr) ? static_cast<s32>(*life_ptr) : 1;
    req->paramA = param_a;
    req->paramB = param_b;

    void* broker = virtualCall<void*>(horse, 0xe8u, 126u);
    void* target = rawPtr(fieldAt<gptr<void>>(broker, 0x0u));
    if (target == nullptr)
        return;
    auto& lock = fieldAt<be<u32>>(broker, 0x14u);
    spinLockAcquire(lock);
    virtualCall<void>(target, 0x0u, 4u, req.ptr());
    botw::abi::call<void>(kMemoryBarrier);
    spinLockRelease(lock);
}

bool Horse::isChildNamed_(const char* name) const {
    botw::GuestLocal<HorseSafeString> ss;
    ss->data = name;
    ss->vtbl = kSafeStringVtbl;
    return botw::abi::call<u32>(kIsCurrentChild, this, ss.ptr()) != 0u;
}

bool Horse::isChildNamedExact_(const char* name) const {
    botw::GuestLocal<HorseSafeString> ss;
    ss->data = name;
    ss->vtbl = kSafeStringVtbl;
    return botw::abi::call<u32>(kIsCurrentChild, this, ss.ptr()) == 1u;
}

void Horse::changeChildWithS32_(const char* child_name, const char* param_name, s32 value) {
    botw::GuestLocal<LocalStorage<0x688u>> pack;
    botw::abi::call<void>(kInlinePackCtor, pack.ptr(), 32u, 52u, kInlinePackCtorElem);
    fieldAt<be<u32>>(pack.ptr(), 0x678u) = 0u;
    botw::GuestLocal<HorseSafeString> key;
    key->data = param_name;
    key->vtbl = kSafeStringVtbl;
    botw::abi::call<void>(kInlinePackSetS32, pack.ptr(), value, key.ptr(), -1);
    botw::abi::call<void>(kChangeChild, this, child_name, pack.ptr());
    botw::abi::call<void>(kInlinePackDtor, pack.ptr(), 32u, 52u, kInlinePackDtorElem, 0u, 0u);
}

void Horse::changeChildWithBool_(const char* child_name, const char* param_name, bool value) {
    botw::GuestLocal<LocalStorage<0x688u>> pack;
    botw::abi::call<void>(kInlinePackCtor, pack.ptr(), 32u, 52u, kInlinePackCtorElem);
    fieldAt<be<u32>>(pack.ptr(), 0x678u) = 0u;
    botw::GuestLocal<HorseSafeString> key;
    key->data = param_name;
    key->vtbl = kSafeStringVtbl;
    botw::abi::call<void>(kInlinePackSetBool, pack.ptr(), value ? 1u : 0u, key.ptr(), -1);
    botw::abi::call<void>(kChangeChild, this, child_name, pack.ptr());
    botw::abi::call<void>(kInlinePackDtor, pack.ptr(), 32u, 52u, kInlinePackDtorElem, 0u, 0u);
}

void Horse::updateRidingAndStateFlags_(void* horse, void* horse_ai_state, bool flag_25) {
    const u8 state_byte = static_cast<u8>(fieldAt<be<u32>>(horse_ai_state, 0x100u));
    if (state_byte != 0u) {
        if (flag_25)
            atomicOrU32(fieldAt<be<u32>>(horse_ai_state, 0x108u), 1u);
        if (!isChildNamedExact_(rodataStr<0x1010f0d8u>("騎乗"))) {
            if (flag_25)
                atomicOrU32(fieldAt<be<u32>>(horse_ai_state, 0x108u), 1u);
            else
                atomicAndU32(fieldAt<be<u32>>(horse_ai_state, 0x108u), ~1u);
            botw::abi::call<void>(kChangeChild, this, rodataStr<0x1010f0d8u>("騎乗"), nullptr);
        }
    }

    if ((mFlags28 & 0x02u) != 0u) {
        const u8 cur_state = static_cast<u8>(fieldAt<be<u32>>(horse_ai_state, 0x100u));
        if (cur_state != 0u) {
            atomicOrU32(fieldAt<be<u32>>(horse_ai_state, 0x108u), 1u);
        } else if ((fieldAt<u8>(horse, 0xc4cu) & 0x02u) == 0u) {
            const auto* life_ptr = virtualCall<be<s32>*>(horse, 0xe8u, 86u);
            if (life_ptr == nullptr || static_cast<s32>(*life_ptr) > 0)
                sendDeathRequest_(horse, -1, -1);
        }
    } else if (botw::abi::call<bool>(kHorseCanUnmount, horse)) {
        mFlags28 = static_cast<u8>(mFlags28 | 0x02u);
    }

    if ((mFlags28 & 0x08u) != 0u) {
        const auto& appear_epona_as = botw::global_at<HorseSafeString, 0x1054d6f8u>();
        botw::abi::call<void>(kSetHorseASName, static_cast<u8*>(horse_ai_state) + 0x08u,
                              &appear_epona_as, 0u);
        mFlags28 = static_cast<u8>(mFlags28 & ~0x08u);
    }
}

bool Horse::tryEnterDeath_(void* horse, void* horse_ai_state) {
    const auto* life_ptr = virtualCall<be<s32>*>(horse, 0xe8u, 86u);
    if (life_ptr == nullptr || static_cast<s32>(*life_ptr) > 0)
        return false;
    if (fieldAt<be<u32>>(horse, 0xfcu) != 0u)
        return false;
    void* sub = rawPtr(fieldAt<gptr<void>>(horse, 0x4fcu));
    if (sub != nullptr && (static_cast<u32>(fieldAt<be<u32>>(sub, 0x0u)) & 0x20000u) != 0u)
        return false;

    if (isChildNamedExact_(rodataStr<0x1010f0e0u>("死亡")))
        return true;

    void* broker = virtualCall<void*>(horse, 0xe8u, 126u);
    const u32 death_code = virtualCall<u32>(broker, 0x1cu, 9u);
    if (void* horse_mgr = botw::global_at<gptr<void>, 0x1046d780u>(); horse_mgr != nullptr) {
        if (botw::abi::call<bool>(kHorseMgrCheckA, horse_mgr, horse))
            atomicOrU32(fieldAt<be<u32>>(horse, 0x7b0u), 8u);
        botw::abi::call<void>(kHorseMgrNotifyDie, horse_mgr, horse, 0u, 1u, death_code);
        if (botw::abi::call<bool>(kHorseMgrCheckB, horse_mgr, rawPtr(mActor)))
            botw::abi::call<void>(kHorseMgrClear, horse_mgr, 0u);
    }

    botw::GuestLocal<HorseSafeString> suffix;
    suffix->data = rodataStr<0x10263a00u>("");
    suffix->vtbl = kSafeStringVtbl;
    if (botw::abi::call<bool>(kIsHorseOwned, static_cast<u8*>(horse_ai_state) + 0x100u)) {
        botw::GuestLocal<HorseSafeString> owned_ss;
        owned_ss->data = rodataStr<0x1010f0c8u>("(Owned)");
        owned_ss->vtbl = kSafeStringVtbl;
        botw::abi::call<void>(kSafeStringAssign, suffix.ptr(), owned_ss.ptr());
    } else {
        const u32 rider_kind = static_cast<u32>(fieldAt<be<u32>>(horse_ai_state, 0x104u));
        if (rider_kind == 1u) {
            botw::GuestLocal<HorseSafeString> s;
            s->data = rodataStr<0x1010f158u>("(ByPlayer)");
            s->vtbl = kSafeStringVtbl;
            botw::abi::call<void>(kSafeStringAssign, suffix.ptr(), s.ptr());
        } else if (rider_kind == 2u) {
            botw::GuestLocal<HorseSafeString> s;
            s->data = rodataStr<0x1010f134u>("(ByEnemy)");
            s->vtbl = kSafeStringVtbl;
            botw::abi::call<void>(kSafeStringAssign, suffix.ptr(), s.ptr());
        } else if (rider_kind == 3u) {
            botw::GuestLocal<HorseSafeString> s;
            s->data = rodataStr<0x1010f0d0u>("(ByNPC)");
            s->vtbl = kSafeStringVtbl;
            botw::abi::call<void>(kSafeStringAssign, suffix.ptr(), s.ptr());
        }
    }

    botw::GuestLocal<HorseSafeString> log_key;
    log_key->data = rodataStr<0x1010f164u>("HorseDie");
    log_key->vtbl = kSafeStringVtbl;
    virtualCall<void>(static_cast<u8*>(horse) + 0x04u, 0x04u, 2u);
    virtualCall<void>(suffix.ptr(), 4u, 2u);

    botw::GuestLocal<HorseFixedSafeString> formatted;
    const f32 px = static_cast<f32>(fieldAt<be<f32>>(horse, 0x204u));
    const f32 py = static_cast<f32>(fieldAt<be<f32>>(horse, 0x214u));
    const f32 pz = static_cast<f32>(fieldAt<be<f32>>(horse, 0x224u));
    const char* actor_name = rawPtr(fieldAt<gptr<const char>>(horse, 0x04u));
    botw::abi::call<void*>(kFormatFixedSafeString, formatted.ptr(),
                           rodataStr<0x1010f170u>("%s%s %08x %.0f %.0f %.0f"), actor_name,
                           rawPtr(suffix->data), death_code, px, py, pz);
    void* logger = botw::global_at<gptr<void>, 0x1046fefcu>();
    botw::abi::call<void>(kLogHorseDie, logger, log_key.ptr(), formatted.ptr());

    botw::abi::call<void>(kChangeChild, this, rodataStr<0x1010f0e0u>("死亡"), nullptr);
    return true;
}

bool Horse::tryHandleAbyssAndSwim_(void* horse, bool flag_25, u8 state_byte) {
    const char* abyss_name = rodataStr<0x1010f18cu>("奈落復帰");
    if (isChildNamed_(abyss_name)) {
        auto* child = vcallGetCurrentChild();
        if (!isHorseChildFinished(child) && !isHorseChildFailed(child))
            return true;
    }

    if (state_byte == 0u && flag_25) {
        if (!isChildNamedExact_(abyss_name))
            botw::abi::call<void>(kChangeChild, this, abyss_name, nullptr);
        return true;
    }

    const char* swim_name = rodataStr<0x1010f0e8u>("泳ぐ");
    if (isChildNamed_(swim_name)) {
        auto* child = vcallGetCurrentChild();
        if (isHorseChildFinished(child)) {
            botw::GuestLocal<LocalStorage<0x688u>> pack;
            botw::abi::call<void>(kInlinePackCtor, pack.ptr(), 32u, 52u, kInlinePackCtorElem);
            fieldAt<be<u32>>(pack.ptr(), 0x678u) = 0u;
            botw::GuestLocal<sead::Vector3f> pos;
            const f32 nan_v = getHorseGuestNaN();
            pos->x = nan_v;
            pos->y = nan_v;
            pos->z = nan_v;
            botw::GuestLocal<HorseSafeString> key;
            key->data = rodataStr<0x1010f140u>("TargetPos");
            key->vtbl = kSafeStringVtbl;
            botw::abi::call<void>(kInlinePackSetVec3, pack.ptr(), pos.ptr(), key.ptr(), -1);
            botw::abi::call<void>(kChangeChild, this, rodataStr<0x1010f19cu>("泳ぐ終了待ち"),
                                  pack.ptr());
            botw::abi::call<void>(kInlinePackDtor, pack.ptr(), 32u, 52u, kInlinePackDtorElem, 0u,
                                  0u);
            return true;
        }
    }

    if (isChildNamed_(swim_name)) {
        auto* child = vcallGetCurrentChild();
        if (!isHorseChildFinished(child) && !isHorseChildFailed(child))
            return true;
    }

    if (!flag_25 && botw::abi::call<bool>(kHorseCheckSwimState, horse) &&
        !botw::abi::call<bool>(kHorseCheckSwimExit, horse) && (mFlags28 & 0x30u) == 0u) {
        if (!isChildNamedExact_(swim_name))
            botw::abi::call<void>(kChangeChild, this, swim_name, nullptr);
        return true;
    }
    return false;
}

bool Horse::tryHandleFreezeAndShock_(void* horse, u8 state_byte) {
    const char* freeze_name = rodataStr<0x1010f0f0u>("凍結");
    if (isChildNamed_(freeze_name)) {
        auto* child = vcallGetCurrentChild();
        if (isHorseChildFinished(child) || isHorseChildFailed(child)) {
            botw::abi::call<void>(kChangeChild, this, rodataStr<0x1010f118u>("凍結・痺れ終了待ち"),
                                  nullptr);
        }
        return true;
    }

    if ((static_cast<u16>(fieldAt<be<u16>>(horse, 0xb4cu)) & 0x8u) != 0u &&
        (mFlags28 & 0x30u) == 0u) {
        if (!isChildNamedExact_(freeze_name)) {
            changeChildWithBool_(freeze_name, rodataStr<0x1010f1b0u>("IsEnableThrowOffAttack"),
                                 state_byte != 0u);
        }
        return true;
    }

    const char* shock_name = rodataStr<0x1010f0f8u>("痺れ");
    if (isChildNamed_(shock_name)) {
        auto* child = vcallGetCurrentChild();
        if (isHorseChildFinished(child) || isHorseChildFailed(child)) {
            botw::abi::call<void>(kChangeChild, this, rodataStr<0x1010f118u>("凍結・痺れ終了待ち"),
                                  nullptr);
        }
        return true;
    }

    if ((static_cast<u16>(fieldAt<be<u16>>(horse, 0xb4cu)) & 0x10u) != 0u &&
        (mFlags28 & 0x30u) == 0u) {
        if (!isChildNamedExact_(shock_name)) {
            changeChildWithBool_(shock_name, rodataStr<0x1010f1b0u>("IsEnableThrowOffAttack"),
                                 state_byte != 0u);
        }
        return true;
    }
    return false;
}

bool Horse::tryHandleFall_(void* horse, void* horse_ai_state, const void* prev_as) {
    const char* fall_name = rodataStr<0x1010f100u>("落下");
    const char* non_ride_name = rodataStr<0x1010f14cu>("非騎乗");
    const char* child_sel_key = rodataStr<0x1010f1c8u>("ChildSelectAtFirst");

    if (isChildNamed_(fall_name)) {
        auto* child = vcallGetCurrentChild();
        if (isHorseChildFinished(child) || isHorseChildFailed(child)) {
            if ((mFlags28 & 0x01u) == 0u) {
                changeChildWithS32_(non_ride_name, child_sel_key, -1);
                return true;
            }
            if ((fieldAt<u8>(horse, 0xc4cu) & 0x02u) != 0u) {
                changeChildWithS32_(non_ride_name, child_sel_key, -1);
                mFlags28 = static_cast<u8>(mFlags28 & ~0x01u);
                return true;
            }
            const auto* life_ptr = virtualCall<be<s32>*>(horse, 0xe8u, 86u);
            if (life_ptr == nullptr || static_cast<s32>(*life_ptr) > 0)
                sendDeathRequest_(horse, 15, 25);
            mFlags28 = static_cast<u8>(mFlags28 & ~0x01u);
            return true;
        }
    }

    const f32 fall_base_y = static_cast<f32>(fieldAt<be<f32>>(horse_ai_state, 0x1c0u));
    const f32 actor_y = static_cast<f32>(fieldAt<be<f32>>(horse, 0x214u));
    const f32 fall_y = fall_base_y - static_cast<f32>(*rawPtr(mDistanceFall_s));
    const auto& fall_down_as = botw::global_at<HorseSafeString, 0x1054d658u>();

    bool in_fall = actor_y < fall_y;
    if (!in_fall) {
        in_fall =
            safeStringEqualsSSHorse(*static_cast<const HorseSafeString*>(prev_as), fall_down_as);
    }

    if (in_fall && (mFlags28 & 0x30u) == 0u) {
        if (!isChildNamedExact_(fall_name))
            botw::abi::call<void>(kChangeChild, this, fall_name, nullptr);
        const f32 die_y = fall_base_y - static_cast<f32>(*rawPtr(mDistanceFallDie_s));
        if (actor_y < die_y) {
            if (botw::abi::call<s32>(kHorseGetType, horse) != 9) {
                botw::abi::call<void>(kSetFlagBit, &mFlags28, 1u);
                return true;
            }
            if ((fieldAt<u8>(horse, 0xc4cu) & 0x02u) == 0u) {
                const auto* life_ptr = virtualCall<be<s32>*>(horse, 0xe8u, 86u);
                if (life_ptr == nullptr || static_cast<s32>(*life_ptr) > 0)
                    sendDeathRequest_(horse, 15, 25);
            }
        }
        return true;
    }

    botw::GuestLocal<HorseSafeString> swim_wait_ss;
    botw::abi::call<void>(kSafeStringInit, swim_wait_ss.ptr(),
                          rodataStr<0x1010f19cu>("泳ぐ終了待ち"));
    const bool wait_swim_active =
        botw::abi::call<u32>(kIsCurrentChild, this, swim_wait_ss.ptr()) != 0u &&
        !botw::abi::call<bool>(kIsChildDone, vcallGetCurrentChild());
    botw::abi::call<void>(kSafeStringDtor, swim_wait_ss.ptr(), 2u);
    if (wait_swim_active)
        return true;

    botw::GuestLocal<HorseSafeString> freeze_wait_ss;
    botw::abi::call<void>(kSafeStringInit, freeze_wait_ss.ptr(),
                          rodataStr<0x1010f118u>("凍結・痺れ終了待ち"));
    const bool wait_freeze_active =
        botw::abi::call<u32>(kIsCurrentChild, this, freeze_wait_ss.ptr()) != 0u &&
        !botw::abi::call<bool>(kIsChildDone, vcallGetCurrentChild());
    botw::abi::call<void>(kSafeStringDtor, freeze_wait_ss.ptr(), 2u);
    return wait_freeze_active;
}

void Horse::updatePostWaitOrUnmount_(void* horse_ai_state, const void* prev_as) {
    if (botw::abi::call<u32>(kReadStateByte, static_cast<u8*>(horse_ai_state) + 0x100u) != 0u)
        return;

    const char* non_ride_name = rodataStr<0x1010f14cu>("非騎乗");
    const char* child_sel_key = rodataStr<0x1010f1c8u>("ChildSelectAtFirst");
    if (isChildNamedExact_(non_ride_name))
        return;

    botw::GuestLocal<HorseSafeString> throw_off_ss;
    throw_off_ss->data = rodataStr<0x1010f108u>("落馬させる");
    throw_off_ss->vtbl = kSafeStringVtbl;
    if (botw::abi::call<bool>(kIsChildByNameEx, this, throw_off_ss.ptr())) {
        if (!botw::abi::call<bool>(kIsChildDone, vcallGetCurrentChild()))
            return;
        botw::abi::call<void>(kChangeChild, this, rodataStr<0x1010f1dcu>("落馬終了待ち"), nullptr);
        return;
    }

    if (isChildNamed_(rodataStr<0x1010f1dcu>("落馬終了待ち"))) {
        auto* child = vcallGetCurrentChild();
        if (!isHorseChildFinished(child) && !isHorseChildFailed(child))
            return;
        const s32 rider_kind = static_cast<s32>(fieldAt<be<s32>>(horse_ai_state, 0x104u));
        changeChildWithS32_(non_ride_name, child_sel_key, (rider_kind != 1) ? 0 : -1);
        return;
    }

    if (isChildNamed_(rodataStr<0x1010f0e8u>("泳ぐ"))) {
        changeChildWithS32_(non_ride_name, child_sel_key, -1);
        return;
    }

    botw::GuestLocal<LocalStorage<0x688u>> pack;
    botw::abi::call<void>(kInlinePackCtor, pack.ptr(), 32u, 52u, kInlinePackCtorElem);
    fieldAt<be<u32>>(pack.ptr(), 0x678u) = 0u;

    s32 select_idx = 0;
    bool use_zero = true;
    if ((static_cast<u32>(fieldAt<be<u32>>(horse_ai_state, 0x0u)) & 0x400u) == 0u &&
        static_cast<s32>(fieldAt<be<s32>>(horse_ai_state, 0x104u)) == 1) {
        if (botw::abi::call<bool>(kIsHorseOwned, static_cast<u8*>(horse_ai_state) + 0x100u)) {
            use_zero = false;
        } else {
            use_zero = isChildNamed_(rodataStr<0x1010f118u>("凍結・痺れ終了待ち"));
        }
    }
    if (!use_zero) {
        const auto& damage_as = botw::global_at<HorseSafeString, 0x1054d670u>();
        select_idx =
            safeStringEqualsSSHorse(*static_cast<const HorseSafeString*>(prev_as), damage_as) ? 1
                                                                                              : -1;
    }

    botw::GuestLocal<HorseSafeString> key;
    key->data = child_sel_key;
    key->vtbl = kSafeStringVtbl;
    botw::abi::call<void>(kInlinePackSetS32, pack.ptr(), select_idx, key.ptr(), -1);
    botw::abi::call<void>(kChangeChild, this, non_ride_name, pack.ptr());
    botw::abi::call<void>(kInlinePackDtor, pack.ptr(), 32u, 52u, kInlinePackDtorElem, 0u, 0u);
}

void Horse::calc_() {
    void* horse = dynamicCast<HorseCalcTypeNode>(rawPtr(mActor), 0xE8u);
    void* horse_ai_state = virtualCall<void*>(rawPtr(mActor), 0xe8u, 130u);
    if (horse == nullptr || horse_ai_state == nullptr)
        return;

    botw::abi::call<void>(kHorsePreUpdate, this);
    void* as_ctrl = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
    const void* prev_as = botw::abi::call<const void*>(kGetPrevASName, as_ctrl, 0, 0);
    botw::abi::call<void>(kHorseCalcHelperA, this);
    botw::abi::call<void>(kHorseCalcHelperB, this);

    bool flag_25 = false;
    if (botw::abi::call<bool>(kHorseCheckRideFlag, horse) ||
        (static_cast<u16>(fieldAt<be<u16>>(horse, 0xb4cu)) & 0x400u) != 0u ||
        botw::abi::call<bool>(kHorseStateCheck, horse_ai_state)) {
        flag_25 = (mFlags28 & 0x30u) == 0u;
    }

    updateRidingAndStateFlags_(horse, horse_ai_state, flag_25);

    if (tryEnterDeath_(horse, horse_ai_state))
        return;

    const u8 state_byte = static_cast<u8>(fieldAt<be<u32>>(horse_ai_state, 0x100u));
    if (tryHandleAbyssAndSwim_(horse, flag_25, state_byte))
        return;
    if (tryHandleFreezeAndShock_(horse, state_byte))
        return;
    if (tryHandleFall_(horse, horse_ai_state, prev_as))
        return;

    updatePostWaitOrUnmount_(horse_ai_state, prev_as);
}

void Horse::leave_() { botw::abi::tail_call<void>(0x026b0284u, this); }

void Horse::loadParams_() {
    getStaticParam(&mDistanceFall_s, "DistanceFall");
    getStaticParam(&mDistanceFallDie_s, "DistanceFallDie");
}

bool Horse::handleMessage_(const ksys::Message& message) {
    void* actor = rawPtr(mActor);
    auto* rtti_init = botw::global_ptr_at<be<u32>, 0x10487250u>();
    auto* rtti_ptr = botw::global_ptr_at<be<u32>, 0x1048724cu>();
    if (static_cast<u32>(*rtti_init) == 0u) {
        *rtti_init = 1u;
        *rtti_ptr = 0x1010f010u;
    }
    if (actor == nullptr || virtualCall<u32>(actor, 0xe8u, 0u, rtti_ptr) == 0u)
        actor = nullptr;

    void* sub_ctrl = virtualCall<void*>(rawPtr(mActor), 0xe8u, 130u);
    const u32 msg_type = msgType(message);

    if (msg_type == 0x03000007u) {
        if (actor != nullptr && sub_ctrl != nullptr &&
            (static_cast<u32>(fieldAt<be<u32>>(sub_ctrl, 0x100u)) & 0xffu) != 0u) {
#if BOTW_GUEST_LAYOUT
            auto* flag_word = botw::guest_to_host<u32>(botw::host_to_guest(sub_ctrl) + 0x108u);
            constexpr u32 kBeBit0 =
                std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
            __atomic_fetch_or(flag_word, kBeBit0, __ATOMIC_SEQ_CST);
#else
            fieldAt<be<u32>>(sub_ctrl, 0x108u) =
                static_cast<u32>(fieldAt<be<u32>>(sub_ctrl, 0x108u)) | 1u;
#endif
            return true;
        }
        aiChangeChildRaw(this, rodataStr<0x1010f204u>(""), nullptr);
        return true;
    }

    if (msg_type == 0x03800001u) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x1010f214u>(""))) {
            changeChildWithNegOneInt(this);
            return false;
        }
        if (!aiIsCurrentChildRaw(this, rodataStr<0x1010f1f8u>(""))) {
            setGdtRiderState(1);
            return true;
        }
        return false;
    }

    if (msg_type < 0x0380001du || msg_type > 0x0380001eu)
        return false;

    bool has_ride_child = true;
    if (!aiIsCurrentChildRaw(this, rodataStr<0x1010f1f0u>(""))) {
        if (!aiIsCurrentChildRaw(this, rodataStr<0x1010f214u>("")))
            has_ride_child = false;
    }
    const bool is_riding_child = aiIsCurrentChildRaw(this, rodataStr<0x1010f1f8u>(""));

    if ((fieldAt<u8>(this, 0x28u) & 0x30u) != 0u)
        return true;

    if (has_ride_child || is_riding_child) {
        if (sub_ctrl == nullptr ||
            (static_cast<u32>(fieldAt<be<u32>>(sub_ctrl, 0x100u)) & 0xffu) == 0u) {
            void* data = msgData(message);
            if (data == nullptr)
                return true;
            if (has_ride_child)
                changeChildWithNegOneInt(this);
            if (msg_type == 0x0380001eu)
                botw::abi::call<void>(0x026b1fc0u, this);
            else
                botw::abi::call<void>(0x026b20c8u, this, data);
            return true;
        }
    }

    if (sub_ctrl != nullptr &&
        (static_cast<u32>(fieldAt<be<u32>>(sub_ctrl, 0x100u)) & 0xffu) == 1u) {
        return true;
    }

    setGdtRiderState(2);
    return true;
}

BOTW_EXPORT(0x026b2cd8, &Horse::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026b2d94, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026b084c, &Horse::calc_);
BOTW_EXPORT(0x026b1fbc, &Horse::leave_);
BOTW_EXPORT(0x026b21b4, &Horse::handleMessage_);
BOTW_EXPORT(0x026b2640, &Horse::loadParams_);

} // namespace uking::ai
