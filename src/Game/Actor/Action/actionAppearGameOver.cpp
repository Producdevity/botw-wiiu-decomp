// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAppearGameOver.h"

namespace uking::action {

void AppearGameOver::loadParams_() { getDynamicParam(&mDelay_d, "Delay"); }

bool AppearGameOver::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104875d0u, 0x104875d4u, 0x1001a748u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001a738u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001a728u>>(type);
}

BOTW_EXPORT(0x020d56a4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020d5874, &AppearGameOver::loadParams_);
BOTW_EXPORT(0x020d5e9c, &AppearGameOver::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
