// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAddNodeNodeCarried.h"

namespace uking::ai {

void AddNodeNodeCarried::loadParams_() {
    botw::abi::call<void>(0x024beb4cu, this); // uking::ai::AddCarriedBase::loadParams_
    getStaticParam(&mMyNode_s, "MyNode");
    getStaticParam(&mNodeRotOffset_s, "NodeRotOffset");
}

BOTW_EXPORT(0x024c0220, &AddNodeNodeCarried::loadParams_);

} // namespace uking::ai
