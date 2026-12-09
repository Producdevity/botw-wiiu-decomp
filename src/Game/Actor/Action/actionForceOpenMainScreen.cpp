// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForceOpenMainScreen.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForceOpenMainScreen::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048876cu, 0x10488770u, 0x10049e90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10049e80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10049e70u>>(type);
}

BOTW_EXPORT(0x021deefc, &constructAction<ForceOpenMainScreen, 0x10049ea8u>);
BOTW_EXPORT(0x021def60, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021df12c, &ForceOpenMainScreen::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
