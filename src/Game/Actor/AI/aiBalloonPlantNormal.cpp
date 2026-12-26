#include "Game/Actor/AI/aiBalloonPlantNormal.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

bool BalloonPlantNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b580u, 0x1048b584u, 0x100d2e3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d2dc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d2db4u>>(type);
}

void BalloonPlantNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kInitBalloon = 0x0250af34u;
    constexpr u32 kBody = 0x100d2e9cu;
    constexpr u32 kWakeUp = 0x0339bd70u;
    constexpr u32 kChangeToWait = 0x0250b108u;
    (void)params;
    botw::abi::call<void>(kInitBalloon, this);
    botw::GuestLocal<sead::SafeString> body(sead::SafeString::fromGuestAddr(kBody));
    mBalloonBodyName.assignCopy(*body);
    botw::abi::call<void>(kWakeUp, detail::ptrOf(mActor));
    botw::abi::call<void>(kChangeToWait, this);
}

BOTW_EXPORT(0x0250c0ec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0250c128, &aiPostLeave);
BOTW_EXPORT(0x0250c134, &BalloonPlantNormal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0250b138, &BalloonPlantNormal::enter_);

} // namespace uking::ai
