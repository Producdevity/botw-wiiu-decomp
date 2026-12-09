// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAssassinBossIronBallAttack.h"

namespace uking::action {

void AssassinBossIronBallAttack::loadParams_() {
    getStaticParam(&mIronBallNum_s, "IronBallNum");
    getStaticParam(&mAttackType_s, "AttackType");
    getStaticParam(&mIronBallPartsName_s, "IronBallPartsName");
}

bool AssassinBossIronBallAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487708u, 0x1048770cu, 0x1001e118u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001e060u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001e050u>>(type);
}

BOTW_EXPORT(0x020f0540, &AssassinBossIronBallAttack::loadParams_);
BOTW_EXPORT(0x020f0ad8, &AssassinBossIronBallAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024f19cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::action
