// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSeqAnimalAttack.h"

namespace uking::ai {

bool SeqAnimalAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d8fcu, 0x1048d8f8u, 0x1014ede4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014edd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014edc4u>>(type);
}

bool SeqAnimalAttack::init_(sead::Heap* heap) { return true; }

void SeqAnimalAttack::loadParams_() {
    getStaticParam(&mIsUseAfterAttackState_s, "IsUseAfterAttackState");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0288eb34, &SeqAnimalAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0288d640, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0288d694, &SeqAnimalAttack::init_);
BOTW_EXPORT(0x0288e03c, &SeqAnimalAttack::loadParams_);

} // namespace uking::ai
