// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAirWallCurseGanon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AirWallCurseGanon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048733cu, 0x10487340u, 0x100162d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487334u, 0x10487338u, 0x100162c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100162b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100162a0u>>(type);
}

BOTW_EXPORT(0x020be3bc, &AirWallCurseGanon::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x020bdfd4, &constructActionWithPad<AirWallCurseGanon, 0x100162f8u, 0x020be4b8u, 0x0u>);

} // namespace uking::action
