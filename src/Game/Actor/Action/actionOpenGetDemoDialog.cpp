// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenGetDemoDialog.h"

namespace uking::action {

void OpenGetDemoDialog::loadParams_() {
    getDynamicParam(&mIsInvalidOpenPouch_d, "IsInvalidOpenPouch");
    getDynamicParam(&mUseLastTryGetItemName_d, "UseLastTryGetItemName");
    getDynamicParam(&mEnableMultiGet_d, "EnableMultiGet");
    getDynamicParam(&mTargetActorName_d, "TargetActorName");
}

bool OpenGetDemoDialog::init_(sead::Heap* heap) { return true; }

bool OpenGetDemoDialog::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489fecu, 0x10489ff0u, 0x1008bf10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008bf00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008bef0u>>(type);
}

BOTW_EXPORT(0x0234be58, &OpenGetDemoDialog::loadParams_);

BOTW_EXPORT(0x0234bb3c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0234bb90, &OpenGetDemoDialog::init_);
BOTW_EXPORT(0x0234cb14, &OpenGetDemoDialog::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
