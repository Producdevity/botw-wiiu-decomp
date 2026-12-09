// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionExitGame.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ExitGame::loadParams_() { getDynamicParam(&mShowLogo_d, "ShowLogo"); }

bool ExitGame::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104885e0u, 0x104885e4u, 0x10044e94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10044e84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10044e74u>>(type);
}

BOTW_EXPORT(0x021ca550, &constructAction<ExitGame, 0x10044f20u>);
BOTW_EXPORT(0x021ca5bc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021ca744, &ExitGame::loadParams_);
BOTW_EXPORT(0x021cad30, &ExitGame::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
