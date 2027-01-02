// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossShadowCloneThrow.h"

#include <bit>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

#if BOTW_GUEST_LAYOUT
using PriestBossMetaAiUnitRtti =
    sead::RuntimeTypeInfo::TypeNode<0x10486fbcu, 0x1048712cu, 0x10143004u>;

constexpr u32 kFnGetTargetPos = 0x0294e940u;
constexpr u32 kFnTickTimer = 0x037924b4u;
constexpr u32 kFnAcquireLink = 0x0378dce8u;
constexpr u32 kFnMemoryBarrier = 0x04005140u;
constexpr u32 kFnUnitQueryActor = 0x02b480a8u;
constexpr u32 kFnUnitQuerySlot = 0x02b481a0u;
constexpr u32 kFnGetMsgTarget = 0x030e0414u;
constexpr u32 kFnSleepWrappedActor = 0x030e0bd0u;
constexpr u32 kFnSendActorMsg = 0x02b38984u;
constexpr u32 kFnDestroyMsgHandle = 0x031f9d70u;
constexpr u32 kFnConstructArray = 0x0420cbd8u;
constexpr u32 kFnDestroyArray = 0x0420cd64u;
constexpr u32 kFnParamPackAddVec3 = 0x030ec7dcu;
constexpr u32 kFnGetAnimName = 0x0370e458u;
constexpr u32 kFnParamArrayCtor = 0x0283e818u;
constexpr u32 kFnParamArrayDtor = 0x0283e8b4u;
constexpr u32 kFnSetTargetPosDyn = 0x0283e970u;
constexpr u32 kFnSetTargetPosSetter = 0x0283e7b0u;

void initSafeString(void* base, u32 offset) {
    fieldAt<gptr<const void>>(base, offset) = gptr<const void>::from_raw(0x10263a00u);
    fieldAt<gptr<const void>>(base, offset + 4u) = gptr<const void>::from_raw(0x10263910u);
}

void initSubobject28(void* base, u32 offset, u32 actor_raw) {
    fieldAt<be<u32>>(base, offset) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(base, offset + 4u) = 0x080000d5u;
    fieldAt<u8>(base, offset + 8u) = 0u;
    fieldAt<be<u32>>(base, offset + 0x0cu) = 0x1014302cu;
    fieldAt<be<u32>>(base, offset + 0x10u) = 0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(base) + offset + 0x14u);
    fieldAt<u8>(base, offset + 0x20u) = 0u;
    fieldAt<be<u32>>(base, offset + 0x24u) = 0u;
}

void acquireGuestSpinLock(void* lock_addr) {
    auto* atomic_word = reinterpret_cast<u32*>(lock_addr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = 0u;
    while (!__atomic_compare_exchange_n(atomic_word, &expected, kBeOne, false, __ATOMIC_ACQUIRE,
                                        __ATOMIC_RELAXED)) {
        expected = 0u;
    }
}

void releaseGuestSpinLock(void* lock_addr) {
    auto* atomic_word = reinterpret_cast<u32*>(lock_addr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = kBeOne;
    while (!__atomic_compare_exchange_n(atomic_word, &expected, 0u, false, __ATOMIC_RELEASE,
                                        __ATOMIC_RELAXED)) {
        expected = kBeOne;
    }
}

void sendActorMessageToUnit(PriestBossShadowCloneThrow* self, void* unit, void* actor,
                            u32 slot_offset, u32 msg_id) {
    auto* const slot = reinterpret_cast<u8*>(self) + slot_offset;
    auto* const lock_addr = slot + 0x24u;
    acquireGuestSpinLock(lock_addr);
    fieldAt<be<u32>>(slot, 0x10u) = msg_id;
    fieldAt<u8>(slot, 0x20u) = 0u;
    botw::abi::call<void>(kFnAcquireLink, slot + 0x14u, actor, 0u);
    botw::abi::call<void>(kFnMemoryBarrier);
    releaseGuestSpinLock(lock_addr);

    botw::GuestLocal<LocalStorage<0xcu>> msg_handle;
    fieldAt<u8>(msg_handle.ptr(), 0x0u) = 0u;
    fieldAt<be<u32>>(msg_handle.ptr(), 0x4u) = 0u;
    fieldAt<u8>(msg_handle.ptr(), 0x8u) = 0u;
    if (botw::abi::call<u32>(kFnUnitQueryActor, unit, msg_handle.ptr()) != 0u) {
        void* const receiver = botw::abi::call<void*>(kFnGetMsgTarget, msg_handle.ptr());
        botw::abi::call<void>(kFnSendActorMsg, slot, receiver, 1u);
    }
    botw::abi::call<void>(kFnDestroyMsgHandle, msg_handle.ptr(), 2u);
}

void changeChildWithTargetPos(PriestBossShadowCloneThrow* self, const char* child_name,
                              bool check_notify_flag) {
    botw::GuestLocal<LocalStorage<0x684u>> param_buf;
    botw::abi::call<void>(kFnConstructArray, param_buf.ptr(), 0x20u, 0x34u, kFnParamArrayCtor);
    fieldAt<be<u32>>(param_buf.ptr(), 0x680u) = 0u;

    void* const target_pos = botw::abi::call<void*>(kFnGetTargetPos, rawPtr(self->mActor));
    botw::GuestLocal<sead::SafeString> key(rodataStr<0x1014309cu>("TargetPos"));
    botw::abi::call<void>(kFnParamPackAddVec3, param_buf.ptr(), target_pos, key.ptr(), -1);
    aiChangeChildRaw(self, child_name,
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(param_buf.ptr()));
    if (check_notify_flag && fieldAt<u8>(self, 0x2cau) == 0u) {
        virtualCall<void>(self, 0x0cu, 33u);
    }
    botw::abi::call<void>(kFnDestroyArray, param_buf.ptr(), 0x20u, 0x34u, kFnParamArrayDtor, 0u,
                          0u);
}
#endif

} // namespace

PriestBossShadowCloneThrow* PriestBossShadowCloneThrow::construct(PriestBossShadowCloneThrow* self,
                                                                  const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<PriestBossShadowCloneThrow*>(kOperatorNew, 0x2ccu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1014318cu);

    for (u32 off = 0x20u; off <= 0x2cu; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    initSafeString(self, 0x30u);
    initSafeString(self, 0x38u);
    fieldAt<be<u32>>(self, 0x40u) = 0u;

    const u32 val_3074 = static_cast<u32>(botw::global_at<be<u32>, 0x10143074u>());
    fieldAt<be<u32>>(self, 0x44u) = val_3074;
    fieldAt<be<u32>>(self, 0x48u) = val_3074;
    fieldAt<be<u32>>(self, 0x4cu) = val_3074;
    fieldAt<be<u32>>(self, 0x50u) = 0u;
    fieldAt<be<u32>>(self, 0x54u) = 0u;

    botw::abi::call<void>(0x0420cbd8u, reinterpret_cast<u8*>(self) + 0x78u, 8u, 0x40u, 0x0283eb04u);

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    initSubobject28(self, 0x278u, actor_raw);
    initSubobject28(self, 0x2a0u, actor_raw);

    fieldAt<u8>(self, 0x2c8u) = 0u;
    fieldAt<u8>(self, 0x2c9u) = 0u;
    fieldAt<u8>(self, 0x2cau) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void PriestBossShadowCloneThrow::calc_() {
#if BOTW_GUEST_LAYOUT
    const char* const kWaitReady = rodataStr<0x101430b4u>(
        "\xe6\xba\x96\xe5\x82\x99\xe5\xae\x8c\xe4\xba\x86\xe5\xbe\x85\xe3\x81\xa1");
    const char* const kAttack = rodataStr<0x10143094u>("\xe6\x94\xbb\xe6\x92\x83");
    const char* const kAfterAttack = rodataStr<0x101430a8u>("\xe6\x94\xbb\xe6\x92\x83\xe5\xbe\x8c");

    auto* const child = callVirtual<ksys::act::ai::ActionBase*>(0xd4u);
    void* const target_pos = botw::abi::call<void*>(kFnGetTargetPos, rawPtr(mActor));
    botw::GuestLocal<sead::SafeString> target_key(rodataStr<0x1014309cu>("TargetPos"));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = kFnSetTargetPosSetter;
    child->setDynamicParamImpl<kFnSetTargetPosDyn>(target_pos, target_key.ptr(), setter.ptr());

    if (aiIsCurrentChildRaw(this, kWaitReady)) {
        if (virtualCall<u32>(this, 0x0cu, 36u) != 0u) {
            virtualCall<void>(this, 0x0cu, 33u);
            fieldAt<u8>(this, 0x2cau) = 1u;
        }
        botw::abi::call<void>(kFnTickTimer, reinterpret_cast<u8*>(this) + 0x44u);
        const f32 timer = static_cast<f32>(fieldAt<be<f32>>(this, 0x44u));
        const f32 eps = static_cast<f32>(botw::global_at<be<f32>, 0x10143090u>());
        if (!(timer > eps)) {
            void* const unit = dynamicCast<PriestBossMetaAiUnitRtti>(
                rawPtr(fieldAt<gptr<void>>(rawPtr(mPriestBossMetaAIUnit_a), 0x0u)), 0x0u);
            if (unit != nullptr) {
                sendActorMessageToUnit(this, unit, rawPtr(mActor), 0x278u, 1u);
            }
            changeChildWithTargetPos(this, kAttack, true);
        }
    } else if (aiIsCurrentChildRaw(this, kAttack)) {
        if (virtualCall<u32>(this, 0x0cu, 36u) != 0u) {
            virtualCall<void>(this, 0x0cu, 34u);
        }
        if (virtualCall<u32>(this, 0x0cu, 35u) != 0u) {
            aiSetFinished(this);
        }
        auto* const cur = callVirtual<ksys::act::ai::ActionBase*>(0xd4u);
        if (aiIsChildFinished(cur) || aiIsChildFailed(cur)) {
            changeChildWithTargetPos(this, kAfterAttack, false);
        }
    } else if (aiIsCurrentChildRaw(this, kAfterAttack)) {
        if (virtualCall<u32>(this, 0x0cu, 36u) != 0u) {
            virtualCall<void>(this, 0x0cu, 34u);
        }
        if (virtualCall<u32>(this, 0x0cu, 35u) != 0u) {
            void* const as_ctrl = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
            const auto* const anim_name =
                botw::abi::call<const sead::SafeString*>(kFnGetAnimName, as_ctrl, 0u, 0u);
            botw::GuestLocal<sead::SafeString> end_name(rodataStr<0x101430c8u>("CallCloneEnd"));
            if (!anim_name->isEqual(*end_name)) {
                aiSetFinished(this);
            }
        }
    }

    virtualCall<void>(this, 0x0cu, 38u);
    if (fieldAt<u8>(this, 0x2c8u) != 0u) {
        fieldAt<u8>(this, 0x2c8u) = 0u;
    }
#endif
}

void PriestBossShadowCloneThrow::leave_() {
#if BOTW_GUEST_LAYOUT
    void* const unit = dynamicCast<PriestBossMetaAiUnitRtti>(
        rawPtr(fieldAt<gptr<void>>(rawPtr(mPriestBossMetaAIUnit_a), 0x0u)), 0x0u);
    if (unit == nullptr) {
        return;
    }

    for (u32 idx = 0u; idx < 8u; ++idx) {
        botw::GuestLocal<LocalStorage<0xcu>> msg_handle;
        fieldAt<u8>(msg_handle.ptr(), 0x0u) = 0u;
        fieldAt<be<u32>>(msg_handle.ptr(), 0x4u) = 0u;
        fieldAt<u8>(msg_handle.ptr(), 0x8u) = 0u;
        if (botw::abi::call<u32>(kFnUnitQuerySlot, unit, idx + 25u, msg_handle.ptr()) != 0u) {
            botw::abi::call<void>(kFnSleepWrappedActor, msg_handle.ptr(), 0u);
        }
        botw::abi::call<void>(kFnDestroyMsgHandle, msg_handle.ptr(), 2u);
    }

    sendActorMessageToUnit(this, unit, rawPtr(mActor), 0x2a0u, 5u);
#endif
}

void PriestBossShadowCloneThrow::loadParams_() {
    getStaticParam(&mShadowCloneOffsetY_s, "ShadowCloneOffsetY");
    getStaticParam(&mShadowCloneRadius_s, "ShadowCloneRadius");
    getStaticParam(&mShadowCloneAngleOffset_s, "ShadowCloneAngleOffset");
    getStaticParam(&mPrepareTimer_s, "PrepareTimer");
    getStaticParam(&mShadowCloneLefeBoneName_s, "ShadowCloneLefeBoneName");
    getStaticParam(&mShadowCloneRightBoneName_s, "ShadowCloneRightBoneName");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

bool PriestBossShadowCloneThrow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d530u, 0x1048d534u, 0x10142fccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10142fbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10142facu>>(type);
}

BOTW_EXPORT(0x0283ce7c, &PriestBossShadowCloneThrow::construct);
BOTW_EXPORT(0x0283d240, &PriestBossShadowCloneThrow::calc_);
BOTW_EXPORT(0x0283d894, &PriestBossShadowCloneThrow::leave_);
BOTW_EXPORT(0x0283da20, &PriestBossShadowCloneThrow::loadParams_);

BOTW_EXPORT(0x0283eabc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0283ece0, &PriestBossShadowCloneThrow::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
