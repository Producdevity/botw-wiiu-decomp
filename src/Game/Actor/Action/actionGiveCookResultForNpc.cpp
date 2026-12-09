// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiveCookResultForNpc.h"

namespace uking::action {

void GiveCookResultForNpc::loadParams_() {
    getDynamicParam(&mCount_d, "Count");
    getDynamicParam(&mPorchItemName_d, "PorchItemName");
    getDynamicParam(&mCookEffectType_d, "CookEffectType");
}

bool GiveCookResultForNpc::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489178u, 0x1048917cu, 0x10065590u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10065580u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10065570u>>(type);
}

BOTW_EXPORT(0x0226016c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02260a9c, &GiveCookResultForNpc::loadParams_);
BOTW_EXPORT(0x0226149c, &GiveCookResultForNpc::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
