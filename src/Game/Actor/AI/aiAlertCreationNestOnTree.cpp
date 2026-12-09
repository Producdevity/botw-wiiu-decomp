// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAlertCreationNestOnTree.h"

namespace uking::ai {

void AlertCreationNestOnTree::loadParams_() {
    botw::abi::call<void>(0x0255a650u, this); // uking::ai::CreationNestOnTree::loadParams_
    getStaticParam(&mCreateIntervalTime_s, "CreateIntervalTime");
}

BOTW_EXPORT(0x024cb0d8, &AlertCreationNestOnTree::loadParams_);

} // namespace uking::ai
