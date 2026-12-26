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

bool SetupGetDemoModeNumUi::oneShot_() {
    constexpr u32 kShowRupeeNum = 0x03074f00u;
    constexpr u32 kShowMamoNum = 0x03074a38u;
    constexpr u32 kShowItemNum = 0x03075588u;
    switch (const s32 type = *mNumUiType_d) {
    case 0:
        botw::abi::call<void>(kShowRupeeNum, static_cast<s32>(*mAddNum_d));
        break;
    case 1:
        botw::abi::call<void>(kShowMamoNum, static_cast<s32>(*mAddNum_d));
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        botw::abi::call<void>(kShowItemNum, static_cast<s32>(*mAddNum_d), type - 2);
        break;
    default:
        break;
    }
    return true;
}

BOTW_EXPORT(0x023ab3e8, &SetupGetDemoModeNumUi::loadParams_);

BOTW_EXPORT(0x023ab244, &constructAction<SetupGetDemoModeNumUi, 0x1009cc30u>);
BOTW_EXPORT(0x023ab2b4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023ab3e0, &SetupGetDemoModeNumUi::init_);
BOTW_EXPORT(0x023abad8, &SetupGetDemoModeNumUi::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023ab308, &SetupGetDemoModeNumUi::oneShot_);

} // namespace uking::action
