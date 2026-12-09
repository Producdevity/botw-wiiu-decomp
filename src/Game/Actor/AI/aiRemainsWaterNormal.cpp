// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRemainsWaterNormal.h"

namespace uking::ai {

bool RemainsWaterNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d780u, 0x1048d784u, 0x101498c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101498b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101498a4u>>(type);
}

bool RemainsWaterNormal::init_(sead::Heap* heap) { return true; }

void RemainsWaterNormal::leave_() {}

void RemainsWaterNormal::loadParams_() {
    getStaticParam(&mInsideAreaWidth_s, "InsideAreaWidth");
    getStaticParam(&mInsideAreaCenter_s, "InsideAreaCenter");
    getStaticParam(&mInsideAreaWidth02_s, "InsideAreaWidth02");
    getStaticParam(&mInsideAreaCenter02_s, "InsideAreaCenter02");
}

BOTW_EXPORT(0x0286b29c, &RemainsWaterNormal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0286a730, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0286a784, &RemainsWaterNormal::init_);
BOTW_EXPORT(0x0286add4, &RemainsWaterNormal::leave_);
BOTW_EXPORT(0x0286add8, &RemainsWaterNormal::loadParams_);

} // namespace uking::ai
