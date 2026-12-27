// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLifted.h"

#include <bit>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

using LiftedActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1011f3bcu>;
using LiftedSubTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10486320u, 0x10486324u, 0x1011f42cu>;

void acquireLiftedSpinLock(void* lock_addr) {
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

void releaseLiftedSpinLock(void* lock_addr) {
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

Lifted* Lifted::construct(Lifted* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<Lifted*>(detail::allocObject(0x60u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1011f504u);
    detail::writeField<u32>(self, 0x20, 0u);
    detail::writeField<u32>(self, 0x24, 0u);
    detail::writeField<u8>(self, 0x28, 0u);

    detail::writeField<u32>(self, 0x4c, 0x1011f3ccu);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x2c));
    detail::writeField<u32>(self, 0x38, 0xffffffffu);
    detail::writeField<u32>(self, 0x3c, 0xffffffffu);
    detail::writeField<u32>(self, 0x40, 0u);
    detail::writeField<u32>(self, 0x44, 0u);
    detail::writeField<u8>(self, 0x48, 0u);

    detail::writeField<u32>(self, 0x4c, 0x1011f3ecu);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x50));
    detail::writeField<u32>(self, 0x5c, 0u);
    return self;
}

bool Lifted::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ca3cu, 0x1048ca38u, 0x1011f3acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011f39cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011f38cu>>(type);
}

void Lifted::enter_(ksys::act::ai::InlineParamPack*) {
    fieldAt<be<u32>>(this, 0x24u) = 0u;
    fieldAt<u8>(this, 0x48u) = 0;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(this) + 0x2Cu);
    virtualCall<void>(reinterpret_cast<u8*>(this) + 0x2Cu, 0x20u, 2);

    ksys::act::Actor* actor = mActor;
    if (void* body = fieldAt<gptr<void>>(actor, 0xF4u))
        botw::abi::call<void>(0x03489294u, body, 0u);
    fieldAt<u8>(this, 0x28u) = 0;
    botw::abi::call<void>(0x0339bd70u, actor);

    if (!botw::abi::call<bool>(0x030ea2f4u, this)) {
        if ((static_cast<u32>(fieldAt<be<u32>>(actor, 0x364u)) & 0x40000000u) != 0u ||
            botw::abi::call<bool>(0x02951ac0u, actor)) {
            botw::abi::call<void>(0x0272d704u, this);
            return;
        }
    }
    botw::abi::call<void>(0x0272d6f4u, this);
}

void Lifted::calc_() {
    void* actor = rawPtr(mActor);
    if (void* sub_3a0 = detail::readPtr(actor, 0x3a0)) {
        const u32 flags10 = detail::readField<u32>(sub_3a0, 0x10);
        if (((flags10 >> 11u) & 1u) == 1u) {
            detail::writeField<u32>(sub_3a0, 0x10, flags10 & ~0x800u);
        }
    }

    auto* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        botw::GuestLocal<sead::SafeString> key_48c(sead::SafeString::fromGuestAddr(0x1011f48cu));
        if (botw::abi::call<bool>(kAiIsCurrentChild, this, key_48c.ptr())) {
            setFailed();
            botw::abi::call<void>(0x0378b1f0u, actor, 0u);
        } else {
            botw::GuestLocal<sead::SafeString> key_494(
                sead::SafeString::fromGuestAddr(0x1011f494u));
            botw::GuestLocal<sead::SafeString> key_49c(
                sead::SafeString::fromGuestAddr(0x1011f49cu));
            if (botw::abi::call<bool>(kAiIsCurrentChild, this, key_494.ptr()) ||
                botw::abi::call<bool>(kAiIsCurrentChild, this, key_49c.ptr())) {
                setFinished();
            }
        }
    }

    botw::GuestLocal<sead::SafeString> key_48c(sead::SafeString::fromGuestAddr(0x1011f48cu));
    if (botw::abi::call<bool>(kAiIsCurrentChild, this, key_48c.ptr())) {
        void* held = botw::abi::call<void*>(0x0378af6cu, actor);
        auto* held_actor = dynamicCast<LiftedActorTypeNode>(held, 0xe8u);
        if (held_actor == nullptr || (detail::readField<u32>(held_actor, 0x364) & 0x40u) != 0u) {
            if (botw::abi::call<bool>(0x02951afcu, actor)) {
                void* sub_324 = detail::vcallAt<void*>(actor, 0xe8, 0x324);
                if (sub_324 != nullptr && detail::readField<u8>(sub_324, 0x110) != 0u) {
                    const u32 arg_c60 = botw::abi::call<u32>(0x02951c60u, actor);
                    botw::abi::call<void>(0x0272d800u, this, arg_c60, 1u);
                    return;
                }
            }
            setFailed();
            return;
        }

        if (botw::abi::call<bool>(0x02951afcu, actor)) {
            void* other = botw::abi::call<void*>(0x0378af6cu, actor);
            auto* other_type2 = dynamicCast<LiftedSubTypeNode>(other, 0xe8u);
            const u32 arg_c60 = botw::abi::call<u32>(0x02951c60u, actor);
            botw::abi::call<void>(0x0272d800u, this, arg_c60, other_type2 != nullptr ? 1u : 0u);
            return;
        }

        if (botw::abi::call<bool>(0x02951bd4u, actor) ||
            botw::abi::call<bool>(0x02951b8cu, actor)) {
            botw::abi::call<void>(0x0272da0cu, this);
            return;
        }

        void* other = botw::abi::call<void*>(0x0378af6cu, actor);
        auto* other_type2 = dynamicCast<LiftedSubTypeNode>(other, 0xe8u);
        if (other_type2 != nullptr && (detail::readField<u32>(other_type2, 0x854) & 0x400u) != 0u) {
            botw::abi::call<void>(0x0378b1f0u, actor, 0u);
            botw::abi::call<void>(0x0378a374u, actor, 0u);
        }
        return;
    }

    botw::GuestLocal<sead::SafeString> key_4a4(sead::SafeString::fromGuestAddr(0x1011f4a4u));
    if (botw::abi::call<bool>(kAiIsCurrentChild, this, key_4a4.ptr())) {
        if (botw::abi::call<void*>(0x0378af6cu, actor) == nullptr) {
            setFailed();
            return;
        }
        if (botw::abi::call<bool>(0x02951ac0u, actor)) {
            botw::abi::call<void>(0x0272d704u, this);
            return;
        }
        detail::writeField<u8>(this, 0x28, 1u);
    }
}

void Lifted::loadParams_() { getStaticParam(&mIsGetItem_s, "IsGetItem"); }

bool Lifted::handleMessage_(const ksys::Message& message) {
    if (msgType(message) == 0x08000002u) {
        void* actor = rawPtr(mActor);
        botw::abi::call<void>(0x0378b1f0u, actor, 0u);
        botw::GuestLocal<sead::SafeString> key_4dc(sead::SafeString::fromGuestAddr(0x1011f4dcu));
        if (botw::abi::call<bool>(kAiIsCurrentChild, this, key_4dc.ptr())) {
            if (void* sub_3a0 = detail::readPtr(actor, 0x3a0)) {
                detail::writeField<u32>(sub_3a0, 0x10,
                                        detail::readField<u32>(sub_3a0, 0x10) | 0x800u);
            }
            botw::abi::call<void>(0x0272d6f4u, this);
            setFinished();
        }
        return true;
    }

    botw::GuestLocal<sead::SafeString> key_4e4(sead::SafeString::fromGuestAddr(0x1011f4e4u));
    bool can_handle = false;
    if (botw::abi::call<bool>(kAiIsCurrentChild, this, key_4e4.ptr())) {
        void* other = botw::abi::call<void*>(0x0378af6cu, rawPtr(mActor));
        if (dynamicCast<LiftedActorTypeNode>(other, 0xe8u) == nullptr) {
            can_handle = true;
        }
    }

    if (!can_handle || detail::readField<u8>(this, 0x48) != 0u || msgType(message) != 0x05800000u) {
        return false;
    }

    void* msg_data = msgData(message);
    if (msg_data == nullptr) {
        return false;
    }

    void* msg_lock = detail::addOffset(msg_data, 0x0c);
    acquireLiftedSpinLock(msg_lock);
    botw::abi::call<void>(0x0378dc60u, detail::fieldPtr(this, 0x50), msg_data);
    botw::abi::call<void>(0x04005140u);
    releaseLiftedSpinLock(msg_lock);

    detail::writeField<u8>(this, 0x48, 1u);
    const void* sender = msgSender(message);
    detail::copyWords(detail::fieldPtr(this, 0x38), sender, 4u);
    return true;
}

BOTW_EXPORT(0x0272d584, &Lifted::construct);
BOTW_EXPORT(0x0272e630, &Lifted::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0272d724, &Lifted::enter_);
BOTW_EXPORT(0x0272da1c, &Lifted::calc_);
BOTW_EXPORT(0x0272e224, &Lifted::loadParams_);
BOTW_EXPORT(0x0272df94, &Lifted::handleMessage_);
} // namespace uking::ai
