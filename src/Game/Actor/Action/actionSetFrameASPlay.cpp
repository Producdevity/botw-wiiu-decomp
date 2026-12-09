// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetFrameASPlay.h"

namespace uking::action {

void SetFrameASPlay::loadParams_() {
    getStaticParam(&mTargetIdx_s, "TargetIdx");
    getStaticParam(&mSeqBankIdx_s, "SeqBankIdx");
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mASName_s, "ASName");
    getMapUnitParam(&mASFrame_m, "ASFrame");
}

BOTW_EXPORT(0x023a44bc, &SetFrameASPlay::loadParams_);

} // namespace uking::action
