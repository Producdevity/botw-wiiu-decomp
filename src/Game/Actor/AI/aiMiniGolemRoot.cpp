// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMiniGolemRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void MiniGolemRoot::loadParams_() {
    botw::abi::call<void>(0x02663b64u, this); // uking::ai::GolemRootBase::loadParams_
    getStaticParam(&mLiftDeadTime_s, "LiftDeadTime");
    getAITreeVariable(&mIsAllowReactionLift_a, "IsAllowReactionLift");
}

bool MiniGolemRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02662d40u, this, heap);
}

void MiniGolemRoot::leave_() { botw::abi::call<void>(0x02663abcu, this); }

BOTW_EXPORT(0x02768de0, &MiniGolemRoot::loadParams_);

BOTW_EXPORT(0x02768bec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026625b8u>);
BOTW_EXPORT(0x02768c40, &MiniGolemRoot::init_);
BOTW_EXPORT(0x02768ddc, &MiniGolemRoot::leave_);
BOTW_EXPORT(0x02769004, &aiHandlePendingChildChange);

} // namespace uking::ai
