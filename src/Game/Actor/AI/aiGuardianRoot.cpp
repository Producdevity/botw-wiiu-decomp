#include "Game/Actor/AI/aiGuardianRoot.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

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

BOTW_EXPORT(0x026a1830, &GuardianRoot::init_);
BOTW_EXPORT(0x026a27e0, &GuardianRoot::leave_);
BOTW_EXPORT(0x026a2d68, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026a2da4, &aiPostLeave);
BOTW_EXPORT(0x026a2dc4, &GuardianRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026a1934, &GuardianRoot::enter_);

} // namespace uking::ai
