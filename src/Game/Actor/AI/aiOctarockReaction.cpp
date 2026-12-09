// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiOctarockReaction.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void OctarockReaction::loadParams_() {
    botw::abi::call<void>(0x025a1c34u, this); // uking::ai::EnemyDefaultReaction::loadParams_
    getStaticParam(&mIsWigBreackByGust_s, "IsWigBreackByGust");
    getAITreeVariable(&mOctarockFormChangeUnit_a, "OctarockFormChangeUnit");
}

bool OctarockReaction::init_(sead::Heap* heap) { return true; }

void OctarockReaction::leave_() { botw::abi::call<void>(0x025a1dd8u, this); }

bool OctarockReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf38u, 0x1048cf3cu, 0x10134504u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1d4u, 0x1048b1d8u, 0x101344e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101344d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101344c4u>>(type);
}

BOTW_EXPORT(0x027db008, &OctarockReaction::loadParams_);

BOTW_EXPORT(0x027dafa0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027daff4, &OctarockReaction::init_);
BOTW_EXPORT(0x027db004, &OctarockReaction::leave_);
BOTW_EXPORT(0x027db344, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027db394, &OctarockReaction::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027daf30, (&constructAiZero<OctarockReaction, 0x025a0360u, 0x10134558u, 0x8u>));

} // namespace uking::ai
