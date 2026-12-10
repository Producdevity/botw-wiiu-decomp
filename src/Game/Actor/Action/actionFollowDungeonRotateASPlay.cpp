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

bool FollowDungeonRotateASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048870cu, 0x10488710u, 0x1004910cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104886fcu, 0x10488700u, 0x100490fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100490ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100490dcu>>(type);
}

bool FollowDungeonRotateASPlay::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021dbf08u, this, heap);
}
void FollowDungeonRotateASPlay::leave_() { botw::abi::tail_call<void>(0x021dbfacu, this); }

BOTW_EXPORT(0x021dc380, &FollowDungeonRotateASPlay::init_);
BOTW_EXPORT(0x021dc4ac, &FollowDungeonRotateASPlay::leave_);
BOTW_EXPORT(0x021dc4b0, &FollowDungeonRotateASPlay::loadParams_);

BOTW_EXPORT(0x021dc32c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021dbeb4u>);
BOTW_EXPORT(0x021dc6ac, &FollowDungeonRotateASPlay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
