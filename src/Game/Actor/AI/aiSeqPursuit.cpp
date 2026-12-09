// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSeqPursuit.h"

namespace uking::ai {

void SeqPursuit::loadParams_() {
    SeqTwoAction::loadParams_();
    getStaticParam(&mPursuitPer_s, "PursuitPer");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mPursuitDist_s, "PursuitDist");
    getStaticParam(&mIsEndPursuit_s, "IsEndPursuit");
    getStaticParam(&mIsGuardNoPursuit_s, "IsGuardNoPursuit");
}

BOTW_EXPORT(0x02894c3c, &SeqPursuit::loadParams_);

} // namespace uking::ai
