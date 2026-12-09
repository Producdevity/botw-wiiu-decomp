// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHopFlyByTriggers.h"

namespace uking::action {

bool HopFlyByTriggers::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489414u, 0x10489410u, 0x1006b6d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006b6c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006b6b4u>>(type);
}

bool HopFlyByTriggers::init_(sead::Heap* heap) { return true; }

void HopFlyByTriggers::loadParams_() {
    getStaticParam(&mXZSpeedMax_s, "XZSpeedMax");
    getStaticParam(&mHopAccRatio_s, "HopAccRatio");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x0227dcf0, &HopFlyByTriggers::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0227d534, &HopFlyByTriggers::init_);
BOTW_EXPORT(0x0227db68, &HopFlyByTriggers::loadParams_);

} // namespace uking::action
