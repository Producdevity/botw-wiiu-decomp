// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventDoorOpenAndClose.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventDoorOpenAndClose::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02163b80u, this, params);
    std::memcpy(detail::ptrOf(mIsOpenDoor_a), detail::ptrOf(mDynIsOpen_d), 1);
    std::memcpy(detail::ptrOf(mIsOpenToInside_a), detail::ptrOf(mDynIsOpenToInside_d), 1);
}

bool EventDoorOpenAndClose::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488370u, 0x10488374u, 0x1003dcfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487f30u, 0x10487f34u, 0x1003dcecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003dcdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003dcccu>>(type);
}

void EventDoorOpenAndClose::leave_() { botw::abi::tail_call<void>(0x02163d28u, this); }

void EventDoorOpenAndClose::loadParams_() {
    botw::abi::call<void>(0x02163d2cu, this); // base::loadParams_
    getDynamicParam(&mDynIsOpenToInside_d, "DynIsOpenToInside");
    getDynamicParam(&mDynIsOpen_d, "DynIsOpen");
    getAITreeVariable(&mIsOpenDoor_a, "IsOpenDoor");
    getAITreeVariable(&mIsOpenToInside_a, "IsOpenToInside");
}

void EventDoorOpenAndClose::calc_() { botw::abi::tail_call<void>(0x02163bdcu, this); }

BOTW_EXPORT(0x021a37dc, &EventDoorOpenAndClose::enter_);
BOTW_EXPORT(0x021a3828, &EventDoorOpenAndClose::calc_);
BOTW_EXPORT(0x021a3d8c, &EventDoorOpenAndClose::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021a3724, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02163b24u>);
BOTW_EXPORT(0x021a382c, &EventDoorOpenAndClose::leave_);
BOTW_EXPORT(0x021a3830, &EventDoorOpenAndClose::loadParams_);

BOTW_EXPORT(0x021a36ac,
            &constructActionWithPad<EventDoorOpenAndClose, 0x1003dd50u, 0x02163a88u, 0xcu>);

} // namespace uking::action
