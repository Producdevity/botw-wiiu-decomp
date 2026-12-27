// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossIronBall.h"

#include <bit>

#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void initActorMsgSlot(void* base, s32 offset, u32 actor_addr, u32 msg_id, u32 vtable) {
    void* slot = detail::addOffset(base, offset);
    detail::writeField<u32>(slot, 0x0, actor_addr + 0x3d4u);
    detail::writeField<u32>(slot, 0x4, msg_id);
    detail::writeField<u8>(slot, 0x8, 0u);
    detail::writeGuestPtr(slot, 0xc, vtable);
}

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

bool isCurrentChildGuest(const PriestBossIronBall* self, u32 name_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(name_addr));
    return botw::abi::call<u32>(0x037b82e8u, self, key.ptr()) != 0u;
}

bool checkActorParam0x394(ksys::act::Actor* actor) {
    botw::GuestLocal<sead::SafeString> key(botw::global_at<sead::SafeString, 0x1013f5d0u>());
    return botw::abi::call<u32>(0x03712d8cu, detail::readPtr(actor, 0x394), 0u, 0u, key.ptr()) !=
           0u;
}

void changeChildWithPlayerPos(PriestBossIronBall* self, ksys::act::Actor* actor,
                              const char* child_name) {
    botw::GuestLocal<detail::LocalStorage<0x684>> param_buf;
    botw::abi::call<void>(0x0420cbd8u, param_buf.ptr(), 0x20u, 0x34u, 0x02826f30u);
    detail::writeField<u32>(param_buf.ptr(), 0x680, 0u);

    void* const player_pos = botw::abi::call<void*>(0x0294e940u, actor);
    botw::GuestLocal<sead::SafeString> var_key(sead::SafeString::fromGuestAddr(0x1013f7ccu));
    botw::abi::call<void>(0x030ec7dcu, param_buf.ptr(), player_pos, var_key.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, child_name, param_buf.ptr());
    botw::abi::call<void>(0x0420cd64u, param_buf.ptr(), 0x20u, 0x34u, 0x02826fccu, 0u, 0u);
}

} // namespace

PriestBossIronBall* PriestBossIronBall::construct(PriestBossIronBall* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<PriestBossIronBall*>(detail::allocObject(0x54cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1013f8ecu);

    for (s32 off = 0x20; off < 0x3c; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x3c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x40, 0x10263910u);
    detail::writeGuestPtr(self, 0x44, 0x10263a00u);
    detail::writeGuestPtr(self, 0x48, 0x10263910u);
    detail::writeField<u32>(self, 0x4c, 0u);
    detail::writeField<u8>(self, 0x50, 0u);
    detail::writeField<u8>(self, 0x51, 0u);
    detail::writeField<u8>(self, 0x52, 0u);
    detail::writeField<u8>(self, 0x53, 0u);

    botw::abi::call<void>(0x04211384u, detail::addOffset(self, 0x54), 0x2e0u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x54), 8u, 0x5cu, 0x028272d8u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x334), 8u, 0x34u, 0x02827424u);

    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    initActorMsgSlot(self, 0x4d4, actor_addr, 0x08000008u, 0x1013f6a8u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x4e4));
    detail::writeField<u32>(self, 0x4f0, 0u);
    detail::writeField<u32>(self, 0x4f4, 0u);
    detail::writeField<u32>(self, 0x4f8, 0u);

    initActorMsgSlot(self, 0x4fc, actor_addr, 0x080000dau, 0x1013f668u);
    detail::writeField<u32>(self, 0x50c, 0u);
    detail::writeField<u32>(self, 0x51c, 0u);
    detail::writeField<u32>(self, 0x520, 0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x524));

    initActorMsgSlot(self, 0x530, actor_addr, 0x080000deu, 0x1013f6c0u);
    detail::writeField<u32>(self, 0x540, 0u);
    detail::writeField<u32>(self, 0x544, 1u);
    detail::writeField<u32>(self, 0x548, 0xffffffffu);
    return self;
}

void PriestBossIronBall::calc_() {
    if (vcallSelf<u32, 0x2cu>(this) != 0u)
        return;
    if (vcallSelf<u32, 0x24u>(this) != 0u)
        return;
    if (vcallGetCurrentChild() == nullptr)
        return;

    botw::abi::call<void>(0x02825b3cu, this);

    ksys::act::ai::ActionBase* const child = vcallGetCurrentChild();
    void* const player_pos = botw::abi::call<void*>(0x0294e940u, detail::ptrOf(mActor));
    botw::GuestLocal<sead::SafeString> pos_key(sead::SafeString::fromGuestAddr(0x1013f7ccu));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = 0x02826ec8u;
    child->setDynamicParamImpl<0x02827088u>(player_pos, pos_key.ptr(), setter.ptr());

    void* const unit = detail::readPtr(detail::ptrOf(mPriestBossMetaAIUnit_a), 0x0);
    if (botw::global_at<be<s32>, 0x10486fbcu>() == 0) {
        botw::global_at<be<s32>, 0x10486fbcu>() = 1;
        botw::global_at<be<u32>, 0x1048712cu>() = 0x1013f680u;
    }
    if (unit == nullptr)
        return;
    if (detail::vcallAt<u32>(unit, 0x0, 0x0c, botw::global_ptr_at<u8, 0x1048712cu>()) == 0u)
        return;

    if (detail::readField<u8>(this, 0x53) == 0u && botw::abi::call<u32>(0x02b4917cu, unit) != 0u) {
        detail::writeField<u8>(this, 0x53, 1u);
        botw::GuestLocal<detail::LocalStorage<0xc>> link_buf;
        detail::writeField<u8>(link_buf.ptr(), 0x0, 0u);
        detail::writeField<u32>(link_buf.ptr(), 0x4, 0u);
        detail::writeField<u8>(link_buf.ptr(), 0x8, 0u);
        for (u32 idx = 0u; idx < 8u; ++idx) {
            if (botw::abi::call<u32>(0x02b481a0u, unit, idx + 0xbu, link_buf.ptr()) != 0u) {
                void* const slot =
                    detail::fieldPtr<u8>(this, 0x334 + static_cast<s32>(idx * 0x34u));
                void* const lock_addr = detail::fieldPtr<u8>(slot, 0x20);
                acquireGuestSpinLock(lock_addr);
                detail::writeField<u32>(slot, 0x10, 4u);
                *detail::fieldPtr<sead::Vector3f>(slot, 0x14) = sead::Vector3f::zero();
                botw::abi::call<void>(0x0434c6c8u);
                releaseGuestSpinLock(lock_addr);
                botw::abi::call<void>(0x02b38a20u, slot, link_buf.ptr(), 1u);
            }
        }
        botw::abi::call<void>(0x031f9d70u, link_buf.ptr(), 2u);
    }

    if (isCurrentChildGuest(this, 0x1013f7e4u)) {
        if (detail::readField<u8>(this, 0x52) == 0u &&
            botw::abi::call<u32>(0x02824a98u, this) != 0u) {
            detail::writeField<u8>(this, 0x52, 1u);
            botw::abi::call<void>(0x02824c2cu, this);
        }
        if (detail::readField<u8>(this, 0x51) == 0u) {
            detail::writeField<u8>(this, 0x51, 1u);
            botw::abi::call<void>(0x02825318u, this);
        }
        if (botw::abi::call<u32>(0x02824a6cu, this) != 0u) {
            if (detail::readField<u8>(this, 0x52) == 0u)
                botw::abi::call<void>(0x02824c2cu, this);
            changeChildWithPlayerPos(this, detail::ptrOf(mActor),
                                     botw::global_ptr_at<const char, 0x1013f7c4u>());
        }
    } else if (isCurrentChildGuest(this, 0x1013f7c4u)) {
        if (botw::abi::call<u32>(0x02824a98u, this) != 0u) {
            detail::writeField<u32>(this, 0x4f8, detail::readField<u32>(this, 0x4f8) + 1u);
            vcallSelf<void, 0x114u>(this);
        } else if (detail::readField<u8>(detail::ptrOf(mIsAfterAttack_s), 0x0) == 0u) {
            ksys::act::ai::ActionBase* const cur = vcallGetCurrentChild();
            if (vcallSelf<u32, 0x2cu>(cur) != 0u || vcallSelf<u32, 0x24u>(cur) != 0u)
                setFinished();
        } else if (botw::abi::call<u32>(0x02824aecu, this) != 0u) {
            setFinished();
        }

        if (detail::readField<u8>(detail::ptrOf(mIsAfterAttack_s), 0x0) != 0u &&
            detail::readField<u32>(this, 0x4f8) == 7u &&
            checkActorParam0x394(detail::ptrOf(mActor))) {
            changeChildWithPlayerPos(this, detail::ptrOf(mActor),
                                     botw::global_ptr_at<const char, 0x1013f7d8u>());
        }
    } else if (isCurrentChildGuest(this, 0x1013f7d8u)) {
        u32 ready = 0u;
        if (botw::abi::call<u32>(0x02824a98u, this) != 0u) {
            vcallSelf<void, 0x114u>(this);
            ready = botw::abi::call<u32>(0x02b4922cu, unit);
        } else {
            if (botw::abi::call<u32>(0x02824aecu, this) != 0u &&
                checkActorParam0x394(detail::ptrOf(mActor))) {
                setFinished();
            }
            ready = botw::abi::call<u32>(0x02b4922cu, unit);
        }
        if (ready != 0u) {
            botw::abi::call<void>(0x037b8284u, this, botw::global_ptr_at<const char, 0x1013f7f8u>(),
                                  0u);
        }
    } else if (isCurrentChildGuest(this, 0x1013f7f8u)) {
        if (vcallGetCurrentChild() != nullptr) {
            ksys::act::ai::ActionBase* const cur = vcallGetCurrentChild();
            if (vcallSelf<u32, 0x2cu>(cur) != 0u || vcallSelf<u32, 0x24u>(cur) != 0u)
                setFinished();
        }
    }

    botw::abi::call<void>(0x02825054u, this);
    if (detail::readField<u8>(this, 0x50) == 0u)
        detail::writeField<u8>(this, 0x50, 1u);
}

void PriestBossIronBall::loadParams_() {
    getStaticParam(&mIronBallWaitThunderTime_s, "IronBallWaitThunderTime");
    getStaticParam(&mChangeEndAnime_s, "ChangeEndAnime");
    getStaticParam(&mIronBallOffsetY_s, "IronBallOffsetY");
    getStaticParam(&mIronBallRadius_s, "IronBallRadius");
    getStaticParam(&mIronBallAngle_s, "IronBallAngle");
    getStaticParam(&mIronSummonLeftBoneName_s, "IronSummonLeftBoneName");
    getStaticParam(&mIronSummonRightBoneName_s, "IronSummonRightBoneName");
    getStaticParam(&mIronBallAngleOffset_s, "IronBallAngleOffset");
    getStaticParam(&mIsAfterAttack_s, "IsAfterAttack");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

bool PriestBossIronBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d3f8u, 0x1048d3fcu, 0x1013f630u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013f620u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013f610u>>(type);
}

BOTW_EXPORT(0x02824664, &PriestBossIronBall::construct);
BOTW_EXPORT(0x02825dec, &PriestBossIronBall::calc_);
BOTW_EXPORT(0x0282665c, &PriestBossIronBall::loadParams_);

BOTW_EXPORT(0x028271d4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0282721c, &PriestBossIronBall::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
