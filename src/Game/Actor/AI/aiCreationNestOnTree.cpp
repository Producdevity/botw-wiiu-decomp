// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiCreationNestOnTree.h"

namespace uking::ai {

void CreationNestOnTree::loadParams_() {
    botw::abi::call<void>(0x026dbf40u, this); // uking::ai::ItemOnTree::loadParams_
    getStaticParam(&mActorNum_s, "ActorNum");
    getStaticParam(&mTargetEscapedRadius_s, "TargetEscapedRadius");
    getStaticParam(&mIsRemainNum_s, "IsRemainNum");
}

BOTW_EXPORT(0x0255a650, &CreationNestOnTree::loadParams_);

} // namespace uking::ai
