// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSandwormBattle.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool SandwormBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d828u, 0x1048d82cu, 0x1014c7f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014c7e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014c7d4u>>(type);
}

bool SandwormBattle::init_(sead::Heap* heap) { return true; }

void SandwormBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* state = actorState(rawPtr(mActor));
    state->mActorFlags2 = (static_cast<u32>(state->mActorFlags2) | 0x02000000u) & ~0x01000000u;
    botw::abi::call<void>(0x0287e13cu, this, params);
}

void SandwormBattle::leave_() {}

void SandwormBattle::loadParams_() {
    getStaticParam(&mAttackAngle_s, "AttackAngle");
    getStaticParam(&mAttackInterval_s, "AttackInterval");
    getStaticParam(&mAttackIntervalRand_s, "AttackIntervalRand");
    getStaticParam(&mBattleFailTimer_s, "BattleFailTimer");
}

BOTW_EXPORT(0x0287eb70, &SandwormBattle::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0287db00, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0287db54, &SandwormBattle::init_);
BOTW_EXPORT(0x0287e1cc, &SandwormBattle::enter_);
BOTW_EXPORT(0x0287e53c, &SandwormBattle::leave_);
BOTW_EXPORT(0x0287e540, &SandwormBattle::loadParams_);

} // namespace uking::ai
