// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGerudoQueenWakeBoardReady.h"

namespace uking::action {

bool GerudoQueenWakeBoardReady::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489034u, 0x10489038u, 0x10062008u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10061ff8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10061fe8u>>(type);
}

BOTW_EXPORT(0x0225226c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022525b4, &GerudoQueenWakeBoardReady::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
