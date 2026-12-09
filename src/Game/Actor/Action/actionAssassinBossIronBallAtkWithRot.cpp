// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAssassinBossIronBallAtkWithRot.h"

namespace uking::action {

bool AssassinBossIronBallAtkWithRot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487724u, 0x10487728u, 0x1001def4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487708u, 0x1048770cu, 0x1001dee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001ded4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001dec4u>>(type);
}

BOTW_EXPORT(0x020ef270, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020efa3cu>);
BOTW_EXPORT(0x020ef7c0, &AssassinBossIronBallAtkWithRot::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
