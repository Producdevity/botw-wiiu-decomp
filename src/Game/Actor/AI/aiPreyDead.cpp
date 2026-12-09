// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPreyDead.h"

namespace uking::ai {

bool PreyDead::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d09cu, 0x1048d098u, 0x1013825cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013824cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013823cu>>(type);
}

bool PreyDead::init_(sead::Heap* heap) { return true; }

void PreyDead::loadParams_() {
    getStaticParam(&mSendRadius_s, "SendRadius");
    getStaticParam(&mIsEmitForceEscapeSignal_s, "IsEmitForceEscapeSignal");
}

BOTW_EXPORT(0x027ee150, &PreyDead::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027ed638, &PreyDead::init_);
BOTW_EXPORT(0x027edd0c, &PreyDead::loadParams_);

} // namespace uking::ai
