// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkWeaponAttackBase.h"

namespace uking::action {

void ForkWeaponAttackBase::loadParams_() {
    botw::abi::call<void>(0x021f5edcu, this); // base::loadParams_
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getStaticParam(&mIsNoRod_s, "IsNoRod");
}

BOTW_EXPORT(0x02228b24, &ForkWeaponAttackBase::loadParams_);

} // namespace uking::action
