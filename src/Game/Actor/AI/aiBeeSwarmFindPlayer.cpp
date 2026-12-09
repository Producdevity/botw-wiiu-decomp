#include "Game/Actor/AI/aiBeeSwarmFindPlayer.h"

namespace uking::ai {

bool BeeSwarmFindPlayer::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0261890cu, this, heap);
}

void BeeSwarmFindPlayer::leave_() { botw::abi::call<void>(0x02618918u, this); }

void BeeSwarmFindPlayer::loadParams_() { botw::abi::call<void>(0x0261891cu, this); }

BOTW_EXPORT(0x0250de84, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026188b8u>);
BOTW_EXPORT(0x0250ded8, &BeeSwarmFindPlayer::init_);
BOTW_EXPORT(0x0250dee4, &BeeSwarmFindPlayer::leave_);
BOTW_EXPORT(0x0250df80, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0250dfbc, &aiPostLeave);

BOTW_EXPORT(0x0250de20, (&constructAiZero<BeeSwarmFindPlayer, 0x02618854u, 0x100d3a40u, 0x0u>));
BOTW_EXPORT(0x0250dee8, &BeeSwarmFindPlayer::loadParams_);

} // namespace uking::ai
