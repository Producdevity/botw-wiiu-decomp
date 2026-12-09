// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoCookPotCook.h"

namespace uking::action {

bool DemoCookPotCook::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e0cu, 0x10487e08u, 0x1002fb80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002fb70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002fb60u>>(type);
}

bool DemoCookPotCook::init_(sead::Heap* heap) { return true; }

void DemoCookPotCook::loadParams_() {
    getStaticParam(&mMaterialTargetBone_s, "MaterialTargetBone");
    getStaticParam(&mFairyTargetBone_s, "FairyTargetBone");
    getDynamicParam(&mIsSuccess_d, "IsSuccess");
    getAITreeVariable(&mCurrentCookResultHolder_a, "CurrentCookResultHolder");
}

BOTW_EXPORT(0x02156acc, &DemoCookPotCook::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02155210, &DemoCookPotCook::init_);
BOTW_EXPORT(0x021562b4, &DemoCookPotCook::loadParams_);

} // namespace uking::action
