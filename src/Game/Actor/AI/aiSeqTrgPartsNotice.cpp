// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSeqTrgPartsNotice.h"

namespace uking::ai {

void SeqTrgPartsNotice::loadParams_() {
    botw::abi::call<void>(0x028986c0u, this); // base::loadParams_
    getStaticParam(&mPartsName_s, "PartsName");
    getStaticParam(&mIsFinishByNoNoticeActionEnd_s, "IsFinishByNoNoticeActionEnd");
}

BOTW_EXPORT(0x02897efc, &SeqTrgPartsNotice::loadParams_);

} // namespace uking::ai
