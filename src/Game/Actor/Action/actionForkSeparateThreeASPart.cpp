// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkSeparateThreeASPart.h"

namespace uking::action {

bool ForkSeparateThreeASPart::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488d74u, 0x10488d78u, 0x100587a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10058790u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10058780u>>(type);
}

void ForkSeparateThreeASPart::loadParams_() {
    getStaticParam(&mRootNode_s, "RootNode");
    getStaticParam(&mSlot1StartNode_s, "Slot1StartNode");
    getStaticParam(&mSlot2StartNode_s, "Slot2StartNode");
}

void ForkSeparateThreeASPart::calc_() {}

BOTW_EXPORT(0x0221c438, &ForkSeparateThreeASPart::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0221c2c4, &ForkSeparateThreeASPart::loadParams_);

BOTW_EXPORT(0x0221c250, &ForkSeparateThreeASPart::calc_);

} // namespace uking::action
