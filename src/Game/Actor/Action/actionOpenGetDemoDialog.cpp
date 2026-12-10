// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenGetDemoDialog.h"

#include "Game/Actor/Action/actionCommon.h"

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

void OpenGetDemoDialog::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x25, static_cast<u8>(0u));
    detail::writeField<u8>(this, 0x24, static_cast<u8>(0u));
}

void OpenGetDemoDialog::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x1047b054u);
    u32 res_2 = botw::abi::call<u32>(0x035fda08u, gval_1);
    if (res_2 == 0) {
        return;
    }
    auto* gval_3 = detail::readGlobalPtr(0x1047b054u);
    botw::abi::call<void>(0x035ff004u, gval_3);
}

BOTW_EXPORT(0x0234bb98, &OpenGetDemoDialog::enter_);
BOTW_EXPORT(0x0234be18, &OpenGetDemoDialog::leave_);
BOTW_EXPORT(0x0234be58, &OpenGetDemoDialog::loadParams_);

BOTW_EXPORT(0x0234bb3c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0234bb90, &OpenGetDemoDialog::init_);
BOTW_EXPORT(0x0234cb14, &OpenGetDemoDialog::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
