// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetGameDataIntAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool EventSetGameDataIntAction::oneShot_() {
    void* gdt = detail::readGlobalPtr(0x1046d5b0u);
    if (!gdt)
        return false;
    return botw::abi::tail_call<bool>(0x03203c7cu, gdt, static_cast<s32>(*detail::ptrOf(mValue_d)),
                                      &mGameDataIntName_d);
}

void EventSetGameDataIntAction::loadParams_() {
    getDynamicParam(&mValue_d, "Value");
    getDynamicParam(&mGameDataIntName_d, "GameDataIntName");
}

bool EventSetGameDataIntAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd9cu, 0x10492ca8u, 0x102a63f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a63e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a63d8u>>(type);
}

BOTW_EXPORT(0x032b9738, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032b978c, &EventSetGameDataIntAction::oneShot_);
BOTW_EXPORT(0x032b97c0, &EventSetGameDataIntAction::loadParams_);
BOTW_EXPORT(0x032b9e74, &EventSetGameDataIntAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
