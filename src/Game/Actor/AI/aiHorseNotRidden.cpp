// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include <atomic>
#include <bit>
#include <cmath>
#include <limits>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiHorseNotRidden.h"

namespace uking::ai {

namespace {

using HorseActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x1048688cu, 0x104868f0u, 0x1010fd04u>;
using BaseActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1010fcf4u>;

constexpr u32 kSafeStringVtbl = 0x10263910u;
constexpr u32 kSafeStringMaxLen = 0x80001u;
constexpr u32 kGetDynamicParamBaseProcLink = 0x026bcba4u;
constexpr u32 kGetPtrGenericBaseProcLink = 0x026bc810u;
constexpr u32 kChangeChild = 0x037b8284u;
constexpr u32 kIsCurrentChild = 0x037b82e8u;
constexpr u32 kSetFailed = 0x030ea2e0u;
constexpr u32 kGetChildName = 0x030ea5e4u;
constexpr u32 kSafeStringInit = 0x026bc77cu;
constexpr u32 kSafeStringDtor = 0x026bc618u;
constexpr u32 kSafeStringEquals = 0x026bc648u;
constexpr u32 kSafeStringStartsWith = 0x026bc730u;
constexpr u32 kSafeStringStartsWithAttack = 0x026bcf0cu;
constexpr u32 kIsChildActive = 0x026bc960u;
constexpr u32 kClearBitFlag = 0x026bcee0u;
constexpr u32 kCopyVec3 = 0x026bc62cu;
constexpr u32 kSetHorseFlag = 0x032e6824u;
constexpr u32 kLockAcquire = 0x030bb668u;
constexpr u32 kLockRelease = 0x030bb69cu;
constexpr u32 kInlinePackCtor = 0x0420cbd8u;
constexpr u32 kInlinePackDtor = 0x0420cd64u;
constexpr u32 kInlinePackCtorElem = 0x026bc854u;
constexpr u32 kInlinePackDtorElem = 0x026bc8f0u;
constexpr u32 kInlinePackSetLink = 0x030ec8d0u;
constexpr u32 kInlinePackSetF32 = 0x030ec75cu;
constexpr u32 kSetGameDataS32 = 0x0320400cu;
constexpr u32 kGetPrevASName = 0x0370e458u;
constexpr u32 kSetASState = 0x03713060u;
constexpr u32 kSetHorseASName = 0x032fe034u;
constexpr u32 kCommitHorseAS = 0x0330008cu;
constexpr u32 kIsASReadyForStagger = 0x0330ca28u;
constexpr u32 kCheckStaggerFrame = 0x026b8080u;
constexpr u32 kCheckTargetActionA = 0x026b8574u;
constexpr u32 kCheckTargetActionB = 0x026b914cu;
constexpr u32 kTryAttackA = 0x026b96a0u;
constexpr u32 kTryAttackB = 0x026b9878u;
constexpr u32 kTryAttackC = 0x026b9b78u;
constexpr u32 kTryAttackD = 0x026b9fd4u;
constexpr u32 kCheckHorseState = 0x0331df04u;
constexpr u32 kCanEnterPostEscapeWander = 0x032e4260u;
constexpr u32 kWorldCellCheckA = 0x0348367cu;
constexpr u32 kWorldCellCheckB = 0x03483828u;
constexpr u32 kResetSub64 = 0x02b52728u;
constexpr u32 kResetTimer = 0x0379241cu;
constexpr u32 kGetDefaultPtrParam = 0x030eb620u;
constexpr u32 kBaseProcMgrLock = 0x0378d87cu;
constexpr u32 kBaseProcMgrGet = 0x0378d8dcu;
constexpr u32 kBaseProcLinkIsValid = 0x0378da88u;
constexpr u32 kActorRefAcquire = 0x031f9dc0u;
constexpr u32 kActorRefDtor = 0x031f9d70u;
constexpr u32 kActorRefGetId = 0x030e08e8u;

struct HorseNotRiddenSafeString {
    gptr<const char> data{};
    be<u32> vtbl{};
};
BOTW_CHECK_SIZE(HorseNotRiddenSafeString, 0x08);

struct HorseNotRiddenBaseProcLink {
    gptr<void> mgr{};
    be<s32> id{};
    u8 flag{};
    u8 pad[3]{};
};
BOTW_CHECK_SIZE(HorseNotRiddenBaseProcLink, 0x0c);

struct HorseNotRiddenActorRef {
    u8 flag0{};
    u8 pad[3]{};
    be<u32> word4{};
    u8 flag8{};
    u8 pad2[3]{};
};
BOTW_CHECK_SIZE(HorseNotRiddenActorRef, 0x0c);

struct ActorLockIterStorage {
    be<u8> valid{};
    u8 pad[3]{};
    be<u32> idx{};
    be<u8> flag{};
    u8 pad2[3]{};
};
BOTW_CHECK_SIZE(ActorLockIterStorage, 0x0c);

struct HorseNotRiddenPmf {
    be<s16> delta{};
    be<s16> index{};
    be<u32> fn{};
};
BOTW_CHECK_SIZE(HorseNotRiddenPmf, 0x08);

f32 getGuestNaN() {
    auto& guard = botw::global_at<be<u32>, 0x10485d38u>();
    if (static_cast<u32>(guard) == 0u) {
        guard = 1u;
        botw::global_at<be<u32>, 0x10486b1cu>() = 0x7fc00000u;
    }
    return static_cast<f32>(botw::global_at<be<f32>, 0x10486b1cu>());
}

bool cstrEqualsInline(const char* a, const char* b) {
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

bool safeStringEqualsSS(const HorseNotRiddenSafeString& lhs, const HorseNotRiddenSafeString& rhs) {
    virtualCall<void>(&lhs, 4u, 2u);
    virtualCall<void>(&lhs, 4u, 2u);
    virtualCall<void>(&rhs, 4u, 2u);
    return cstrEqualsInline(rawPtr(lhs.data), rawPtr(rhs.data));
}

bool safeStringEqualsInline(const HorseNotRiddenSafeString& lhs, const char* rhs) {
    botw::GuestLocal<HorseNotRiddenSafeString> lit;
    lit->data = rhs;
    lit->vtbl = kSafeStringVtbl;
    return safeStringEqualsSS(lhs, *lit);
}

bool safeStringEqualsRaw(const void* lhs_ptr, const char* rhs) {
    const auto* lhs = static_cast<const HorseNotRiddenSafeString*>(lhs_ptr);
    botw::GuestLocal<HorseNotRiddenSafeString> lit;
    lit->data = rhs;
    lit->vtbl = kSafeStringVtbl;
    virtualCall<void>(lhs, 4u, 2u);
    virtualCall<void>(lhs, 4u, 2u);
    virtualCall<void>(lit.ptr(), 4u, 2u);
    return cstrEqualsInline(rawPtr(lhs->data), rawPtr(lit->data));
}

bool startsWithRaw(const char* str, const char* prefix) {
    for (u32 i = 0;; ++i) {
        const u8 cp = static_cast<u8>(prefix[i]);
        if (cp == 0u)
            return true;
        if (static_cast<u8>(str[i]) != cp)
            return false;
    }
}

bool isAttackChildName(const char* child_name) {
    return startsWithRaw(child_name, rodataStr<0x1010fd54u>("前攻撃")) ||
           startsWithRaw(child_name, rodataStr<0x1010fd60u>("後攻撃"));
}

bool isChildSlot3True(const ksys::act::ai::ActionBase* child) {
    return virtualCall<bool>(child, 0x0cu, 3u);
}

bool isChildSlot4True(const ksys::act::ai::ActionBase* child) {
    return virtualCall<bool>(child, 0x0cu, 4u);
}

bool isChildSlot5True(const ksys::act::ai::ActionBase* child) {
    return virtualCall<bool>(child, 0x0cu, 5u);
}

} // namespace

bool HorseNotRidden::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c5acu, 0x1048c5c8u, 0x1010fce4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010fcd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010fcc4u>>(type);
}

bool HorseNotRidden::init_(sead::Heap* heap) {
    (void)heap;
    if (auto* horse = dynamicCast<HorseActorTypeNode>(static_cast<void*>(mActor), 0xE8u)) {
        if (botw::abi::call<s32>(0x032e59d0u, horse) == 9) {
            botw::abi::call<void>(0x026b7ba0u, this);
            void* mgr = botw::global_at<gptr<void>, 0x1046d5b0u>();
            botw::abi::call<void>(0x03205fb8u, mgr, &fieldAt<u8>(this, 0xBC));
        }
    }
    return true;
}

void HorseNotRidden::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = rawPtr(mActor);
    fieldAt<u8>(this, 0x109u) = 0u;

    void* sub_39c = rawPtr(fieldAt<gptr<void>>(actor, 0x39cu));
    void* sub_78 = rawPtr(fieldAt<gptr<void>>(sub_39c, 0x78u));
    const u32 count = fieldAt<be<u32>>(sub_78, 0x240u);
    u8* entry_slot = rawPtr(fieldAt<gptr<u8>>(sub_78, 0x244u));
    if (count > 0x33u)
        entry_slot += 0xccu;
    void* entry = rawPtr(*reinterpret_cast<gptr<void>*>(entry_slot));
    if (fieldAt<u8>(entry, 0x2cu) != 0u) {
        fieldAt<u8>(this, 0x109u) = 0x10u;
        aiChangeChildRaw(this, rodataStr<0x1010fd94u>(""));
        return;
    }

    botw::abi::call<void>(0x02b526e8u, &fieldAt<u8>(this, 0x64u));
    const u32 res = botw::abi::call<u32>(0x0330cab4u, rawPtr(fieldAt<gptr<void>>(actor, 0x38cu)));
    const u32 init_timer = botw::global_at<be<u32>, 0x1010fd88u>();
    if (res == 0u)
        fieldAt<u8>(this, 0x109u) &= ~1u;
    else
        fieldAt<u8>(this, 0x109u) |= 1u;

    fieldAt<be<u32>>(this, 0xa0u) = init_timer;
    fieldAt<be<u32>>(this, 0x90u) = init_timer;
    fieldAt<be<s32>>(this, 0xb8u) = -1;

    if (botw::global_at<be<u32>, 0x10485d38u>() == 0u) {
        botw::global_at<be<u32>, 0x10485d38u>() = 1u;
        botw::global_at<be<u32>, 0x10486b1cu>() = 0x7fc00000u;
    }
    const u32 nan_bits = botw::global_at<be<u32>, 0x10486b1cu>();
    const u32 zero_bits = botw::global_at<be<u32>, 0x1010fd6cu>();
    fieldAt<be<u32>>(this, 0xacu) = nan_bits;
    fieldAt<be<u32>>(this, 0xfcu) = zero_bits;
    fieldAt<be<u32>>(this, 0x104u) = zero_bits;
    fieldAt<be<u32>>(this, 0x100u) = zero_bits;
    fieldAt<be<u32>>(this, 0xa8u) = nan_bits;
    fieldAt<be<u32>>(this, 0xa4u) = nan_bits;

    void* state_info = virtualCall<void*>(actor, 0xe8u, (0x41cu - 0x0cu) / 8u);
    const u32 child_sel = fieldAt<be<u32>>(rawPtr(mChildSelectAtFirst_d), 0x0u);
    if (child_sel == 0u) {
        aiChangeChildRaw(this, rodataStr<0x1010fd8cu>(""));
        fieldAt<u8>(this, 0x109u) |= 2u;
        return;
    }
    if (child_sel == 1u) {
        aiChangeChildRaw(this, rodataStr<0x1010fda4u>(""));
        return;
    }

    if (state_info != nullptr &&
        botw::abi::call<u32>(0x0331df04u, &fieldAt<u8>(state_info, 0x100u)) != 0u) {
        if (auto* horse = dynamicCast<HorseActorTypeNode>(actor, 0xe8u)) {
            botw::abi::call<void>(0x032e5f88u, horse, 1u);
            fieldAt<u8>(this, 0x109u) |= 0x20u;
        }
        aiChangeChildRaw(this, rodataStr<0x1010fd94u>(""));
        return;
    }

    if (rawPtr(fieldAt<gptr<void>>(actor, 0xfcu)) != nullptr) {
        aiChangeChildRaw(this, rodataStr<0x1010fd94u>(""));
        return;
    }
    if (void* flag_4fc = rawPtr(fieldAt<gptr<void>>(actor, 0x4fcu))) {
        if (((fieldAt<be<u32>>(flag_4fc, 0x0u) >> 17) & 1u) != 0u) {
            aiChangeChildRaw(this, rodataStr<0x1010fd94u>(""));
            return;
        }
    }
    if (state_info != nullptr && fieldAt<be<s32>>(state_info, 0x104u) == 1 &&
        (fieldAt<u8>(state_info, 0xfu) != 0u || fieldAt<u8>(state_info, 0xdu) != 0u)) {
        aiChangeChildRaw(this, rodataStr<0x1010fd94u>(""));
        return;
    }
    aiChangeChildRaw(this, rodataStr<0x1010fdc4u>(""));
}

void HorseNotRidden::leave_() {
    if ((fieldAt<u8>(this, 0x109u) & 0x10u) != 0u)
        return;

    if (auto* horse = dynamicCast<HorseActorTypeNode>(rawPtr(mActor), 0xe8u))
        botw::abi::call<void>(0x032e6824u, horse, 0u);

    if ((fieldAt<u8>(this, 0x109u) & 1u) != 0u) {
        if (void* field_38c = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x38cu)))
            botw::abi::call<void>(0x0317be7cu, field_38c);
    }

    if ((fieldAt<u8>(this, 0x109u) & 0x20u) != 0u) {
        if (auto* horse = dynamicCast<HorseActorTypeNode>(rawPtr(mActor), 0xe8u)) {
            botw::abi::call<void>(0x032e5fd4u, horse);
            botw::abi::call<void>(0x032e5f88u, horse, 0u);
        }
    }

    void* actor = rawPtr(mActor);
    void* state_info = virtualCall<void*>(actor, 0xe8u, (0x41cu - 0x0cu) / 8u);
    if (state_info == nullptr || (fieldAt<be<u32>>(state_info, 0x100u) & 0xffu) != 1u)
        return;

    auto* horse = dynamicCast<HorseActorTypeNode>(rawPtr(mActor), 0xe8u);
    if (horse == nullptr)
        return;

    void* broker = rawPtr(fieldAt<gptr<void>>(horse, 0x798u));
    if (broker == nullptr) {
        botw::GuestLocal<ActorLockIterStorage> link_handle{};
        link_handle->valid = false;
        link_handle->idx = 0u;
        link_handle->flag = false;

        const s32 idx = fieldAt<be<s32>>(horse, 0x78cu);
        if (idx == -1) {
            botw::abi::call<void>(0x031f9dc0u, link_handle.ptr(), nullptr);
        } else {
            void* lock_owner = rawPtr(fieldAt<gptr<void>>(horse, 0x788u));
            void* mutex = botw::abi::call<void*>(0x0378d87cu, lock_owner);
            void* proc =
                botw::abi::call<void*>(0x0378d8dcu, lock_owner, idx, fieldAt<u8>(horse, 0x790u));
            void* linked = nullptr;
            if (proc != nullptr) {
                void* base_actor = dynamicCast<BaseActorTypeNode>(proc, 0xe8u);
                linked = botw::abi::call<void*>(0x031f9dc0u, link_handle.ptr(), base_actor);
            }
            if (mutex != nullptr)
                botw::abi::call<void>(0x030bb69cu, mutex);
            if (linked != nullptr)
                broker = botw::abi::call<void*>(0x032eef64u, link_handle.ptr());
        }
        botw::abi::call<void>(0x031f9d70u, link_handle.ptr(), 2);
        if (broker == nullptr)
            return;
    }

    void* cur_actor = rawPtr(mActor);
    fieldAt<be<u32>>(this, 0xfcu) = fieldAt<be<u32>>(cur_actor, 0x204u);
    fieldAt<be<u32>>(this, 0x100u) = fieldAt<be<u32>>(cur_actor, 0x214u);
    fieldAt<be<u32>>(this, 0x104u) = fieldAt<be<u32>>(cur_actor, 0x224u);
    botw::GuestLocal<be<u32>> msg_type(0x03800010u);
    sendMessageToBroker(*static_cast<const ksys::MesTransceiverId*>(broker),
                        *reinterpret_cast<const ksys::MessageType*>(msg_type.ptr()),
                        &fieldAt<u8>(this, 0xfcu));
}

void HorseNotRidden::updateTargetActorId_(ksys::act::ai::ActionBase* child) {
    botw::GuestLocal<gptr<void>> out_ptr;
    botw::GuestLocal<gptr<void>> default_ptr;
    botw::GuestLocal<HorseNotRiddenSafeString> key;
    botw::GuestLocal<HorseNotRiddenPmf> pmf;
    botw::GuestLocal<HorseNotRiddenActorRef> actor_ref;

    *out_ptr = nullptr;
    key->data = rodataStr<0x1010fee0u>("TargetActor");
    key->vtbl = kSafeStringVtbl;
    actor_ref->flag0 = 0u;
    actor_ref->word4 = 0u;
    actor_ref->flag8 = 0u;
    *default_ptr = botw::abi::call<void*>(kGetDefaultPtrParam);
    pmf->delta = 0;
    pmf->index = -1;
    pmf->fn = kGetPtrGenericBaseProcLink;

    bool found = false;
    ksys::act::ai::ActionBase* cur = child;
    do {
        if ((fieldAt<u8>(cur, 0x0bu) & 0x80u) != 0u) {
            const s32 count = cur->vcallGetNumChildren();
            for (s32 i = 0; i < count; ++i) {
                auto* sub = cur->vcallGetChild(i);
                botw::GuestLocal<HorseNotRiddenPmf> pmf_copy;
                pmf_copy->delta = pmf->delta;
                pmf_copy->index = pmf->index;
                pmf_copy->fn = pmf->fn;
                if (botw::abi::call<bool>(kGetDynamicParamBaseProcLink, sub, out_ptr.ptr(),
                                          key.ptr(), pmf_copy.ptr(), default_ptr.ptr())) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                botw::abi::call<void>(kLogMissingParam, child, key.ptr());
                *out_ptr = *default_ptr;
            }
            break;
        }
        if (botw::abi::call<bool>(kGetPtrGenericBaseProcLink, reinterpret_cast<u8*>(cur) + 0x04u,
                                  out_ptr.ptr(), key.ptr())) {
            found = true;
            break;
        }
        if ((fieldAt<u8>(cur, 0x0bu) & 0x10u) == 0u) {
            botw::abi::call<void>(kLogMissingParam, child, key.ptr());
            *out_ptr = *default_ptr;
            break;
        }
        cur = cur->vcallGetCurrentChild();
        if (cur == nullptr) {
            botw::abi::call<void>(kLogMissingParam, child, key.ptr());
            *out_ptr = *default_ptr;
            break;
        }
    } while (cur != nullptr);

    auto* link = static_cast<HorseNotRiddenBaseProcLink*>(rawPtr(*out_ptr));
    if (link == nullptr) {
        botw::abi::call<void>(kActorRefDtor, actor_ref.ptr(), 2u);
        return;
    }

    if (static_cast<s32>(link->id) == -1) {
        botw::abi::call<bool>(kActorRefAcquire, actor_ref.ptr(), nullptr);
        botw::abi::call<void>(kActorRefDtor, actor_ref.ptr(), 2u);
        return;
    }

    void* lock = botw::abi::call<void*>(kBaseProcMgrLock, rawPtr(link->mgr));
    void* proc = botw::abi::call<void*>(kBaseProcMgrGet, rawPtr(link->mgr),
                                        static_cast<s32>(link->id), static_cast<u32>(link->flag));
    bool acquired = false;
    if (proc != nullptr) {
        void* target = dynamicCast<BaseActorTypeNode>(proc, 0xE8u);
        acquired = botw::abi::call<bool>(kActorRefAcquire, actor_ref.ptr(), target);
    }
    if (lock != nullptr)
        botw::abi::call<void>(kLockRelease, lock);
    if (acquired)
        mSavedTargetId = botw::abi::call<s32>(kActorRefGetId, actor_ref.ptr());
    botw::abi::call<void>(kActorRefDtor, actor_ref.ptr(), 2u);
}

void HorseNotRidden::checkWaitToStagger_(void* horse_ai_state) {
    void* as_ctrl = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
    const auto* prev_as = botw::abi::call<HorseNotRiddenSafeString*>(kGetPrevASName, as_ctrl, 0, 0);
    const auto& wait_as = botw::global_at<HorseNotRiddenSafeString, 0x1054d5e8u>();
    if (!safeStringEqualsSS(*prev_as, wait_as))
        return;
    if (botw::abi::call<bool>(kIsASReadyForStagger, as_ctrl))
        return;

    botw::GuestLocal<be<f32>> out_frame;
    if (!botw::abi::call<bool>(kCheckStaggerFrame, this, out_frame.ptr()))
        return;

    botw::abi::call<void>(kSetASState, as_ctrl, 11, 0, static_cast<f32>(*out_frame));
    const auto& stagger_as = botw::global_at<HorseNotRiddenSafeString, 0x1054d6f0u>();
    botw::abi::call<void>(kSetHorseASName, static_cast<u8*>(horse_ai_state) + 0x08u, &stagger_as,
                          0u);
    botw::abi::call<void>(kCommitHorseAS, static_cast<u8*>(horse_ai_state) + 0x08u);
}

void HorseNotRidden::clearNavForEscape_(void* nav) {
    void* lock = static_cast<u8*>(nav) + 0x198u;
    botw::abi::call<void>(kLockAcquire, lock);
    auto& flags = fieldAt<be<u32>>(nav, 0x1d4u);
    static_assert(sizeof(flags) == sizeof(u32));
    static_assert(alignof(be<u32>) >= std::atomic_ref<u32>::required_alignment);
    const u32 set_bits_be = std::bit_cast<u32>(be<u32>(0x00010000u));
    const u32 clear_mask_be = std::bit_cast<u32>(be<u32>(0xffdfefffu));
    std::atomic_ref<u32> flags_word(*reinterpret_cast<u32*>(&flags));
    flags_word.fetch_or(set_bits_be, std::memory_order_acq_rel);
    flags_word.fetch_and(clear_mask_be, std::memory_order_acq_rel);
    fieldAt<u8>(nav, 0x248u) = 0u;
    const f32 nan_v = getGuestNaN();
    fieldAt<be<f32>>(nav, 0x15cu) = nan_v;
    fieldAt<be<f32>>(nav, 0x160u) = nan_v;
    fieldAt<be<f32>>(nav, 0x164u) = nan_v;
    const f32 nan_v2 = getGuestNaN();
    fieldAt<be<f32>>(nav, 0x168u) = nan_v2;
    fieldAt<be<f32>>(nav, 0x16cu) = nan_v2;
    fieldAt<be<f32>>(nav, 0x170u) = nan_v2;
    fieldAt<be<f32>>(nav, 0x1f0u) = 0.0f;
    fieldAt<be<f32>>(nav, 0x1f4u) = 0.0f;
    fieldAt<be<f32>>(nav, 0x1f8u) = 0.0f;
    fieldAt<be<f32>>(nav, 0x280u) = 0.0f;
    fieldAt<u8>(nav, 0x197u) = 0u;
    botw::abi::call<void>(kLockRelease, lock);
}

bool HorseNotRidden::tryHandlePendingTarget_(ksys::act::ai::ActionBase* child,
                                             const char* child_name, void* horse) {
    botw::GuestLocal<be<s32>> out_count;
    botw::GuestLocal<be<s32>> out_idx;
    *out_count = 0;
    *out_idx = -1;
    virtualCall<void>(rawPtr(mActor), 0xe8u, 95u, out_idx.ptr(), out_count.ptr());

    constexpr f32 kInf = std::numeric_limits<f32>::infinity();
    if (static_cast<s32>(*out_count) > 0) {
        if (void* nav = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u); nav != nullptr)
            clearNavForEscape_(nav);
        botw::abi::call<void>(kChangeChild, this, rodataStr<0x1010ff08u>("ダメージリアクション"),
                              nullptr);
        mPendingPlayerTimer = kInf;
        mPendingPosTimer = kInf;
        mFlags109 = static_cast<u8>(mFlags109 & ~0x02u);
        if (horse != nullptr)
            botw::abi::call<void>(kSetHorseFlag, horse, 0u);
        return true;
    }

    botw::GuestLocal<HorseNotRiddenSafeString> child_ss;
    child_ss->data = child_name;
    child_ss->vtbl = kSafeStringVtbl;
    if (safeStringEqualsInline(*child_ss, rodataStr<0x1010ff28u>("プレイヤの場所へ移動"))) {
        if (!isChildSlot4True(child) && !isChildSlot3True(child))
            return true;
    }

    if (!(static_cast<f32>(mPendingPlayerTimer) > 0.0f) &&
        botw::abi::call<bool>(kBaseProcLinkIsValid, mPendingPlayerLink)) {
        mPendingPlayerTimer = kInf;
        mPendingPosTimer = kInf;

        botw::GuestLocal<sead::Vector3f> pos;
        void* actor = rawPtr(mActor);
        pos->x = fieldAt<be<f32>>(actor, 0x204u);
        pos->y = fieldAt<be<f32>>(actor, 0x214u);
        pos->z = fieldAt<be<f32>>(actor, 0x224u);

        void* world_mgr = botw::global_at<gptr<void>, 0x1046fe50u>();
        void* cell_mgr = rawPtr(fieldAt<gptr<void>>(world_mgr, 0x24u));
        if (!botw::abi::call<bool>(kWorldCellCheckA, cell_mgr, pos.ptr()) &&
            !botw::abi::call<bool>(kWorldCellCheckB, cell_mgr, pos.ptr())) {
            void* game_data = botw::global_at<gptr<void>, 0x1046d5b0u>();
            botw::GuestLocal<HorseNotRiddenSafeString> key;
            key->data = rodataStr<0x1010ff58u>("Horse_UnreachableCause");
            key->vtbl = kSafeStringVtbl;
            botw::abi::call<void>(kSetGameDataS32, game_data, 1, key.ptr());
            if (horse != nullptr)
                botw::abi::call<void>(kSetHorseFlag, horse, 0u);
        } else {
            botw::GuestLocal<LocalStorage<0x688u>> pack;
            botw::abi::call<void>(kInlinePackCtor, pack.ptr(), 32u, 52u, kInlinePackCtorElem);
            fieldAt<be<u32>>(pack.ptr(), 0x678u) = 0u;

            botw::GuestLocal<HorseNotRiddenSafeString> target_key;
            target_key->data = rodataStr<0x1010fee0u>("TargetActor");
            target_key->vtbl = kSafeStringVtbl;
            botw::abi::call<void>(kInlinePackSetLink, pack.ptr(), mPendingPlayerLink,
                                  target_key.ptr(), -1);

            botw::GuestLocal<HorseNotRiddenSafeString> dist_key;
            dist_key->data = rodataStr<0x1010ff48u>("DistanceKept");
            dist_key->vtbl = kSafeStringVtbl;
            botw::abi::call<void>(kInlinePackSetF32, pack.ptr(), dist_key.ptr(), -1, 0.0f);

            botw::abi::call<void>(kChangeChild, this,
                                  rodataStr<0x1010ff28u>("プレイヤの場所へ移動"), pack.ptr());
            botw::abi::call<void>(kInlinePackDtor, pack.ptr(), 32u, 52u, kInlinePackDtorElem, 0u,
                                  0u);
            return true;
        }
    }

    return false;
}

bool HorseNotRidden::tryTransitionFromTarget_(ksys::act::ai::ActionBase* child,
                                              const void* child_name_ss, void* target,
                                              bool skip_flag_a, bool skip_flag_b,
                                              bool byte15_and_13_zero) {
    if (!isChildSlot4True(child) && !isChildSlot3True(child)) {
        botw::GuestLocal<HorseNotRiddenSafeString> escape_ss;
        botw::abi::call<void>(kSafeStringInit, escape_ss.ptr(), rodataStr<0x1010feb8u>("逃走"));
        const bool is_escape =
            botw::abi::call<bool>(kSafeStringStartsWith, child_name_ss, escape_ss.ptr());
        botw::abi::call<void>(kSafeStringDtor, escape_ss.ptr(), 2u);
        if (is_escape) {
            if (!skip_flag_a && botw::abi::call<bool>(kTryAttackA, this, target, 0u)) {
                botw::abi::call<void>(kSafeStringDtor, const_cast<void*>(child_name_ss), 2u);
                return true;
            }
            return false;
        }
    }

    if (!botw::abi::call<bool>(kIsChildActive, child)) {
        botw::GuestLocal<HorseNotRiddenSafeString> eat_held_ss;
        botw::abi::call<void>(kSafeStringInit, eat_held_ss.ptr(),
                              rodataStr<0x1010ff8cu>("食べる(手持ち)"));
        const bool eq_eat_held =
            botw::abi::call<bool>(kSafeStringEquals, child_name_ss, eat_held_ss.ptr());
        botw::abi::call<void>(kSafeStringDtor, eat_held_ss.ptr(), 2u);
        if (eq_eat_held)
            return false;
    }

    bool eq_go_eat = false;
    if (!botw::abi::call<bool>(kIsChildActive, child)) {
        botw::GuestLocal<HorseNotRiddenSafeString> go_eat_ss;
        botw::abi::call<void>(kSafeStringInit, go_eat_ss.ptr(),
                              rodataStr<0x1010fec0u>("食べに行く"));
        eq_go_eat = botw::abi::call<bool>(kSafeStringEquals, child_name_ss, go_eat_ss.ptr());
        botw::abi::call<void>(kSafeStringDtor, go_eat_ss.ptr(), 2u);
    }

    if (!skip_flag_a && botw::abi::call<bool>(kTryAttackA, this, target, 0u)) {
        botw::abi::call<void>(kSafeStringDtor, const_cast<void*>(child_name_ss), 2u);
        return true;
    }
    if (!skip_flag_b && botw::abi::call<bool>(kTryAttackB, this, target)) {
        botw::abi::call<void>(kSafeStringDtor, const_cast<void*>(child_name_ss), 2u);
        return true;
    }
    if (!eq_go_eat) {
        if (byte15_and_13_zero && botw::abi::call<bool>(kTryAttackC, this, target)) {
            botw::abi::call<void>(kSafeStringDtor, const_cast<void*>(child_name_ss), 2u);
            return true;
        }
        if (botw::abi::call<bool>(kTryAttackD, this, target)) {
            botw::abi::call<void>(kSafeStringDtor, const_cast<void*>(child_name_ss), 2u);
            return true;
        }
    }
    return false;
}

void HorseNotRidden::updateIdleOrEscapeEnd_(ksys::act::ai::ActionBase* child,
                                            const void* child_name_ss, void* horse,
                                            void* horse_ai_state) {
    if (botw::abi::call<bool>(kIsChildActive, child)) {
        botw::abi::call<void>(kCopyVec3, static_cast<u8*>(horse_ai_state) + 0xd0u,
                              &botw::global_at<const sead::Vector3f, 0x10549dd0u>());
        botw::GuestLocal<be<u32>> bit_idx;
        *bit_idx = 1u;
        botw::abi::call<void>(kClearBitFlag, &mFlags109, bit_idx.ptr());
        if (botw::abi::call<bool>(kCheckHorseState, static_cast<u8*>(horse_ai_state) + 0x100u)) {
            botw::abi::call<void>(kChangeChild, this, rodataStr<0x1010fef8u>("待機(静止)"),
                                  nullptr);
            return;
        }

        bool is_attack_or_damage = true;
        if (!botw::abi::call<bool>(kSafeStringStartsWithAttack, child_name_ss)) {
            botw::GuestLocal<HorseNotRiddenSafeString> damage_ss;
            botw::abi::call<void>(kSafeStringInit, damage_ss.ptr(),
                                  rodataStr<0x1010ff08u>("ダメージリアクション"));
            is_attack_or_damage =
                botw::abi::call<bool>(kSafeStringEquals, child_name_ss, damage_ss.ptr());
            botw::abi::call<void>(kSafeStringDtor, damage_ss.ptr(), 2u);
        }
        if (is_attack_or_damage) {
            botw::abi::call<void>(kCheckTargetActionB, this, &mEscapeTargetPos, 1u, 0u, 1u);
            return;
        }

        botw::GuestLocal<HorseNotRiddenSafeString> escape_small_ss;
        escape_small_ss->data = rodataStr<0x1010feecu>("逃走(小)");
        escape_small_ss->vtbl = kSafeStringVtbl;
        bool is_escape =
            botw::abi::call<bool>(kSafeStringEquals, child_name_ss, escape_small_ss.ptr());
        if (!is_escape) {
            botw::GuestLocal<HorseNotRiddenSafeString> escape_ss;
            escape_ss->data = rodataStr<0x1010feb8u>("逃走");
            escape_ss->vtbl = kSafeStringVtbl;
            is_escape = botw::abi::call<bool>(kSafeStringEquals, child_name_ss, escape_ss.ptr());
        }
        if (is_escape && horse != nullptr &&
            !botw::abi::call<bool>(kCanEnterPostEscapeWander, horse)) {
            botw::abi::call<void>(kChangeChild, this, rodataStr<0x1010ff70u>("うろつく(逃走直後)"),
                                  nullptr);
            return;
        }
        botw::abi::call<void>(kChangeChild, this, rodataStr<0x1010ffa4u>("うろつく"), nullptr);
        return;
    }

    if (!isChildSlot5True(child))
        return;

    if (!safeStringEqualsRaw(child_name_ss, rodataStr<0x1010fef8u>("待機(静止)")))
        return;
    if (botw::abi::call<bool>(kCheckHorseState, static_cast<u8*>(horse_ai_state) + 0x100u))
        return;
    const u8 b15 = fieldAt<u8>(horse_ai_state, 0x0fu);
    const u8 b13 = fieldAt<u8>(horse_ai_state, 0x0du);
    if (b15 != 0u || b13 != 0u)
        return;
    botw::abi::call<void>(kChangeChild, this, rodataStr<0x1010ffa4u>("うろつく"), nullptr);
}

void HorseNotRidden::calc_() {
    if ((mFlags109 & 0x10u) != 0u)
        return;

    botw::abi::call<void>(kResetSub64, mSub64);
    botw::abi::call<void>(kResetTimer, &mPendingPlayerTimer, -1.0f);
    botw::abi::call<void>(kResetTimer, &mPendingPosTimer, -1.0f);
    botw::abi::call<void>(kResetTimer, &mTimerB4, 1.0f);
    botw::abi::call<void>(kResetTimer, &mTimerB0, 1.0f);
    mFlags109 = static_cast<u8>(mFlags109 & ~0x0cu);

    auto* child = vcallGetCurrentChild();
    const char* child_name = botw::abi::call<const char*>(kGetChildName, child);
    botw::GuestLocal<HorseNotRiddenSafeString> child_ss;
    child_ss->data = child_name;
    child_ss->vtbl = kSafeStringVtbl;

    void* horse = dynamicCast<HorseActorTypeNode>(rawPtr(mActor), 0xE8u);
    void* horse_ai_state = virtualCall<void*>(rawPtr(mActor), 0xe8u, 130u);
    if (horse_ai_state == nullptr) {
        botw::abi::call<void>(kSetFailed, this);
        return;
    }

    if (safeStringEqualsInline(*child_ss, rodataStr<0x1010fec0u>("食べに行く")) &&
        isChildSlot3True(child)) {
        updateTargetActorId_(child);
    }

    checkWaitToStagger_(horse_ai_state);

    void* actor = rawPtr(mActor);
    bool go_idle = fieldAt<be<u32>>(actor, 0xfcu) != 0u;
    if (!go_idle) {
        void* sub = rawPtr(fieldAt<gptr<void>>(actor, 0x4fcu));
        if (sub != nullptr && (static_cast<u32>(fieldAt<be<u32>>(sub, 0x0u)) & 0x20000u) != 0u)
            go_idle = true;
    }
    if (go_idle) {
        botw::GuestLocal<HorseNotRiddenSafeString> idle_ss;
        idle_ss->data = rodataStr<0x1010fef8u>("待機(静止)");
        idle_ss->vtbl = kSafeStringVtbl;
        if (botw::abi::call<u32>(kIsCurrentChild, this, idle_ss.ptr()) != 1u)
            botw::abi::call<void>(kChangeChild, this, rodataStr<0x1010fef8u>("待機(静止)"),
                                  nullptr);
        return;
    }
    if (horse != nullptr && (static_cast<u16>(fieldAt<be<u16>>(horse, 0x7b4u)) & 0x8u) != 0u) {
        botw::GuestLocal<HorseNotRiddenSafeString> idle_ss;
        idle_ss->data = rodataStr<0x1010fef8u>("待機(静止)");
        idle_ss->vtbl = kSafeStringVtbl;
        if (botw::abi::call<u32>(kIsCurrentChild, this, idle_ss.ptr()) != 1u)
            botw::abi::call<void>(kChangeChild, this, rodataStr<0x1010fef8u>("待機(静止)"),
                                  nullptr);
        return;
    }

    if (safeStringEqualsInline(*child_ss, rodataStr<0x1010ff08u>("ダメージリアクション"))) {
        if (!isChildSlot4True(child) && !isChildSlot3True(child))
            return;
    }

    if (tryHandlePendingTarget_(child, child_name, horse))
        return;

    bool skip_escape_fail = false;
    if (safeStringEqualsInline(*child_ss, rodataStr<0x1010ff28u>("プレイヤの場所へ移動"))) {
        if (!isChildSlot4True(child)) {
            void* game_data = botw::global_at<gptr<void>, 0x1046d5b0u>();
            botw::GuestLocal<HorseNotRiddenSafeString> key;
            key->data = rodataStr<0x1010ff58u>("Horse_UnreachableCause");
            key->vtbl = kSafeStringVtbl;
            botw::abi::call<void>(kSetGameDataS32, game_data, 2, key.ptr());
        }
        if (horse != nullptr)
            botw::abi::call<void>(kSetHorseFlag, horse, 0u);
        skip_escape_fail = !isChildSlot3True(child);
    } else {
        skip_escape_fail = !isChildSlot3True(child);
    }

    if (!skip_escape_fail && startsWithRaw(child_name, rodataStr<0x1010feb8u>("逃走")) &&
        !safeStringEqualsInline(*child_ss, rodataStr<0x1010fed0u>("逃走失敗後"))) {
        botw::abi::call<void>(kChangeChild, this, rodataStr<0x1010fed0u>("逃走失敗後"), nullptr);
        return;
    }

    constexpr f32 kInf = std::numeric_limits<f32>::infinity();
    const f32 px = static_cast<f32>(mPendingPos.x);
    const f32 py = static_cast<f32>(mPendingPos.y);
    const f32 pz = static_cast<f32>(mPendingPos.z);
    if (!(static_cast<f32>(mPendingPosTimer) > 0.0f) && px == px && py == py && pz == pz) {
        mPendingPosTimer = kInf;
        bool should_check_pos = false;
        if (isChildSlot4True(child) || isChildSlot3True(child) || isChildSlot5True(child)) {
            if (!isAttackChildName(child_name) &&
                !startsWithRaw(child_name, rodataStr<0x1010feb8u>("逃走")) &&
                !safeStringEqualsInline(*child_ss, rodataStr<0x1010ff70u>("うろつく(逃走直後)"))) {
                should_check_pos = true;
            }
        }
        if (should_check_pos) {
            if (botw::abi::call<bool>(kCheckTargetActionA, this, &mPendingPos, 0u)) {
                const f32 nan_v = getGuestNaN();
                mPendingPos.x = nan_v;
                mPendingPos.y = nan_v;
                mPendingPos.z = nan_v;
                return;
            }
            if (botw::abi::call<bool>(kCheckTargetActionB, this, &mPendingPos, 0u, 0u, 0u)) {
                const f32 nan_v = getGuestNaN();
                mPendingPos.x = nan_v;
                mPendingPos.y = nan_v;
                mPendingPos.z = nan_v;
                return;
            }
            const f32 nan_v = getGuestNaN();
            mPendingPos.x = nan_v;
            mPendingPos.y = nan_v;
            mPendingPos.z = nan_v;
        }
    }

    void* target = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x38cu));
    if (target != nullptr) {
        const bool skip_flag = (mFlags109 & 0x02u) != 0u;
        const u8 b15 = fieldAt<u8>(horse_ai_state, 0x0fu);
        const u8 b13 = fieldAt<u8>(horse_ai_state, 0x0du);
        const bool b15_and_13_zero = (b15 == 0u && b13 == 0u);
        const bool skip_for_attack =
            !isChildSlot4True(child) && !isChildSlot3True(child) && isAttackChildName(child_name);
        if (!skip_for_attack) {
            void* as_ctrl = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
            const auto* prev_as =
                botw::abi::call<HorseNotRiddenSafeString*>(kGetPrevASName, as_ctrl, 0, 0);
            const auto& appear_epona_as = botw::global_at<HorseNotRiddenSafeString, 0x1054d6f8u>();
            if (!safeStringEqualsSS(*prev_as, appear_epona_as)) {
                if (tryTransitionFromTarget_(child, child_ss.ptr(), target, skip_flag, skip_flag,
                                             b15_and_13_zero)) {
                    return;
                }
            }
        }
    }

    updateIdleOrEscapeEnd_(child, child_ss.ptr(), horse, horse_ai_state);
}

void HorseNotRidden::loadParams_() {
    getStaticParam(&mEscapeCountThreshold_s, "EscapeCountThreshold");
    getStaticParam(&mNearHorseAssociationDistance_s, "NearHorseAssociationDistance");
    getStaticParam(&mEscapeDelayFramesMin_s, "EscapeDelayFramesMin");
    getStaticParam(&mEscapeDelayFramesMax_s, "EscapeDelayFramesMax");
    getStaticParam(&mCallDelayFrames_s, "CallDelayFrames");
    getStaticParam(&mAttackFrontDistance_s, "AttackFrontDistance");
    getStaticParam(&mAttackFrontAngleCos_s, "AttackFrontAngleCos");
    getStaticParam(&mAttackBackDistance_s, "AttackBackDistance");
    getStaticParam(&mAttackBackAngleCos_s, "AttackBackAngleCos");
    getStaticParam(&mAttackDefinitelyDistance_s, "AttackDefinitelyDistance");
    getStaticParam(&mAttackIntervalFrames_s, "AttackIntervalFrames");
    getStaticParam(&mMoveAttackCLOSDistanceByRadius_s, "MoveAttackCLOSDistanceByRadius");
    getStaticParam(&mCarriedItemCosThresholdForEat_s, "CarriedItemCosThresholdForEat");
    getStaticParam(&mStaggerVelocityThreshold_s, "StaggerVelocityThreshold");
    getStaticParam(&mCarriedItemPosRTYOffset_s, "CarriedItemPosRTYOffset");
    getStaticParam(&mCarriedItemPosRTYWidth_s, "CarriedItemPosRTYWidth");
    getDynamicParam(&mChildSelectAtFirst_d, "ChildSelectAtFirst");
}

BOTW_EXPORT(0x026bcd7c, &HorseNotRidden::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026b7c28, &HorseNotRidden::init_);
BOTW_EXPORT(0x026b7ce4, &HorseNotRidden::enter_);
BOTW_EXPORT(0x026ba2bc, &HorseNotRidden::calc_);
BOTW_EXPORT(0x026bba88, &HorseNotRidden::leave_);
BOTW_EXPORT(0x026bbde0, &HorseNotRidden::loadParams_);

} // namespace uking::ai
