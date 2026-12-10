// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventIncreaseGameDataIntAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void EventIncreaseGameDataIntAction::loadParams_() {
    getDynamicParam(&mValue_d, "Value");
    getDynamicParam(&mGameDataIntName_d, "GameDataIntName");
}

bool EventIncreaseGameDataIntAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd74u, 0x10492c7cu, 0x102a5210u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a5200u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a51f0u>>(type);
}

bool EventIncreaseGameDataIntAction::oneShot_() {
    auto* gval_1 = detail::readGlobalPtr(0x1046d5b0u);
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mValue_d), 0x0);
    botw::abi::call<void>(0x03204944u, gval_1, val_2, &mGameDataIntName_d);
    return true;
}

BOTW_EXPORT(0x032b35b4, &EventIncreaseGameDataIntAction::oneShot_);
BOTW_EXPORT(0x032b3560, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032b35f8, &EventIncreaseGameDataIntAction::loadParams_);
BOTW_EXPORT(0x032b3cac, &EventIncreaseGameDataIntAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
