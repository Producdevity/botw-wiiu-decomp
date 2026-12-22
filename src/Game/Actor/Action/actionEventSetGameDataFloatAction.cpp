// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetGameDataFloatAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool EventSetGameDataFloatAction::oneShot_() {
    void* gd_mgr = detail::readGlobalPtr(0x1046d5b0u);
    if (!gd_mgr)
        return false;
    return botw::abi::tail_call<bool>(0x03203d60u, gd_mgr, &mGameDataFloatName_d,
                                      static_cast<f32>(*detail::ptrOf(mValue_d)));
}

void EventSetGameDataFloatAction::loadParams_() {
    getDynamicParam(&mValue_d, "Value");
    getDynamicParam(&mGameDataFloatName_d, "GameDataFloatName");
}

bool EventSetGameDataFloatAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488540u, 0x10488544u, 0x10042e6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10042e5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10042e4cu>>(type);
}

BOTW_EXPORT(0x021bf9c4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021bfa18, &EventSetGameDataFloatAction::oneShot_);
BOTW_EXPORT(0x021bfa4c, &EventSetGameDataFloatAction::loadParams_);
BOTW_EXPORT(0x021c0140, &EventSetGameDataFloatAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
