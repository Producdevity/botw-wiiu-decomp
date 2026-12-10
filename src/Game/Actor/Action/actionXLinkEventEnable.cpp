// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionXLinkEventEnable.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void XLinkEventEnable::loadParams_() { getDynamicParam(&mIsEnable_d, "IsEnable"); }

bool XLinkEventEnable::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b060u, 0x1048b064u, 0x100be4fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100be4ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100be4dcu>>(type);
}

bool XLinkEventEnable::oneShot_() {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsEnable_d), 0x0);
    botw::abi::call<void>(0x0383ec68u, detail::ptrOf(mActor), 0x19u, val_1, 0u);
    return true;
}

BOTW_EXPORT(0x0246e420, &XLinkEventEnable::oneShot_);
BOTW_EXPORT(0x0246e360, &constructAction<XLinkEventEnable, 0x100be520u>);
BOTW_EXPORT(0x0246e3cc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0246e460, &XLinkEventEnable::loadParams_);
BOTW_EXPORT(0x0246e880, &XLinkEventEnable::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
