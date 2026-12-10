#include "Game/Actor/AI/aiEnemyNoticeSound.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void EnemyNoticeSound::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* state = actorState(rawPtr(mActor));
    state->mActorFlags2 = (static_cast<u32>(state->mActorFlags2) | 0x01000000u) & ~0x02000000u;
    mNoticeTimer = 30.0f;
    vcallSelf<void, 0x114u>(this, params);
}

void EnemyNoticeSound::leave_() { botw::abi::call<void>(0x02950880u, rawPtr(mActor)); }

bool EnemyNoticeSound::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bda4u, 0x1048bda8u, 0x100ee898u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ee888u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ee878u>>(type);
}

BOTW_EXPORT(0x025cf1c8, &EnemyNoticeSound::enter_);
BOTW_EXPORT(0x025cf2b0, &EnemyNoticeSound::leave_);
BOTW_EXPORT(0x025cfd48, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025cfd84, &aiPostLeave);
BOTW_EXPORT(0x025cfd90, &EnemyNoticeSound::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025cfe4c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
