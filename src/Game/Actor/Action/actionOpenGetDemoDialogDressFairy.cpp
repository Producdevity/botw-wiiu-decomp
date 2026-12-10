// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenGetDemoDialogDressFairy.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool OpenGetDemoDialogDressFairy::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ff4u, 0x10489ff8u, 0x1008c110u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008c100u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008c0f0u>>(type);
}

void OpenGetDemoDialogDressFairy::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
}

BOTW_EXPORT(0x0234cc98, &OpenGetDemoDialogDressFairy::enter_);
BOTW_EXPORT(0x0234cc3c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0234d0d8, &OpenGetDemoDialogDressFairy::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
