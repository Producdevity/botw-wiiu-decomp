// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAlertCreationNestOnTree.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void AlertCreationNestOnTree::loadParams_() {
    botw::abi::call<void>(0x0255a650u, this); // uking::ai::CreationNestOnTree::loadParams_
    getStaticParam(&mCreateIntervalTime_s, "CreateIntervalTime");
}

bool AlertCreationNestOnTree::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0255a4fcu, this, heap);
}

void AlertCreationNestOnTree::leave_() { botw::abi::call<void>(0x0255a618u, this); }

BOTW_EXPORT(0x024cb0d8, &AlertCreationNestOnTree::loadParams_);

BOTW_EXPORT(0x024cb074, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0255a49cu>);
BOTW_EXPORT(0x024cb0c8, &AlertCreationNestOnTree::init_);
BOTW_EXPORT(0x024cb0d4, &AlertCreationNestOnTree::leave_);
BOTW_EXPORT(0x024cb1b0, &aiHandlePendingChildChange);

} // namespace uking::ai
