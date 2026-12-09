// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSandwormNoticeSound.h"

namespace uking::ai {

bool SandwormNoticeSound::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d864u, 0x1048d860u, 0x1014d7a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014d794u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014d784u>>(type);
}

bool SandwormNoticeSound::init_(sead::Heap* heap) { return true; }

void SandwormNoticeSound::loadParams_() {
    getStaticParam(&mRetryDist_s, "RetryDist");
    getStaticParam(&mTargetActorLockOnDist_s, "TargetActorLockOnDist");
    getStaticParam(&mTargetPosLockOnDist_s, "TargetPosLockOnDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x02887898, &SandwormNoticeSound::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028858b4, &SandwormNoticeSound::init_);
BOTW_EXPORT(0x02886c8c, &SandwormNoticeSound::loadParams_);

} // namespace uking::ai
