// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventAddGameDataToRupeeAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void EventAddGameDataToRupeeAction::loadParams_() {
    getDynamicParam(&mIsSignInversion_d, "IsSignInversion");
    getDynamicParam(&mGameDataIntAddValueName_d, "GameDataIntAddValueName");
}

bool EventAddGameDataToRupeeAction::init_(sead::Heap* heap) { return true; }

void EventAddGameDataToRupeeAction::leave_() {}

bool EventAddGameDataToRupeeAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104882bcu, 0x104882c0u, 0x1003badcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003baccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003babcu>>(type);
}

void EventAddGameDataToRupeeAction::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x03392260u, this);
    if (res_1 != 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x021973d4, &EventAddGameDataToRupeeAction::calc_);
BOTW_EXPORT(0x02197414, &EventAddGameDataToRupeeAction::loadParams_);

BOTW_EXPORT(0x021972d0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02197324, &EventAddGameDataToRupeeAction::init_);
BOTW_EXPORT(0x02197410, &EventAddGameDataToRupeeAction::leave_);
BOTW_EXPORT(0x02197ac4, &EventAddGameDataToRupeeAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
