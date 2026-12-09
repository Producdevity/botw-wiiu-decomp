// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPreyDefWanderAI.h"

namespace uking::ai {

bool PreyDefWanderAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d0b0u, 0x1048d0b4u, 0x101385fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0a8u, 0x1048d0acu, 0x101385ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101385dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101385ccu>>(type);
}

bool PreyDefWanderAI::init_(sead::Heap* heap) { return true; }

void PreyDefWanderAI::leave_() {}

void PreyDefWanderAI::loadParams_() {
    botw::abi::call<void>(0x032c272cu, this); // uking::ai::DefWanderAI::loadParams_
    getStaticParam(&mTimesStuckLimit_s, "TimesStuckLimit");
    getStaticParam(&mFramesStuckLimit_s, "FramesStuckLimit");
    getAITreeVariable(&mFramesStuckOnTerrain_a, "FramesStuckOnTerrain");
    getAITreeVariable(&mIsStuckOnTerrain_a, "IsStuckOnTerrain");
}

BOTW_EXPORT(0x027eea98, &PreyDefWanderAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027ee64c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027ee6a0, &PreyDefWanderAI::init_);
BOTW_EXPORT(0x027ee910, &PreyDefWanderAI::leave_);
BOTW_EXPORT(0x027ee914, &PreyDefWanderAI::loadParams_);

} // namespace uking::ai
