// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFollowDungeonRotateASPlay.h"

namespace uking::action {

void FollowDungeonRotateASPlay::loadParams_() {
    botw::abi::call<void>(0x021dbfb0u, this); // uking::action::FollowDungeonRotate::loadParams_
    getStaticParam(&mTargetIdx_s, "TargetIdx");
    getStaticParam(&mSeqBankIdx_s, "SeqBankIdx");
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mIsSuccessEndOnASFinish_s, "IsSuccessEndOnASFinish");
    getStaticParam(&mOnWaitRevival_s, "OnWaitRevival");
    getStaticParam(&mOnLinkTagBasic_s, "OnLinkTagBasic");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x021dc4b0, &FollowDungeonRotateASPlay::loadParams_);

} // namespace uking::action
