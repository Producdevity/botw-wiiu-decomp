// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSimpleOpenMessageDialogAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void SimpleOpenMessageDialogAction::loadParams_() {
    getDynamicParam(&mMstxt_d, "Mstxt");
    getDynamicParam(&mLabel_d, "Label");
}

bool SimpleOpenMessageDialogAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490114u, 0x104925f4u, 0x102828a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10282890u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10282880u>>(type);
}

void SimpleOpenMessageDialogAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x20, static_cast<u8>(0u));
}

BOTW_EXPORT(0x03119d98, &SimpleOpenMessageDialogAction::enter_);
BOTW_EXPORT(0x03119ed4, &SimpleOpenMessageDialogAction::loadParams_);
BOTW_EXPORT(0x0311a3c8, &SimpleOpenMessageDialogAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0311a484, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
