// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCTebaApproachPlayer.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool NPCTebaApproachPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ea0u, 0x10489e9cu, 0x10087054u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10087004u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10086ff4u>>(type);
}

bool NPCTebaApproachPlayer::init_(sead::Heap* heap) { return true; }

void NPCTebaApproachPlayer::loadParams_() {
    getStaticParam(&mUpdateTargetFrame_s, "UpdateTargetFrame");
    getStaticParam(&mPlayerMaxHeight_s, "PlayerMaxHeight");
    getStaticParam(&mMaxMoveSpeed_s, "MaxMoveSpeed");
    getStaticParam(&mTurnSpeed_s, "TurnSpeed");
    getStaticParam(&mTurnRadius_s, "TurnRadius");
    getStaticParam(&mReduceMaxSpeedChasePlayer_s, "ReduceMaxSpeedChasePlayer");
}

bool NPCTebaApproachPlayer::handleMessage_(const ksys::Message& message) {
    u8 val_1 = detail::readField<u8>(this, 0x90);
    if (val_1 != 0) {
        return false;
    }
    return botw::abi::tail_call<bool>(0x02b343fcu, detail::fieldPtr(this, 0x74), &message);
}

BOTW_EXPORT(0x02331824, &NPCTebaApproachPlayer::handleMessage_);
BOTW_EXPORT(0x02332294, &NPCTebaApproachPlayer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02330904, &NPCTebaApproachPlayer::init_);
BOTW_EXPORT(0x02331730, &NPCTebaApproachPlayer::loadParams_);

} // namespace uking::action
