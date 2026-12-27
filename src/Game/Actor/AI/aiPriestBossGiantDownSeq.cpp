// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossGiantDownSeq.h"

#include <bit>

#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void initVec2WithState(void* base, s32 offset, u32 fill_val) {
    detail::writeField<u32>(base, offset, fill_val);
    detail::writeField<u32>(base, offset + 4, fill_val);
    detail::writeField<u32>(base, offset + 8, 0u);
    detail::writeField<u8>(base, offset + 12, 0u);
    detail::writeField<u32>(base, offset + 16, 0u);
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

bool safeStringsEqual(const char* lhs, const char* rhs) {
    if (lhs == rhs)
        return true;
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (s32 rem = 0x80001; rem != 0; --rem) {
        const u8 a = static_cast<u8>(*lhs);
        const u8 b = static_cast<u8>(*rhs);
        if (a != b)
            return false;
        if (a == nul)
            return true;
        ++lhs;
        ++rhs;
    }
    return false;
}

} // namespace

PriestBossGiantDownSeq* PriestBossGiantDownSeq::construct(PriestBossGiantDownSeq* self,
                                                          const InitArg* arg) {
    if (!self) {
        self = static_cast<PriestBossGiantDownSeq*>(detail::allocObject(0xb0u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027fe7bcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1013e600u);

    detail::writeField<u32>(self, 0x24, 0u);
    detail::writeField<u32>(self, 0x28, 0u);
    detail::writeGuestPtr(self, 0x2c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x30, 0x10263910u);

    for (s32 off = 0x34; off < 0x44; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const u32 fill = detail::readGlobal<u32>(0x1013e534u);
    const u32 actor_addr = detail::readField<u32>(self, 0x0);

    detail::writeField<u32>(self, 0x44, actor_addr + 0x3d4u);
    detail::writeField<u32>(self, 0x48, 0x080000d7u);
    detail::writeField<u8>(self, 0x4c, 0u);
    detail::writeGuestPtr(self, 0x50, 0x1013e50cu);
    initVec2WithState(self, 0x54, fill);

    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x68));
    detail::writeField<u32>(self, 0x74, 0xffffffffu);
    detail::writeField<u32>(self, 0x78, 0xffffffffu);
    detail::writeField<u32>(self, 0x7c, 0u);
    detail::writeField<u32>(self, 0x80, 0u);
    detail::writeField<u8>(self, 0x84, 0u);
    detail::writeGuestPtr(self, 0x88, 0x101ad5b8u);
    initVec2WithState(self, 0x8c, fill);

    detail::writeField<u32>(self, 0xa0, fill);
    detail::writeField<u32>(self, 0xa4, fill);
    detail::writeField<u32>(self, 0xa8, fill);
    detail::writeField<u8>(self, 0xac, 0u);
    detail::writeField<u8>(self, 0xad, 0u);
    return self;
}

void PriestBossGiantDownSeq::loadParams_() {
    botw::abi::call<void>(0x027fea3cu, this); // base::loadParams_
    getStaticParam(&mRecoverIfAlreadyDown_s, "RecoverIfAlreadyDown");
    getStaticParam(&mIsUseRecover_s, "IsUseRecover");
    getStaticParam(&mHitGroundASName_s, "HitGroundASName");
    getAITreeVariable(&mKeepDistFromGround_a, "KeepDistFromGround");
    getAITreeVariable(&mIsActive_a, "IsActive");
    getAITreeVariable(&mIsArrivedAtDestination_a, "IsArrivedAtDestination");
    getAITreeVariable(&mDestinationPos_a, "DestinationPos");
}

bool PriestBossGiantDownSeq::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027fea28u, this, heap);
}

void PriestBossGiantDownSeq::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027fea30u, this, params);

    void* actor = detail::ptrOf(mActor);
    detail::writeField<u8>(this, 0xac, 0u);
    mAckFlagAd = 0u;
    detail::writeField<u32>(this, 0xa0, detail::readField<u32>(actor, 0x204));
    detail::writeField<u32>(this, 0xa4, detail::readField<u32>(actor, 0x214));
    detail::writeField<u32>(this, 0xa8, detail::readField<u32>(actor, 0x224));

    if (void* owner = botw::abi::call<void*>(0x027fe888u, this)) {
        void* lock = detail::fieldPtr(this, 0x64);
        acquireGuestSpinLock(lock);
        detail::writeField<u8>(this, 0x60, 0u);
        detail::writeField<u32>(this, 0x5c, 1u);
        botw::abi::call<void>(0x04005140u);
        releaseGuestSpinLock(lock);
        botw::abi::call<void>(0x02b38984u, detail::fieldPtr(this, 0x44),
                              detail::fieldPtr(owner, 0x128), 1u);
        detail::writeField<u8>(this, 0xac, 1u);
    }

    void* sub = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x0344a464u, sub) != 3u &&
        detail::readBool(*detail::ptrOf(mRecoverIfAlreadyDown_s))) {
        *detail::ptrOf(mIsActive_a) = false;
        if (botw::abi::call<u32>(0x0344a570u, sub) != 0u) {
            void* as_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x394);
            auto* cur_as = botw::abi::call<sead::SafeString*>(0x0370e458u, as_ctrl, 0u, 0u);
            detail::vcallAt<void>(cur_as, 0x4, 0x1c);
            detail::vcallAt<void>(cur_as, 0x4, 0x1c);
            const char* cur_cstr = detail::ptrOf(cur_as->mStringTop);
            detail::vcallAt<void>(&mHitGroundASName_s, 0x4, 0x1c);
            const char* hit_cstr = detail::ptrOf(mHitGroundASName_s.mStringTop);
            const u32 child_addr = safeStringsEqual(cur_cstr, hit_cstr) ? 0x1013e548u : 0x1013e538u;
            botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(child_addr), 0u);
            return;
        }
    }
    botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x1013e540u), 0u);
}

void PriestBossGiantDownSeq::calc_() {
    botw::abi::call<void>(0x027fea34u, this);
    if (detail::vcallSlot<u32>(this, 0xc, 4u) != 0u ||
        detail::vcallSlot<u32>(this, 0xc, 3u) != 0u) {
        return;
    }

    if (detail::readField<u8>(this, 0x84) != 0u)
        botw::abi::call<void>(0x0281d79cu, this);

    void* child = detail::vcallSlot<void*>(this, 0xc, 25u);
    if (!child) {
        detail::setFailed(this);
        return;
    }

    {
        botw::GuestLocal<sead::SafeString> key(detail::globalPtr<const char>(0x1013e554u));
        if (botw::abi::call<u32>(0x037b82e8u, this, key.ptr()) != 0u) {
            botw::GuestLocal<detail::LocalStorage<8>> as_name{};
            detail::writeField<u32>(as_name.ptr(), 0, detail::readGlobal<u32>(0x1013e49cu));
            detail::writeField<u32>(as_name.ptr(), 4, detail::readGlobal<u32>(0x1013e4a0u));
            void* as_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x394);
            if (botw::abi::call<u32>(0x0370f324u, as_ctrl, 0x38u, 0u, 0u, 0u, as_name.ptr(), 1u) !=
                0u) {
                botw::abi::call<void>(0x02b50a38u, 0u, detail::ptrOf(mActor));
                *detail::ptrOf(mIsActive_a) = false;
                botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x1013e55cu), 0u);
            }
            return;
        }
    }

    {
        botw::GuestLocal<sead::SafeString> key(detail::globalPtr<const char>(0x1013e55cu));
        if (botw::abi::call<u32>(0x037b82e8u, this, key.ptr()) != 0u) {
            void* sub = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
            if (botw::abi::call<u32>(0x0344a570u, sub) != 0u)
                botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x1013e56cu), 0u);
            return;
        }
    }

    {
        botw::GuestLocal<sead::SafeString> key(detail::globalPtr<const char>(0x1013e56cu));
        if (botw::abi::call<u32>(0x037b82e8u, this, key.ptr()) != 0u) {
            if (detail::vcallSlot<u32>(child, 0xc, 4u) == 0u)
                return;
            if (detail::readBool(*detail::ptrOf(mIsUseRecover_s))) {
                botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x1013e564u), 0u);
                return;
            }
            detail::setFinished(this);
            return;
        }
    }

    {
        botw::GuestLocal<sead::SafeString> key(detail::globalPtr<const char>(0x1013e564u));
        if (botw::abi::call<u32>(0x037b82e8u, this, key.ptr()) != 0u) {
            botw::GuestLocal<detail::LocalStorage<8>> as_name{};
            detail::writeField<u32>(as_name.ptr(), 0, detail::readGlobal<u32>(0x1013e49cu));
            detail::writeField<u32>(as_name.ptr(), 4, detail::readGlobal<u32>(0x1013e4a0u));
            void* as_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x394);
            if (botw::abi::call<u32>(0x0370f324u, as_ctrl, 0x44u, 0u, 0u, 0u, as_name.ptr(), 1u) !=
                0u) {
                botw::abi::call<void>(0x02b50a38u, 1u, detail::ptrOf(mActor));
                *detail::ptrOf(mIsActive_a) = true;
                void* dest = detail::ptrOf(mDestinationPos_a);
                detail::writeField<u32>(dest, 0x0, detail::readField<u32>(this, 0xa0));
                detail::writeField<u32>(dest, 0x4, detail::readField<u32>(this, 0xa4));
                detail::writeField<u32>(dest, 0x8, detail::readField<u32>(this, 0xa8));
            }
            if (detail::vcallSlot<u32>(child, 0xc, 4u) != 0u ||
                detail::vcallSlot<u32>(child, 0xc, 3u) != 0u) {
                detail::setFinished(this);
            }
        }
    }
}

bool PriestBossGiantDownSeq::handleAck_(const ksys::MessageAck& ack) {
    if (botw::abi::call<u32>(0x02b38decu, mSub44, &ack) == 0u)
        return false;
    mAckFlagAd = 1u;
    return true;
}

bool PriestBossGiantDownSeq::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d368u, 0x1048d36cu, 0x1013e524u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x1013e4c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013e4b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013e4a4u>>(type);
}

BOTW_EXPORT(0x0281d3b8, &PriestBossGiantDownSeq::construct);
BOTW_EXPORT(0x0281de88, &PriestBossGiantDownSeq::loadParams_);

BOTW_EXPORT(0x0281d890, &PriestBossGiantDownSeq::init_);
BOTW_EXPORT(0x0281dab4, &PriestBossGiantDownSeq::calc_);
BOTW_EXPORT(0x0281dff4, &PriestBossGiantDownSeq::handleAck_);
BOTW_EXPORT(0x0281e0cc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0281e120, &PriestBossGiantDownSeq::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
