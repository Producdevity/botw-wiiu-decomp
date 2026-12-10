// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSuccessGet.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventSuccessGet::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488598u, 0x1048859cu, 0x10043cb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10043ca8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10043c98u>>(type);
}

bool EventSuccessGet::oneShot_() {
    botw::abi::call<void>(0x03796a50u, detail::ptrOf(mActor));
    return true;
}

BOTW_EXPORT(0x021c48f0, &EventSuccessGet::oneShot_);
BOTW_EXPORT(0x021c4838, &constructAction<EventSuccessGet, 0x10043cdcu>);
BOTW_EXPORT(0x021c489c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021c4bf0, &EventSuccessGet::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
