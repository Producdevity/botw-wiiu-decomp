// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetupGetDemoModeNumUi.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void SetupGetDemoModeNumUi::loadParams_() {
    getDynamicParam(&mNumUiType_d, "NumUiType");
    getDynamicParam(&mAddNum_d, "AddNum");
}

bool SetupGetDemoModeNumUi::init_(sead::Heap* heap) { return true; }

bool SetupGetDemoModeNumUi::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a584u, 0x1048a588u, 0x1009cbf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009cbe8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009cbd8u>>(type);
}

BOTW_EXPORT(0x023ab3e8, &SetupGetDemoModeNumUi::loadParams_);

BOTW_EXPORT(0x023ab244, &constructAction<SetupGetDemoModeNumUi, 0x1009cc30u>);
BOTW_EXPORT(0x023ab2b4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023ab3e0, &SetupGetDemoModeNumUi::init_);
BOTW_EXPORT(0x023abad8, &SetupGetDemoModeNumUi::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
