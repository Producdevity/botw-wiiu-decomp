// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmToRagdollDie.h"

namespace uking::action {

void AnmToRagdollDie::loadParams_() {
    getStaticParam(&mChangeRagdollFrame_s, "ChangeRagdollFrame");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mPosBaseRagdollRbName_s, "PosBaseRagdollRbName");
    getStaticParam(&mRagdollControllerName_s, "RagdollControllerName");
}

BOTW_EXPORT(0x020d34b4, &AnmToRagdollDie::loadParams_);

} // namespace uking::action
