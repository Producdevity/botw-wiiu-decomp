// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyNoticeLimit.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool EnemyNoticeLimit::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd9cu, 0x1048bda0u, 0x100ee6e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ee6d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ee6c4u>>(type);
}

bool EnemyNoticeLimit::init_(sead::Heap* heap) { return true; }

void EnemyNoticeLimit::loadParams_() { getStaticParam(&mOverNum_s, "OverNum"); }

bool EnemyNoticeLimit::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool EnemyNoticeLimit::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x025cef04, &EnemyNoticeLimit::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025cf0fc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025ce5e0, &EnemyNoticeLimit::init_);
BOTW_EXPORT(0x025ceb34, &EnemyNoticeLimit::loadParams_);

BOTW_EXPORT(0x025ce574, (&constructAiZero<EnemyNoticeLimit, kAiCtor, 0x100ee760u>));
BOTW_EXPORT(0x025cefc0, &EnemyNoticeLimit::isFinished);
BOTW_EXPORT(0x025cf024, &EnemyNoticeLimit::isFailed);

} // namespace uking::ai
