#include <bit>
#include "Game/Actor/AI/aiGuardianRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

bool isGuardianChildState(const void* self, const char* name) {
    botw::GuestLocal<sead::SafeString> key(name);
    return botw::abi::call<u32>(0x037b82e8u, self, key.ptr()) != 0u;
}

void acquireGuardianSpinLock(void* lock_addr) {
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

void releaseGuardianSpinLock(void* lock_addr) {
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

void sendGuardianLifeRequest(void* life, bool with_flag_80) {
    botw::GuestLocal<LocalStorage<0x30>> req;
    botw::abi::call<void>(0x02aeff1cu, req.ptr());
    detail::writeField<u32>(req.ptr(), 0x04, 100u);
    detail::writeField<s32>(req.ptr(), 0x10, -1);
    detail::writeField<u32>(req.ptr(), 0x14, 22u);
    if (with_flag_80) {
        detail::writeField<u32>(req.ptr(), 0x18, detail::readField<u32>(req.ptr(), 0x18) | 0x80u);
    }
    if (detail::readPtr(life, 0x00) != nullptr) {
        void* const lock_addr = detail::addOffset(life, 0x14);
        acquireGuardianSpinLock(lock_addr);
        detail::vcallAt<void>(detail::readPtr(life, 0x00), 0x00, 0x2c, req.ptr());
        botw::abi::call<void>(0x04005140u);
        releaseGuardianSpinLock(lock_addr);
    }
}

void changeGuardianToReaction(GuardianRoot* self) {
    botw::abi::call<void>(0x02674e3cu, self, 0u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1010cabcu>("\xe3\x83\xaa\xe3\x82\xa2\xe3\x82\xaf\xe3\x82\xb7\xe3\x83\xa7\xe3"
                               "\x83\xb3"),
        nullptr);
}

void issueGuardianAsCommand(void* guardian) {
    botw::GuestLocal<LocalStorage<0x8>> cmd;
    detail::writeField<u32>(cmd.ptr(), 0x00, 0x0000ffffu);
    detail::writeField<u32>(cmd.ptr(), 0x04, 0x026a2db0u);
    botw::abi::call<void>(0x03712c90u, detail::readPtr(guardian, 0x394), 0u, 0u, cmd.ptr());
}

} // namespace

bool GuardianRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02674a78u, this, heap);
}

void GuardianRoot::leave_() { botw::abi::call<void>(0x02674a88u, this); }

bool GuardianRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c51cu, 0x1048c520u, 0x1010c9bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c33cu, 0x1048c340u, 0x1010c96cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010c95cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010c94cu>>(type);
}

void GuardianRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kInitGuardian = 0x02674a80u;
    constexpr u32 kGetGuardian = 0x02674b2cu;
    constexpr u32 kGetPlacement = 0x0204151cu;
    constexpr u32 kChangeToNormal = 0x026a1834u;
    constexpr u32 kChangeToDead = 0x026a1884u;
    constexpr s32 kGuardianFlags = 0xe8c;
    constexpr u32 kGuardianFlag_Dead = 1;
    constexpr s32 kPlacementState = 0x3c;
    constexpr u32 kPlacementState_Revived = 2;
    (void)params;
    botw::abi::call<void>(kInitGuardian, this);
    mMessage.reset();
    const auto* guardian = botw::abi::call<const void*>(kGetGuardian, this);
    const bool is_dead =
        guardian != nullptr &&
        (detail::readField<u32>(guardian, kGuardianFlags) & kGuardianFlag_Dead) != 0u &&
        detail::readField<u32>(botw::abi::call<const void*>(kGetPlacement, guardian),
                               kPlacementState) != kPlacementState_Revived;
    botw::abi::call<void>(is_dead ? kChangeToDead : kChangeToNormal, this);
}

void GuardianRoot::calc_() {
    constexpr u32 kCalcBase = 0x02674a84u;
    constexpr u32 kGetGuardian = 0x02674b2cu;
    constexpr u32 kGetSensor = 0x02674c94u;
    constexpr u32 kUpdateSensor = 0x02b70518u;
    constexpr u32 kCallXLinkEvent = 0x031abb78u;
    constexpr u32 kSetStateIndex = 0x02674e00u;
    constexpr u32 kSetStateFlag = 0x02674e3cu;
    constexpr u32 kChangeChild = 0x037b8284u;
    constexpr u32 kChangeToNormal = 0x026a1834u;
    constexpr u32 kChangeToDead = 0x026a1884u;
    constexpr u32 kWakeFromDormant = 0x026a19d4u;
    constexpr u32 kChangeToChase = 0x026a1aa8u;
    constexpr u32 kChangeToSoundReact = 0x026a1cd8u;
    constexpr u32 kChangeToLost = 0x026a1da8u;
    constexpr u32 kChangeToSightReact = 0x026a1df8u;
    constexpr u32 kCheckAwake = 0x0339a0d0u;
    constexpr u32 kCheckCanReact = 0x0294bb94u;

    botw::abi::call<void>(kCalcBase, this);
    void* const guardian = botw::abi::call<void*>(kGetGuardian, this);
    if (guardian == nullptr) {
        botw::abi::call<void>(kChangeToNormal, this);
        return;
    }
    void* const sensor = botw::abi::call<void*>(kGetSensor, this);
    if (sensor == nullptr) {
        botw::abi::call<void>(kChangeToNormal, this);
        return;
    }

    botw::abi::call<void>(kUpdateSensor, guardian, static_cast<u32>(mField24), sensor);

    const char* const kStateDormant = rodataStr<0x1010ca5cu>("\xe4\xbb\xae\xe6\xad\xbb");
    const char* const kStateWait = rodataStr<0x1010ca64u>("\xe5\xbe\x85\xe6\xa9\x9f");
    const char* const kStateWake = rodataStr<0x1010ca6cu>("\xe8\xb5\xb7\xe5\x8b\x95");
    const char* const kStateChase = rodataStr<0x1010ca74u>("\xe8\xbf\xbd\xe8\xb7\xa1");
    const char* const kStateLightningStun =
        rodataStr<0x1010ca7cu>("\xe8\x90\xbd\xe9\x9b\xb7\xe3\x82\xb9\xe3\x82\xbf\xe3\x83\xb3");
    const char* const kStateLost = rodataStr<0x1010ca98u>("\xe8\xa6\x8b\xe5\xa4\xb1\xe3\x81\x84");
    const char* const kStateLookAround =
        rodataStr<0x1010caa4u>("\xe8\xa6\x8b\xe5\x9b\x9e\xe3\x81\x99");
    const char* const kStateSoundReact =
        rodataStr<0x1010cab0u>("\xe9\x9f\xb3\xe5\x8f\x8d\xe5\xbf\x9c");
    const char* const kStateReaction = rodataStr<0x1010cabcu>(
        "\xe3\x83\xaa\xe3\x82\xa2\xe3\x82\xaf\xe3\x82\xb7\xe3\x83\xa7\xe3\x83\xb3");
    const char* const kStateSightReact =
        rodataStr<0x1010cad0u>("\xe8\xa6\x96\xe8\xa6\x9a\xe5\x8f\x8d\xe5\xbf\x9c");

    const auto* const hp = detail::vcallAt<const be<s32>*>(guardian, 0xe8, 0x2bc);
    if (hp != nullptr && static_cast<s32>(*hp) <= 0) {
        mFlags28 = static_cast<u32>(mFlags28) & ~3u;
    } else {
        if ((static_cast<u32>(fieldAt<be<u32>>(guardian, 0x364u)) & 0x40u) != 0u) {
            botw::abi::call<void>(kChangeToNormal, this);
            return;
        }

        if (!isGuardianChildState(this, kStateDormant) &&
            !isGuardianChildState(this, kStateLightningStun) && mMessage.mIsReceived != 0u) {
            botw::abi::call<void>(kCallXLinkEvent, guardian, rodataStr<0x1010ca8cu>("Lightning"));
            mMessage.reset();
            botw::abi::call<void>(kSetStateFlag, this, 0u);
            botw::abi::call<void>(kSetStateIndex, this, 0u);
            botw::abi::call<void>(kChangeChild, this, kStateLightningStun, nullptr);
            return;
        }

        if (!isGuardianChildState(this, kStateDormant) && (static_cast<u32>(mFlags28) & 2u) != 0u) {
            botw::abi::call<void>(kChangeToDead, this);
            mFlags28 = static_cast<u32>(mFlags28) & ~2u;
            return;
        }

        if (isGuardianChildState(this, kStateDormant) &&
            (botw::abi::call<u32>(kCheckAwake, guardian) != 0u ||
             (static_cast<u32>(mFlags28) & 1u) != 0u)) {
            botw::abi::call<void>(kWakeFromDormant, this);
            return;
        }

        mFlags28 = static_cast<u32>(mFlags28) & ~3u;
    }

    const bool can_start_reaction = !isGuardianChildState(this, kStateReaction) &&
                                    !isGuardianChildState(this, kStateLightningStun);
    const u32 flags_e8c = fieldAt<be<u32>>(guardian, 0xe8cu);
    const bool has_flag_2000 = (flags_e8c & 0x2000u) != 0u;

    if (can_start_reaction) {
        if (!(botw::abi::call<u32>(kCheckCanReact, guardian) == 0u && !has_flag_2000)) {
            const auto* const hp2 = detail::vcallAt<const be<s32>*>(guardian, 0xe8, 0x2bc);
            if (hp2 != nullptr && static_cast<s32>(*hp2) <= 0) {
                changeGuardianToReaction(this);
                return;
            }
            if (isGuardianChildState(this, kStateDormant)) {
                botw::abi::call<void>(kWakeFromDormant, this);
                return;
            }

            if (isGuardianChildState(this, kStateWait) || isGuardianChildState(this, kStateLost) ||
                isGuardianChildState(this, kStateLookAround)) {
                changeGuardianToReaction(this);
                return;
            }

            void* const obj = detail::vcallAt<void*>(guardian, 0xe8, 0x3fc);
            const bool need_reaction = !(detail::vcallAt<u32>(obj, 0x1c, 0x4c, 0u) == 0u &&
                                         detail::vcallAt<u32>(obj, 0x1c, 0x4c, 7u) == 0u &&
                                         detail::vcallAt<u32>(obj, 0x1c, 0x4c, 11u) == 0u);
            if (has_flag_2000) {
                sendGuardianLifeRequest(obj, true);
                changeGuardianToReaction(this);
                return;
            }
            if (need_reaction) {
                changeGuardianToReaction(this);
                return;
            }
        }
    } else if (has_flag_2000) {
        sendGuardianLifeRequest(detail::vcallAt<void*>(guardian, 0xe8, 0x3fc), false);
    }

    void* const active_child = detail::vcallAt<void*>(this, 0x0c, 0xd4);
    if (detail::vcallAt<void*>(active_child, 0x0c, 0x2c) != nullptr ||
        detail::vcallAt<u32>(active_child, 0x0c, 0x24) != 0u) {
        if (isGuardianChildState(this, kStateWake)) {
            if (fieldAt<u8>(sensor, 0x48u) != 0u || fieldAt<u8>(sensor, 0x4au) != 0u) {
                botw::abi::call<void>(kChangeToChase, this);
            } else {
                botw::abi::call<void>(kChangeToNormal, this);
            }
            return;
        }
        if (isGuardianChildState(this, kStateLightningStun) ||
            isGuardianChildState(this, kStateReaction)) {
            botw::abi::call<void>(kChangeToSoundReact, this);
            return;
        }
        const bool had_target =
            isGuardianChildState(this, kStateChase) || isGuardianChildState(this, kStateSightReact);
        if (fieldAt<u8>(sensor, 0x48u) != 0u || fieldAt<u8>(sensor, 0x4au) != 0u) {
            botw::abi::call<void>(kChangeToChase, this);
            return;
        }
        if (had_target) {
            botw::abi::call<void>(kChangeToLost, this);
            return;
        }
        if (fieldAt<u8>(sensor, 0x49u) != 0u) {
            botw::abi::call<void>(kChangeToSoundReact, this);
            return;
        }
        botw::abi::call<void>(kChangeToNormal, this);
        return;
    }

    if (isGuardianChildState(this, kStateChase)) {
        if (fieldAt<u8>(sensor, 0x48u) == 0u) {
            botw::abi::call<void>(kChangeToLost, this);
            return;
        }
    } else if (isGuardianChildState(this, kStateLost)) {
        if (fieldAt<u8>(sensor, 0x48u) != 0u) {
            botw::abi::call<void>(kChangeToChase, this);
            return;
        }
    } else if (!isGuardianChildState(this, kStateWait) &&
               !isGuardianChildState(this, kStateLookAround)) {
        if (isGuardianChildState(this, kStateSoundReact) && fieldAt<u8>(sensor, 0x48u) != 0u) {
            botw::abi::call<void>(kChangeToSightReact, this);
            return;
        }
    } else {
        if (fieldAt<u8>(sensor, 0x4au) != 0u) {
            botw::abi::call<void>(kChangeToChase, this);
            return;
        }
        if (fieldAt<u8>(sensor, 0x48u) != 0u) {
            botw::abi::call<void>(kChangeToSightReact, this);
            return;
        }
        if (fieldAt<u8>(sensor, 0x49u) != 0u) {
            botw::abi::call<void>(kChangeToSoundReact, this);
            return;
        }
    }

    issueGuardianAsCommand(guardian);
}

bool GuardianRoot::handleMessage_(const ksys::Message* message) {
    constexpr u32 kGetGuardian = 0x02674b2cu;
    constexpr u32 kHandleMessage = 0x02b3572cu;
    constexpr u32 kChangeToNormal = 0x026a1834u;

    void* const guardian = botw::abi::call<void*>(kGetGuardian, this);
    if (message == nullptr || guardian == nullptr)
        return true;
    if (botw::abi::call<bool>(kHandleMessage, &mMessage, message, guardian))
        return true;

    if (uking::actor::getMessageType(message) == 0x0800004bu) {
        mFlags28 = static_cast<u32>(mFlags28) | 1u;
        return true;
    }
    if (uking::actor::getMessageType(message) == 0x0800004cu) {
        mFlags28 = static_cast<u32>(mFlags28) | 2u;
        return true;
    }
    if (uking::actor::getMessageType(message) == 0x03000003u) {
        const auto* const hp = detail::vcallAt<const be<s32>*>(guardian, 0xe8, 0x2bc);
        if (hp == nullptr || static_cast<s32>(*hp) > 0) {
            botw::abi::call<void>(kChangeToNormal, this);
            return false;
        }
    }
    return true;
}

BOTW_EXPORT(0x026a1830, &GuardianRoot::init_);
BOTW_EXPORT(0x026a1ec8, &GuardianRoot::calc_);
BOTW_EXPORT(0x026a27e0, &GuardianRoot::leave_);
BOTW_EXPORT(0x026a2860, &GuardianRoot::handleMessage_);
BOTW_EXPORT(0x026a2d68, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026a2da4, &aiPostLeave);
BOTW_EXPORT(0x026a2dc4, &GuardianRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026a1934, &GuardianRoot::enter_);

} // namespace uking::ai
