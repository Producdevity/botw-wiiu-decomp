// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEnemyRigidBodySpinDie.h"

namespace uking::action {

void EnemyRigidBodySpinDie::loadParams_() {
    botw::abi::call<void>(0x02189484u, this); // base::loadParams_
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRiseSpeed_s, "RiseSpeed");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mIsFinishedByBgHit_s, "IsFinishedByBgHit");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x02189f1c, &EnemyRigidBodySpinDie::loadParams_);

} // namespace uking::action
