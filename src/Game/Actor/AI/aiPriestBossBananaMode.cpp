// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossBananaMode.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kOwnerGetterAddr = 0x027fe888u;
constexpr u32 kActorLinkValidAddr = 0x0378da88u;
constexpr u32 kActorLinkAcquireAddr = 0x0378d87cu;
constexpr u32 kActorLinkResolveAddr = 0x0378d8dcu;
constexpr u32 kActorRefConstructAddr = 0x031f9dc0u;
constexpr u32 kActorRefDestroyAddr = 0x031f9d70u;
constexpr u32 kActorRefReleaseLockAddr = 0x030bb69cu;
constexpr u32 kActorRefGetMatrixAddr = 0x030e3a9cu;
constexpr u32 kActorRefIsValidAddr = 0x030e46b0u;
constexpr u32 kActorRefGetIdAddr = 0x030e0414u;
constexpr u32 kOwnerGetSenderLinkAddr = 0x02b480a8u;
constexpr u32 kMsgHandlerSubmitAddr = 0x02b38984u;
constexpr u32 kMemoryBarrierAddr = 0x04005140u;
constexpr u32 kConstructArrayAddr = 0x0420cbd8u;
constexpr u32 kDestroyArrayAddr = 0x0420cd64u;
constexpr u32 kInlineParamCtorAddr = 0x0280e250u;
constexpr u32 kInlineParamDtorAddr = 0x0280e2ecu;
constexpr u32 kInlineParamAddVec3Addr = 0x030ec7dcu;
constexpr u32 kInlineParamAddActorAddr = 0x030ec8d0u;
constexpr u32 kTimerTickAddr = 0x037924b4u;
constexpr u32 kAsEventQueryAddr = 0x0370f324u;
constexpr u32 kGetHeldActorAddr = 0x0378af4cu;
constexpr u32 kReleaseHeldActorAddr = 0x0280d4c4u;
constexpr u32 kApplyHealAddr = 0x0280d584u;
constexpr u32 kSetTargetPosPmfAddr = 0x0280e1e8u;
constexpr u32 kSetTargetActorPmfAddr = 0x030ec3d8u;

constexpr u32 kRttiGuardAddr = 0x10485cd8u;
constexpr u32 kRttiPtrAddr = 0x10485cdcu;
constexpr u32 kRttiParentAddr = 0x1013bbc8u;
constexpr u32 kEventTagAddr = 0x1013bb90u;

constexpr u32 kBananaModeEnterNameAddr = 0x1013bc20u;
constexpr u32 kBananaModeCalcNameAddr = 0x1013bc58u;
constexpr u32 kReleaseNameAddr = 0x1013bc50u;
constexpr u32 kTargetActorEnterKeyAddr = 0x1013bc30u;
constexpr u32 kTargetPosEnterKeyAddr = 0x1013bc3cu;
constexpr u32 kTargetActorCalcKeyAddr = 0x1013bc68u;
constexpr u32 kTargetPosCalcKeyAddr = 0x1013bc74u;

constexpr u32 kZeroFloatAddr = 0x1013bc18u;
constexpr u32 kEpsilonFloatAddr = 0x1013bc48u;
constexpr u32 kHeightDiffLimitAddr = 0x1013bc4cu;

constexpr u32 kAsEventFinishEat = 67u;
constexpr u32 kAsEventStartEat = 69u;

constexpr u16 kFlagEatStarted = 0x0001u;
constexpr u16 kFlagReleased = 0x0002u;
constexpr u16 kFlagAckReceived = 0x0004u;
constexpr u16 kFlagNotifiedDone = 0x0008u;

constexpr u32 kOwnerFlagRelease = 0x00000100u;
constexpr u32 kOwnerFlagEatDone = 0x00000080u;

void acquireBananaSpinLock(void* lock_addr) {
    auto* atomic_word = reinterpret_cast<u32*>(lock_addr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = 0u;
    while (!__atomic_compare_exchange_n(atomic_word, &expected, kBeOne, false, __ATOMIC_ACQUIRE,
                                        __ATOMIC_RELAXED)) {
        expected = 0u;
    }
}

void releaseBananaSpinLock(void* lock_addr) {
    auto* atomic_word = reinterpret_cast<u32*>(lock_addr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = kBeOne;
    while (!__atomic_compare_exchange_n(atomic_word, &expected, 0u, false, __ATOMIC_RELEASE,
                                        __ATOMIC_RELAXED)) {
        expected = kBeOne;
    }
}

void updateMsgHandlerState(PriestBossBananaMode* self, u32 state, u8 active) {
    void* const lock_addr = detail::fieldPtr<u8>(self, 0x3c);
    acquireBananaSpinLock(lock_addr);
    detail::writeField<u32>(self, 0x38, state);
    detail::writeField<u8>(self, 0x34, active);
    botw::abi::call<void>(kMemoryBarrierAddr);
    releaseBananaSpinLock(lock_addr);
    botw::abi::call<void>(kMsgHandlerSubmitAddr, detail::fieldPtr<u8>(self, 0x24),
                          detail::fieldPtr<u8>(self, 0x40), 1u);
}

void* resolveOwnerActorLink(void* owner, void* out_link, bool require_valid_idx) {
    if (require_valid_idx && detail::readField<s32>(owner, 0x1c) == -1) {
        botw::abi::call<void>(kActorRefConstructAddr, out_link, 0u);
        return nullptr;
    }
    void* const proc_ref =
        botw::abi::call<void*>(kActorLinkAcquireAddr, detail::readField<u32>(owner, 0x18));
    void* found = botw::abi::call<void*>(kActorLinkResolveAddr, detail::readField<u32>(owner, 0x18),
                                         detail::readField<u32>(owner, 0x1c),
                                         detail::readField<u8>(owner, 0x20));
    void* result = nullptr;
    if (found != nullptr) {
        if (detail::readGlobal<u32>(kRttiGuardAddr) == 0u) {
            detail::writeGlobal<u32>(kRttiGuardAddr, 1u);
            detail::writeGlobal<u32>(kRttiPtrAddr, kRttiParentAddr);
        }
        if (detail::vcallSlot<u32>(found, 0xe8, 0u, detail::globalPtr(kRttiPtrAddr)) == 0u)
            found = nullptr;
        result = botw::abi::call<void*>(kActorRefConstructAddr, out_link, found);
    }
    if (proc_ref != nullptr)
        botw::abi::call<void>(kActorRefReleaseLockAddr, proc_ref);
    return result;
}

bool isCurrentChildByAddr(const ksys::act::ai::Ai* self, u32 name_addr) {
    botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(name_addr));
    return botw::abi::call<u32>(kAiIsCurrentChild, self, name.ptr()) != 0u;
}
#endif

} // namespace

PriestBossBananaMode* PriestBossBananaMode::construct(PriestBossBananaMode* self,
                                                      const InitArg* arg) {
    if (!self) {
        self = static_cast<PriestBossBananaMode*>(detail::allocObject(0x78u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027fe7bcu, self, arg);
    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    detail::writeGuestPtr(self, 0xc, 0x1013bcbcu);

    detail::writeField<u32>(self, 0x24, actor_addr + 0x3d4u);
    detail::writeField<u32>(self, 0x28, 0x080000d8u);
    detail::writeField<u8>(self, 0x2c, 0u);
    detail::writeGuestPtr(self, 0x30, 0x1013bbd8u);
    detail::writeGuestPtr(self, 0x30, 0x1013bbf0u);
    detail::writeField<u8>(self, 0x34, 1u);
    detail::writeField<u32>(self, 0x38, 0u);
    detail::writeField<u32>(self, 0x3c, 0u);

    detail::writeField<s32>(self, 0x40, -1);
    detail::writeField<s32>(self, 0x44, -1);
    detail::writeField<u32>(self, 0x48, 0u);
    detail::writeField<u32>(self, 0x4c, 0u);

    self->mHealAmount_s = nullptr;
    self->mTimeUpFrames_s = nullptr;
    self->mReturnFromBananaMode_a = nullptr;

    const f32 c_c18 = botw::global_at<be<f32>, 0x1013bc18u>();
    const f32 c_c1c = botw::global_at<be<f32>, 0x1013bc1cu>();
    self->mTimer5c = c_c18;
    self->mTimer60 = c_c18;
    self->mTimer64 = c_c1c;
    self->mFlags74 = 0u;
    return self;
}

void PriestBossBananaMode::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
#if BOTW_GUEST_LAYOUT
    void* const owner = botw::abi::call<void*>(kOwnerGetterAddr, this);
    if (botw::abi::call<u32>(kActorLinkValidAddr, detail::addOffset(owner, 0x18)) != 0u) {
        botw::GuestLocal<std::array<u8, 0x0cu>> actor_link{};
        detail::writeField<u8>(actor_link.ptr(), 0x0, 0u);
        detail::writeField<u32>(actor_link.ptr(), 0x4, 0u);
        detail::writeField<u8>(actor_link.ptr(), 0x8, 0u);

        void* const link_owner = botw::abi::call<void*>(kOwnerGetterAddr, this);
        if (detail::readField<s32>(link_owner, 0x1c) == -1) {
            botw::abi::call<void>(kActorRefConstructAddr, actor_link.ptr(), 0u);
        } else {
            resolveOwnerActorLink(link_owner, actor_link.ptr(), false);
        }
        const void* const mtx =
            botw::abi::call<const void*>(kActorRefGetMatrixAddr, actor_link.ptr());
        detail::writeField<u32>(&mTargetPos68, 0x0, detail::readField<u32>(mtx, 0x0c));
        detail::writeField<u32>(&mTargetPos68, 0x4, detail::readField<u32>(mtx, 0x1c));
        detail::writeField<u32>(&mTargetPos68, 0x8, detail::readField<u32>(mtx, 0x2c));
        botw::abi::call<void>(kActorRefDestroyAddr, actor_link.ptr(), 2u);
    }

    botw::GuestLocal<std::array<u8, 0x684u>> param_pack{};
    botw::abi::call<void>(kConstructArrayAddr, param_pack.ptr(), 32u, 52u, kInlineParamCtorAddr);
    detail::writeField<u32>(param_pack.ptr(), 0x680, 0u);

    botw::GuestLocal<sead::SafeString> pos_key(
        sead::SafeString::fromGuestAddr(kTargetPosEnterKeyAddr));
    botw::abi::call<void>(kInlineParamAddVec3Addr, param_pack.ptr(), &mTargetPos68, pos_key.ptr(),
                          -1);

    void* const actor_owner = botw::abi::call<void*>(kOwnerGetterAddr, this);
    botw::GuestLocal<sead::SafeString> actor_key(
        sead::SafeString::fromGuestAddr(kTargetActorEnterKeyAddr));
    botw::abi::call<void>(kInlineParamAddActorAddr, param_pack.ptr(),
                          detail::addOffset(actor_owner, 0x18), actor_key.ptr(), -1);

    botw::abi::call<void>(kAiChangeChildByName, this, detail::globalPtr(kBananaModeEnterNameAddr),
                          param_pack.ptr());
    detail::writeField<u8>(this, 0x0b, static_cast<u8>(detail::readField<u8>(this, 0x0b) | 4u));

    botw::GuestLocal<std::array<u8, 0x0cu>> sender_link{};
    detail::writeField<u8>(sender_link.ptr(), 0x0, 0u);
    detail::writeField<u32>(sender_link.ptr(), 0x4, 0u);
    detail::writeField<u8>(sender_link.ptr(), 0x8, 0u);
    if (botw::abi::call<void*>(kOwnerGetterAddr, this) != nullptr) {
        void* const sender_owner = botw::abi::call<void*>(kOwnerGetterAddr, this);
        if (botw::abi::call<u32>(kOwnerGetSenderLinkAddr, sender_owner, sender_link.ptr()) != 0u) {
            const void* const sender_id =
                botw::abi::call<const void*>(kActorRefGetIdAddr, sender_link.ptr());
            detail::copyWords(mSenderId40, sender_id, 4u);
        }
    }

    updateMsgHandlerState(this, 2u, 1u);

    mFlags74 = 0u;
    const f32 time_up = static_cast<f32>(*mTimeUpFrames_s);
    if (time_up > botw::global_at<be<f32>, kZeroFloatAddr>()) {
        mTimer60 = time_up;
        mTimer5c = time_up;
    }

    botw::abi::call<void>(kActorRefDestroyAddr, sender_link.ptr(), 2u);
    botw::abi::call<void>(kDestroyArrayAddr, param_pack.ptr(), 32u, 52u, kInlineParamDtorAddr, 0u);
#endif
}

void PriestBossBananaMode::calc_() {
#if BOTW_GUEST_LAYOUT
    ActionBase* const child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (isCurrentChildByAddr(this, kBananaModeCalcNameAddr) &&
            (static_cast<u16>(mFlags74) & kFlagReleased) == 0u) {
            botw::abi::call<void>(kAiChangeChildByName, this, detail::globalPtr(kReleaseNameAddr),
                                  0u);
            return;
        }
        botw::abi::call<void>(kActionSetFinished, this);
        return;
    }

    if (!isCurrentChildByAddr(this, kBananaModeCalcNameAddr)) {
        if ((static_cast<u16>(mFlags74) & kFlagNotifiedDone) == 0u) {
            updateMsgHandlerState(this, 2u, 0u);
            mFlags74 = static_cast<u16>(mFlags74) | kFlagNotifiedDone;
        }
        return;
    }

    if (static_cast<f32>(*mTimeUpFrames_s) > botw::global_at<be<f32>, kZeroFloatAddr>()) {
        botw::abi::call<void>(kTimerTickAddr, &mTimer5c);
        if (!(static_cast<f32>(mTimer5c) > botw::global_at<be<f32>, kEpsilonFloatAddr>()) &&
            (static_cast<u16>(mFlags74) & kFlagEatStarted) == 0u) {
            botw::abi::call<void>(kAiChangeChildByName, this, detail::globalPtr(kReleaseNameAddr),
                                  0u);
        }
    }

    if ((static_cast<u16>(mFlags74) & kFlagReleased) == 0u &&
        (static_cast<u16>(mFlags74) & kFlagAckReceived) != 0u) {
        void* const owner = botw::abi::call<void*>(kOwnerGetterAddr, this);
        if ((detail::readField<u32>(owner, 0x64) & kOwnerFlagRelease) == 0u) {
            botw::abi::call<void>(kReleaseHeldActorAddr, this);
            botw::abi::call<void>(kAiChangeChildByName, this, detail::globalPtr(kReleaseNameAddr),
                                  0u);
            return;
        }
    }

    void* const owner = botw::abi::call<void*>(kOwnerGetterAddr, this);
    const u32 owner_flags = detail::readField<u32>(owner, 0x64);
    if ((owner_flags & kOwnerFlagEatDone) == 0u) {
        if ((static_cast<u16>(mFlags74) & kFlagReleased) == 0u &&
            (static_cast<u16>(mFlags74) & kFlagEatStarted) == 0u) {
            botw::abi::call<void>(kAiChangeChildByName, this, detail::globalPtr(kReleaseNameAddr),
                                  0u);
        } else {
            botw::GuestLocal<std::array<u8, 8u>> tag{};
            detail::copyWords(tag.ptr(), detail::globalPtr(kEventTagAddr), 2u);
            void* const as_list = detail::readPtr(mActor.get(), 0x394);
            if (botw::abi::call<u32>(kAsEventQueryAddr, as_list, kAsEventFinishEat, 0u, 0u, 0u,
                                     tag.ptr(), 1u) != 0u) {
                updateMsgHandlerState(this, 2u, 0u);
                mFlags74 = static_cast<u16>(mFlags74) | (kFlagReleased | kFlagNotifiedDone);
                botw::abi::call<void>(kApplyHealAddr, this);
            }
        }
    } else {
        botw::GuestLocal<std::array<u8, 8u>> tag{};
        detail::copyWords(tag.ptr(), detail::globalPtr(kEventTagAddr), 2u);
        void* const as_list = detail::readPtr(mActor.get(), 0x394);
        if (botw::abi::call<u32>(kAsEventQueryAddr, as_list, kAsEventStartEat, 0u, 0u, 0u,
                                 tag.ptr(), 1u) != 0u) {
            updateMsgHandlerState(this, 1u, 1u);
            mFlags74 = static_cast<u16>(mFlags74) | kFlagEatStarted;
        } else if ((static_cast<u16>(mFlags74) & kFlagEatStarted) != 0u &&
                   (static_cast<u16>(mFlags74) & kFlagReleased) == 0u) {
            if (botw::abi::call<u32>(kGetHeldActorAddr, mActor.get()) == 0u) {
                botw::abi::call<void>(kAiChangeChildByName, this,
                                      detail::globalPtr(kReleaseNameAddr), 0u);
                return;
            }
        }
    }

    botw::GuestLocal<std::array<u8, 0x0cu>> actor_link{};
    detail::writeField<u8>(actor_link.ptr(), 0x0, 0u);
    detail::writeField<u32>(actor_link.ptr(), 0x4, 0u);
    detail::writeField<u8>(actor_link.ptr(), 0x8, 0u);
    void* const link_owner = botw::abi::call<void*>(kOwnerGetterAddr, this);
    void* const resolved = resolveOwnerActorLink(link_owner, actor_link.ptr(), true);
    if (resolved == nullptr || detail::readField<u32>(actor_link.ptr(), 0x4) == 0u) {
        botw::abi::call<void>(kActorRefDestroyAddr, actor_link.ptr(), 2u);
        return;
    }

    const void* const mtx = botw::abi::call<const void*>(kActorRefGetMatrixAddr, actor_link.ptr());
    botw::GuestLocal<sead::Vector3f> target_pos{};
    detail::writeField<u32>(target_pos.ptr(), 0x0, detail::readField<u32>(mtx, 0x0c));
    detail::writeField<u32>(target_pos.ptr(), 0x4, detail::readField<u32>(mtx, 0x1c));
    detail::writeField<u32>(target_pos.ptr(), 0x8, detail::readField<u32>(mtx, 0x2c));
    const f32 actor_y = detail::readField<f32>(mActor.get(), 0x214);
    if (botw::abi::call<u32>(kActorRefIsValidAddr, actor_link.ptr()) != 0u ||
        std::fabs(static_cast<f32>(target_pos->y) - actor_y) >
            botw::global_at<be<f32>, kHeightDiffLimitAddr>()) {
        botw::abi::call<void>(kAiChangeChildByName, this, detail::globalPtr(kReleaseNameAddr), 0u);
        botw::abi::call<void>(kActorRefDestroyAddr, actor_link.ptr(), 2u);
        return;
    }

    ActionBase* const pos_child = vcallGetCurrentChild();
    botw::GuestLocal<sead::SafeString> pos_key(
        sead::SafeString::fromGuestAddr(kTargetPosCalcKeyAddr));
    botw::GuestLocal<ksys::act::ai::GhsPmf> pos_pmf(
        ksys::act::ai::GhsPmf{0, -1, kSetTargetPosPmfAddr});
    pos_child->setDynamicParamImpl<0x0280e3a0u>(target_pos.ptr(), pos_key.ptr(), pos_pmf.ptr());

    ActionBase* const actor_child = vcallGetCurrentChild();
    void* const actor_owner = botw::abi::call<void*>(kOwnerGetterAddr, this);
    botw::GuestLocal<sead::SafeString> actor_key(
        sead::SafeString::fromGuestAddr(kTargetActorCalcKeyAddr));
    botw::GuestLocal<ksys::act::ai::GhsPmf> actor_pmf(
        ksys::act::ai::GhsPmf{0, -1, kSetTargetActorPmfAddr});
    actor_child->setDynamicParamImpl<0x0280e4ecu>(detail::addOffset(actor_owner, 0x18),
                                                  actor_key.ptr(), actor_pmf.ptr());

    botw::abi::call<void>(kActorRefDestroyAddr, actor_link.ptr(), 2u);
#endif
}

void PriestBossBananaMode::leave_() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x027fea38u, this); // ActionBase::leave_
    void* const lock_addr = detail::fieldPtr<u8>(this, 0x3c);
    acquireBananaSpinLock(lock_addr);
    detail::writeField<u32>(this, 0x38, 0u);
    botw::abi::call<void>(kMemoryBarrierAddr);
    releaseBananaSpinLock(lock_addr);
    botw::abi::call<void>(kMsgHandlerSubmitAddr, mMsgHandler24, mSenderId40, 1u);
    botw::abi::call<void>(kReleaseHeldActorAddr, this);
    *mReturnFromBananaMode_a = true;
#endif
}

bool PriestBossBananaMode::handleAck_(const ksys::MessageAck& ack) {
    const u32 msg_id = static_cast<u32>(*virtualCall<const be<u32>*>(&ack, 0u, 4u));
    if (msg_id == 0x080000d8u) {
        mFlags74 = static_cast<u16>(mFlags74) | 4u;
        return true;
    }
    return false;
}

void PriestBossBananaMode::loadParams_() {
    botw::abi::call<void>(0x027fea3cu, this); // base::loadParams_
    getStaticParam(&mHealAmount_s, "HealAmount");
    getStaticParam(&mTimeUpFrames_s, "TimeUpFrames");
    getAITreeVariable(&mReturnFromBananaMode_a, "ReturnFromBananaMode");
}

bool PriestBossBananaMode::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027fea28u, this, heap);
}

bool PriestBossBananaMode::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d2c8u, 0x1048d2ccu, 0x1013bc08u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x1013bbb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013bba8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013bb98u>>(type);
}

BOTW_EXPORT(0x0280cf80, &PriestBossBananaMode::construct);
BOTW_EXPORT(0x0280d1a8, &PriestBossBananaMode::init_);
BOTW_EXPORT(0x0280d1ac, &PriestBossBananaMode::enter_);
BOTW_EXPORT(0x0280d63c, &PriestBossBananaMode::calc_);
BOTW_EXPORT(0x0280dfd8, &PriestBossBananaMode::leave_);
BOTW_EXPORT(0x0280e084, &PriestBossBananaMode::loadParams_);
BOTW_EXPORT(0x0280e120, &PriestBossBananaMode::handleAck_);
BOTW_EXPORT(0x0280e638, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0280e688, &PriestBossBananaMode::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
