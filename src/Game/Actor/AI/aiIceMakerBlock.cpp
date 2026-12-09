// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiIceMakerBlock.h"

namespace uking::ai {

void IceMakerBlock::loadParams_() {
    getStaticParam(&mSubRigidStartOffset_s, "SubRigidStartOffset");
    getStaticParam(&mSubRigidEndOffset_s, "SubRigidEndOffset");
    getStaticParam(&mSubRigidExOffset_s, "SubRigidExOffset");
}

BOTW_EXPORT(0x026cf974, &IceMakerBlock::loadParams_);

} // namespace uking::ai
