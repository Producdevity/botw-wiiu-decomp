// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChemicalAttack.h"

namespace uking::action {

void ChemicalAttack::loadParams_() {
    botw::abi::call<void>(0x02182104u, this); // uking::action::EmitAttackBase::loadParams_
    getStaticParam(&mIsUseMyRange_s, "IsUseMyRange");
    getStaticParam(&mAttackType_s, "AttackType");
}

BOTW_EXPORT(0x0213efc0, &ChemicalAttack::loadParams_);

} // namespace uking::action
