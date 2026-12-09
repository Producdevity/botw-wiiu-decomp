// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossGiantStageRotate.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void PriestBossGiantStageRotate::loadParams_() {
    botw::abi::call<void>(0x027fea3cu, this); // base::loadParams_
    getStaticParam(&mSendCommand_s, "SendCommand");
    getStaticParam(&mSendOnThrowASEvent_s, "SendOnThrowASEvent");
    getStaticParam(&mIsUseStartAction_s, "IsUseStartAction");
}

bool PriestBossGiantStageRotate::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027fea28u, this, heap);
}

bool PriestBossGiantStageRotate::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d384u, 0x1048d380u, 0x1013eee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x1013ee54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013ee44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013ee34u>>(type);
}

BOTW_EXPORT(0x02822374, &PriestBossGiantStageRotate::loadParams_);

BOTW_EXPORT(0x02821e14, &PriestBossGiantStageRotate::init_);
BOTW_EXPORT(0x0282281c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02822880, &PriestBossGiantStageRotate::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
