#include "Game/Actor/AI/aiAssassinBossLastAttack.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void AssassinBossLastAttack::calc_() {
    auto* child = vcallSelf<ksys::act::ai::ActionBase*, 0xd4u>(this);

    bool inPhase = false;
    {
        botw::GuestLocal<sead::SafeString> k1(sead::SafeString::fromGuestAddr(0x100cea0cu));
        if (botw::abi::call<s32>(0x037b82e8u, this, k1.ptr()) != 0) {
            inPhase = true;
        } else {
            botw::GuestLocal<sead::SafeString> k2(sead::SafeString::fromGuestAddr(0x100cea20u));
            if (botw::abi::call<s32>(0x037b82e8u, this, k2.ptr()) != 0)
                inPhase = true;
        }
    }

    if (inPhase && botw::abi::call<s32>(0x024f250cu, this) != 0) {
        aiChangeChildRaw(this, rodataStr<0x100cea30u>("End"), nullptr);
        return;
    }

    {
        botw::GuestLocal<sead::SafeString> k(sead::SafeString::fromGuestAddr(0x100cea04u));
        if (botw::abi::call<s32>(0x037b82e8u, this, k.ptr()) != 0) {
            botw::abi::call<void>(0x024f1d18u, this);
            return;
        }
    }

    if (vcallSelf<s32, 0x2cu>(child) != 0 || vcallSelf<s32, 0x24u>(child) != 0) {
        botw::GuestLocal<sead::SafeString> k(sead::SafeString::fromGuestAddr(0x100cea0cu));
        if (botw::abi::call<s32>(0x037b82e8u, this, k.ptr()) != 0)
            botw::abi::call<void>(0x030ea2e0u, this);
        else
            aiChangeChildRaw(this, rodataStr<0x100cea04u>("Charge"), nullptr);
        return;
    }

    if (vcallSelf<s32, 0x34u>(child) != 0) {
        botw::GuestLocal<sead::SafeString> k(sead::SafeString::fromGuestAddr(0x100cea0cu));
        if (botw::abi::call<s32>(0x037b82e8u, this, k.ptr()) != 0 &&
            botw::abi::call<s32>(0x024f1a28u, this) != 0) {
            aiChangeChildRaw(this, rodataStr<0x100cea20u>("Attack"), nullptr);
        }
    }
}

bool AssassinBossLastAttack::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x024f1a20u, this, heap);
}

void AssassinBossLastAttack::leave_() { botw::abi::call<void>(0x024f1e90u, this); }

bool AssassinBossLastAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b450u, 0x1048b454u, 0x100ce910u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b448u, 0x1048b44cu, 0x100ce900u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ce8f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ce8e0u>>(type);
}

void AssassinBossLastAttack::loadParams_() { botw::abi::call<void>(0x024f1e94u, this); }

BOTW_EXPORT(0x024f24b4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024f19ccu>);
BOTW_EXPORT(0x024f2508, &AssassinBossLastAttack::init_);
BOTW_EXPORT(0x024f27d4, &AssassinBossLastAttack::calc_);
BOTW_EXPORT(0x024f29d8, &AssassinBossLastAttack::leave_);
BOTW_EXPORT(0x024f2e24, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024f2e60, &aiPostLeave);
BOTW_EXPORT(0x024f2e6c, &AssassinBossLastAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x024f29dc, &AssassinBossLastAttack::loadParams_);

} // namespace uking::ai
