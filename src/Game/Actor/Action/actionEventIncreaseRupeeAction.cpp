// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventIncreaseRupeeAction.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventIncreaseRupeeAction::loadParams_() { getDynamicParam(&mValue_d, "Value"); }

bool EventIncreaseRupeeAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd7cu, 0x10492c84u, 0x102a5540u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a5530u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a5520u>>(type);
}

void EventIncreaseRupeeAction::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* gval_1 = detail::readGlobalPtr(0x1046d5b0u);
    botw::abi::call<void>(0x03392248u, this, params);
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mValue_d), 0x0);
    botw::GuestCString key_3_cs("CurrentRupee");
    botw::GuestLocal<sead::SafeString> key_3(key_3_cs.cstr());
    botw::abi::call<void>(0x03204a14u, gval_1, val_2, key_3.ptr());
}

void EventIncreaseRupeeAction::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x03392260u, this);
    if (res_1 != 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x032b4d18, &EventIncreaseRupeeAction::enter_);
BOTW_EXPORT(0x032b4d80, &EventIncreaseRupeeAction::calc_);
BOTW_EXPORT(0x032b4cac, &constructAction<EventIncreaseRupeeAction, 0x102a5568u>);
BOTW_EXPORT(0x032b4dbc, &EventIncreaseRupeeAction::loadParams_);
BOTW_EXPORT(0x032b51a4, &EventIncreaseRupeeAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032b5260, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
